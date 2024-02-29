/////////////////////////////////////////////////////////////////////////////////
///////This is to import the module from python//////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


#include <assist/pylib/AssistPython.h>
#include <assist/pylib/module/AssistPythonModule.h>
#include <assist/core/helper/FileRepository.h>
#include <cxxabi.h>
#include <assist/core/Context.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/pylib/AssistPythonTypes.h>
#include <thread>
#include <dlfcn.h>

#define QUOTE(x) Q(x)
#define Q(x) #x

#define DEBUG_PRINT(A)

namespace assist::pylib {

static std::thread * s_async_thread = NULL;

//Python object containing a Assistbase sptr and the map of binding functions avalaible
typedef struct {
    PyObject_HEAD
    PyWrapper::SPtr sptr = NULL;
} PyAssistObject;

static void PyAssistObject_dealloc(PyAssistObject* self) {
    DEBUG_PRINT("DEALOC OBJECT : " << (long) self << " type = " << self->sptr->getTypeName());
    self->sptr = NULL; // call destructor of shared pointer
    Py_TYPE(self)->tp_free((PyObject*)self);
}

static PyTypeObject PyAssistObjectType = {
//    PyVarObject_HEAD_INIT(NULL, 0)
    .ob_base = 0,
//    .ob_size = 0,
//    .ob_type = 0,
    .tp_name = "AssistObject",             /* tp_name */
    .tp_basicsize = sizeof(PyAssistObject),             /* tp_basicsize */
    .tp_itemsize = 0,                         /* tp_itemsize */
    .tp_dealloc = (destructor)PyAssistObject_dealloc, /* tp_dealloc */
    .tp_vectorcall_offset = 0,                         /* tp_print */
    .tp_getattr = 0,                         /* tp_getattr */
    .tp_setattr = 0,                         /* tp_setattr */
    .tp_as_async = 0,                         /* tp_reserved */
    .tp_repr = 0,                         /* tp_repr */
    .tp_as_number = 0,                         /* tp_as_number */
    .tp_as_sequence = 0,                         /* tp_as_sequence */
    .tp_as_mapping = 0,                         /* tp_as_mapping */
    .tp_hash = 0,                         /* tp_hash  */
    .tp_call = 0,//.tp_call = PyAssistObject_callFunc,                         /* tp_call */
    .tp_str = 0,                         /* tp_str */
    .tp_getattro = 0,                         /* tp_getattro */
    .tp_setattro = 0,//.tp_setattro = PyAssistObject_setattro,                         /* tp_setattro */
    .tp_as_buffer = 0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Assist Command objects",           /* tp_doc */
    .tp_traverse = 0,                         /* tp_traverse */
    .tp_clear = 0,                         /* tp_clear */
    .tp_richcompare = 0,                         /* tp_richcompare */
    .tp_weaklistoffset = 0,                         /* tp_weaklistoffset */
    .tp_iter = 0,                         /* tp_iter */
    .tp_iternext = 0,                         /* tp_iternext */
    .tp_methods = NULL,        /* tp_methods */
    .tp_members = NULL,        //Assist_members,             /* tp_members */
    .tp_getset = NULL,                         /* tp_getset */
    .tp_base = NULL,                         /* tp_base */
    .tp_dict = NULL,                         /* tp_dict */
    .tp_descr_get = 0,                         /* tp_descr_get */
    .tp_descr_set = 0,                         /* tp_descr_set */
    .tp_dictoffset = 0,                         /* tp_dictoffset */
    .tp_init = NULL, //(initproc)Assist_init,      /* tp_init */
    .tp_alloc = PyType_GenericAlloc,                         /* tp_alloc */
    .tp_new = PyType_GenericNew,                 /* tp_new */
    .tp_free = 0,
    .tp_is_gc = 0, /* For PyObject_IS_GC */
    .tp_bases = 0,
    .tp_mro = 0, /* method resolution order */
    .tp_cache = 0,
    .tp_subclasses = 0,
    .tp_weaklist = 0,
    .tp_del = 0,
    .tp_version_tag = 0,
    .tp_finalize = 0,
    .tp_vectorcall = 0
};

PyObject * getPyAssistObjectType(PyWrapper::SPtr wrapper) {
    PyType_Slot my_slots[] = {
//        { Py_tp_doc, wrapper->getTypeName() },
        { Py_tp_base, &PyAssistObjectType },
        { Py_tp_methods, wrapper->getMethods() },
//        { Py_tp_getattr, (void*) &PyObject_GenericGetAttr },
//        { Py_tp_getattro, (void*) &PyObject_GenericGetAttr },
        { 0 },
    };

    PyType_Spec spec = {
        wrapper->getTypeName(), sizeof(PyAssistObjectType), 0,
        Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HEAPTYPE, my_slots
    };

    return PyType_FromSpec(&spec);
}


PyObject* AssistPythonModule::createPyObject(PyWrapper::SPtr sptr) {
#ifdef OLD_ATTTRO
    PyObject * pInst = PyObject_CallObject((PyObject *)&PyAssistObjectType, NULL);
#else
    PyObject * constructor = getPyAssistObjectType(sptr);
    if (constructor==NULL)
        return AssistPython::returnError("Error the constructor of object is NULL");

    PyObject * pInst = PyObject_CallObject(constructor, NULL);
    Py_XDECREF(constructor);
#endif

    if (pInst==NULL)
        return AssistPython::returnError("PyObject_CallObject is null you have an untracted error");

    PyAssistObject * Assist = reinterpret_cast<PyAssistObject*>(pInst);
    Assist->sptr=sptr;
//    Py_INCREF(pInst);
    DEBUG_PRINT("ALLOC OBJECT : " << (long) pInst << " type = " << Assist->sptr->getTypeName());
    return pInst;
}

PyWrapper::SPtr AssistPythonModule::reinterpret_base(PyObject * self) {
    if (!PyObject_TypeCheck(self,&PyAssistObjectType)) {
//        std::cout << "Error Cannot cast the Object as a getPyAssistObjectType" << std::endl;
        return NULL;
    }

    PyAssistObject* so = reinterpret_cast<PyAssistObject*>(self);
    if (so) return so->sptr;

    std::cout << "The shared ptr is null" << std::endl;
    return NULL;
}





int ModuleCommand::getNbArguments() {
    int size = -1;

#ifdef INSPECT // This is unsable for the moment !
    static PyObject *pInspect = NULL;
    if (pInspect == NULL) {
        std::cout << "Python : loading inspect" << std::endl;
        PyObject *pName = PyUnicode_FromString("inspect");
        if (pName) {
            pInspect = PyImport_Import(pName);
            Py_DECREF(pName);
        }

        if (!pInspect) std::cerr << "Cannot load inspect" << std::endl;
    }


    PyObject *pName, *argspec_tuple, *arglist;
    if (pInspect) {
        pName = PyUnicode_FromString("getargspec");
        if (pName) {
            argspec_tuple = PyObject_CallMethodObjArgs(pInspect, pName, m_function, NULL);
            Py_DECREF(pName);

            if (argspec_tuple) {
                arglist = PyTuple_GetItem(argspec_tuple, 0);

                if (arglist) {
                    size = PyObject_Size(arglist)
                        + (PyTuple_GetItem(argspec_tuple, 1) == Py_None ? 0 : 1)
                        + (PyTuple_GetItem(argspec_tuple, 2) == Py_None ? 0 : 1);  // Haven't actually tested this, but it should work
                }
            }
        }
    }
#endif
    return size;
}

ModuleCommand::ModuleCommand()
: m_function(NULL){}

ModuleCommand::ModuleCommand(const char * name, PyObject *f)
: m_name(name)
, m_function(f) {}

PyObject* ModuleCommand::execute(PyObject* args) const {
    if (m_function==NULL) return NULL;

    PyObject * res = NULL;
    if (args) res = PyObject_Call(m_function,args,NULL);
    else res = PyObject_CallNoArgs(m_function);

    PyRun_SimpleString("sys.stdout.flush()");
    PyRun_SimpleString("sys.stderr.flush()");

    return res;
}

std::vector<ModuleCommand> AssistPythonModule::listPyCommands(const char * module) {
    PyObject *pModuleTest = PyImport_ImportModule(module); // new reference
    PyObject *const pDict = PyModule_GetDict(pModuleTest); // borrowed

    PyObject *pKey = nullptr, *pValue = nullptr;
    std::vector<ModuleCommand> res;
    for (Py_ssize_t i = 0; PyDict_Next(pDict, &i, &pKey, &pValue);) {
        if (PyFunction_Check(pValue)) {
            res.push_back(ModuleCommand(PyUnicode_AsUTF8(pKey),pValue));
        }
    }
    Py_DECREF(pModuleTest);

    return res;
}

void AssistPythonModule::getCommands(PyWrapper *wrapper, PyWrapper::MapCommand::Map & res) {
    const FactoryType & factory = getFactory();


    for (auto it=factory.cbegin();it!=factory.cend();it++) {
        //first is the cast function

        if (it->second.cast->canCast(wrapper->getTypeInfo())) {
            //If the cast function is ok then we append all the command (in the second) to the object

            const PyWrapper::MapCommand & cast_commands = it->second;
            for (auto it2=cast_commands.map.cbegin();it2!=cast_commands.map.cend();it2++) {
                const std::string & command_name = it2->first;

                if (res.find(command_name) != res.end()) {
                    std::cerr << "Warning the command " << command_name << " is registered several times for the object" << std::endl;
                }

                res[command_name] = it2->second;
            }
        }
    }
}


PyObject * assist_get_context(PyObject */*self*/, PyObject */*args*/) {
    assist::core::Context * root = assist::core::Context::getRootContext();
    if (root == NULL) return AssistPython::returnError("Error the context is not initialized");

    return AssistPython::makePyPtr(root);
}

PyObject * assist_load_plugin(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    assist::core::helper::PluginRepository::load_plugin(filename);
    return AssistPython::returnNone();
}

PyObject * assist_load_scene(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    assist::core::Context::getRootContext()->clear();
    bool b = assist::core::Context::getRootContext()->loadXML(filename);

    return AssistPython::makePy(b);
}


PyObject * assist_list_plugins(PyObject */*self*/, PyObject * args)  {
    bool show_plugin=true;
    bool show_autoload_plugin=true;
    bool show_other_plugin=true;

    if (Py_SIZE(args)==3) {
        auto pargs = AssistPython::parseArguments<bool,bool,bool>(args);
        if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
        show_plugin = *pargs->get<0>();
        show_autoload_plugin = *pargs->get<1>();
        show_other_plugin = *pargs->get<2>();
    }

    if (show_plugin) {
        std::set<std::string> plugins;
        assist::core::helper::PluginRepository::getLoadedPlugins(plugins);
        std::cout << "Loaded plugins are :" << std::endl;
        for (auto it=plugins.cbegin();it!=plugins.cend();it++) {
            std::cout << "  - " << (*it) << std::endl;
        }
    }

    if (show_autoload_plugin) {
        std::set<std::string> auto_plugins;
        assist::core::helper::PluginRepository::getAutoLoadedPlugins(auto_plugins);
        std::cout << "Auto Loaded plugins are :" << std::endl;
        for (auto it=auto_plugins.cbegin();it!=auto_plugins.cend();it++) {
            std::cout << "  - " << (*it) << std::endl;
        }
    }

    if (show_other_plugin) {
        std::set<std::string> other_plugins;
        assist::core::helper::PluginRepository::getAllOtherPlugins(other_plugins);
        std::cout << "Other Loaded plugins are :" << std::endl;
        for (auto it=other_plugins.cbegin();it!=other_plugins.cend();it++) {
            std::cout << "  - " << (*it) << std::endl;
        }
    }

    return AssistPython::returnNone();
}


PyObject * assist_start(PyObject */*self*/, PyObject */*args*/)  {
//    std::cout << "Starting scheduler in python..."  << std::endl;
    if (s_async_thread!=NULL)
        return AssistPython::returnError("The thread scheduler is already started");

    s_async_thread = new std::thread([=]() {
        assist::core::helper::Scheduler::start();
    });

    return AssistPython::returnNone();
}

PyObject * assist_stop(PyObject */*self*/, PyObject */*args*/)  {
    if (s_async_thread==NULL)
        return AssistPython::returnError("The thread scheduler is not started");

    assist::core::helper::Scheduler::stop();

    s_async_thread->join();
    delete s_async_thread;
    s_async_thread = NULL;

    return AssistPython::returnNone();
}

PyObject * assist_step(PyObject */*self*/, PyObject */*args*/)  {
    assist::core::helper::Scheduler::step();
    return AssistPython::returnNone();
}

static void initNumpy() {
#if PY_MAJOR_VERSION >= 3
//    import_array();

    if (_import_array() < 0) {
        PyErr_Print();
        PyErr_SetString(PyExc_ImportError, "numpy.core.multiarray failed to import");
    }

#else
    import_array();
#endif
}

PyMODINIT_FUNC PyInit_libassist_pylib(void) {
    if (PyType_Ready(&PyAssistObjectType) < 0) return NULL;

    static PyMethodDef module_commands[] = {
        {"get_context",  assist_get_context, METH_NOARGS, "Get the root context."},
        {"load_plugin",  assist_load_plugin, METH_VARARGS, "Load a plugin."},
        {"load_scene",  assist_load_scene, METH_VARARGS, "Load a scene file."},
        {"list_plugins",  assist_list_plugins, METH_VARARGS, "List plugins."},
        {"start",  assist_start, METH_NOARGS, "Start scheduler in a thread."},
        {"stop",  assist_stop, METH_NOARGS, "Stop thread scheduler."},
        {"step",  assist_step, METH_NOARGS, "Step scheduler."},
        {NULL, NULL, 0, NULL}        /* Sentinel */
    };

    static struct PyModuleDef libassist_pylibModule = {
        PyModuleDef_HEAD_INIT,
        "libassist_pylib",   /* name of module */
        NULL, /* module documentation, may be NULL */
        -1,       /* size of per-interpreter state of the module,
                     or -1 if the module keeps state in global variables. */
        module_commands,
        NULL,
        NULL,
        NULL,
        NULL
    };

    static PyObject* s_assistModule = NULL;
    s_assistModule = PyModule_Create(&libassist_pylibModule);
    if (s_assistModule == NULL) {
        std::cerr << "Cannot create python module" << std::endl;
        return NULL;
    }

    PyModule_AddObject(s_assistModule, "AssistObject", (PyObject*) &PyAssistObjectType);

    return s_assistModule;
}

void AssistPythonModule::initModule() {
    if (Py_IsInitialized()) return;

    //solve the unlinked to dynamic lib of python
    dlopen("libpython3.10.so.1.0", RTLD_GLOBAL | RTLD_NOW );

    wchar_t name[] = L"libassist_pylib";
    Py_SetProgramName(name);

    PyImport_AppendInittab("libassist_pylib", &PyInit_libassist_pylib);
    Py_Initialize();

    PyRun_SimpleString("import sys");

    initNumpy();

//    PyRun_SimpleString("import libassist_pylib as pylib");

    assist::core::helper::PluginRepository::auto_load();
}



}
