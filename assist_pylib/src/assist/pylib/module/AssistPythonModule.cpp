/////////////////////////////////////////////////////////////////////////////////
///////This is to import the module from python//////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


#include <assist/pylib/AssistPython.h>
#include <assist/pylib/module/AssistPythonModule.h>
#include <assist/core/helper/FileRepository.h>
#include <cxxabi.h>
#include <assist/core/model/Context.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/pylib/module/AssistPythonTypes.h>
#include <dlfcn.h>
#include <link.h>
#include <stdio.h>

#define QUOTE(x) Q(x)
#define Q(x) #x

#define DEBUG_PRINT(A)

namespace assist::pylib {

AssistPythonModule::FactoryMethods & AssistPythonModule::getFactoryMethods() {
    static FactoryMethods * s_factory_method = NULL;
    if (s_factory_method == NULL) s_factory_method = new FactoryMethods();
    return *s_factory_method;
}

AssistPythonModule::FactoryAttributes & AssistPythonModule::getFactoryAttributes() {
    static FactoryAttributes * s_factory_attributes = NULL;
    if (s_factory_attributes == NULL) s_factory_attributes = new FactoryAttributes();
    return *s_factory_attributes;
}


//Python object containing a Assistbase sptr and the map of binding functions avalaible
typedef struct PyAssistObject_t {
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
    .ob_base = {0},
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


// static PyObject* assist_dir(PyObject* self, PyObject* ) {
//     PyAssistObject* obj = (PyAssistObject*)self;
//     PyObject* dir_list = PyList_New(0);
//     if (!dir_list) return nullptr;

//     // for (size_t i = 0; i < obj->attr_count; ++i) {
//     //     if (obj->attributes[i]) {
//     //         PyObject* attr_name = PyUnicode_FromFormat("attr_%zu", i);
//     //         PyList_Append(dir_list, attr_name);
//     //         Py_DECREF(attr_name);
//     //     }
//     // }
//     return dir_list;
// }

PyMethodDef * AssistPythonModule::build_method_def(PyWrapper::SPtr wrapper) {
    std::vector<PyMethodDef> & methods = getBuiltMethodDef()[wrapper->getTypeInfo()];
    methods.clear();

    const FactoryMethods & factory = getFactoryMethods();
    for (auto it=factory.cbegin();it!=factory.cend();it++) {
        //first is the cast function

        if (wrapper->doCast(*it->first)) {
            //If the cast function is ok then we append all the command (in the second) to the object

            const PyWrapper::MapCommand & cast_commands = it->second;
            for (auto it2=cast_commands.cbegin();it2!=cast_commands.cend();it2++) {
                const std::string & command_name = it2->first;

                methods.resize(methods.size()+1);
                PyMethodDef & meth = methods[methods.size()-1];
                meth.ml_name = strdup(command_name.c_str());
                meth.ml_meth = (PyCFunction) (void*)it2->second->getFunction();
                meth.ml_flags = METH_VARARGS|METH_KEYWORDS;
                meth.ml_doc = strdup(it2->second->getHelp().c_str());
            }
        }
    }

    methods.resize(methods.size()+1);
    PyMethodDef & meth = methods[methods.size()-1];
    meth.ml_name = NULL;
    meth.ml_meth = NULL;
    meth.ml_flags = 0;
    meth.ml_doc = NULL;

    return methods.data();
}

PyGetSetDef * AssistPythonModule::build_attribute_def(PyWrapper::SPtr wrapper) {
    //    std::vector<PyGetSetDef> & attributes = ;
    AttributeBuilder & builder = getBuiltAttributeDef()[wrapper->getTypeInfo()];
    builder.clear();
    //    (wrapper,attributes);

    auto & factory = AssistPythonModule::getFactoryAttributes();
    for (auto it=factory.cbegin();it!=factory.cend();it++) {
        //first is the cast function
        if (wrapper->doCast(*it->first)) {
            auto & init_attributes = it->second;
            for (unsigned i=0;i<init_attributes.size();i++) {
                init_attributes[i](wrapper, builder);
            }
        }
    }

    builder.addSentinel();
    return builder.data();
}

PyObject * getPyAssistObjectType(PyWrapper::SPtr wrapper) {
    // initAttributes(wrapper);

    PyGetSetDef * attributes = AssistPythonModule::getAttributeDef(wrapper);
    PyMethodDef * methods = AssistPythonModule::getMethodDef(wrapper);

    PyType_Slot my_slots[] = {
                              // { Py_tp_doc, (void*) wrapper->getTypeName() },
                              { Py_tp_base, &PyAssistObjectType },
                              { Py_tp_methods, methods },
                              // { Py_tp_getattro, (void*)assist_getattro},
                              {Py_tp_getset, attributes},
                              { 0 },
                              };

    PyType_Spec spec = {
        wrapper->getTypeName(), sizeof(PyAssistObjectType), 0,
        Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HEAPTYPE, my_slots
    };

    return PyType_FromSpec(&spec);
}


PyObject * PyWrapperCreatorFactoryTag::defaultHandler(void * ,const std::type_info & ,PyWrapper::SPtr sptr) {
    // AssistPythonModule::init_getset(sptr.get()); //create list of attributew from the wrapper
    //this is done before the creation of ŷthon object since we need to know all attribute to initial the structure

    PyObject * constructor = getPyAssistObjectType(sptr);
    if (constructor==NULL)
        return AssistPython::returnError("Error the constructor of object is NULL");

    PyObject * pInst = PyObject_CallObject(constructor, NULL);
    Py_XDECREF(constructor);

    if (pInst==NULL)
        return AssistPython::returnError("PyObject_CallObject is null you have an untracted error");

    PyAssistObject * Assist = reinterpret_cast<PyAssistObject*>(pInst);
    Assist->sptr=sptr;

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

PyObject* AssistPythonModule::createPyObject(PyWrapper::SPtr sptr) {
    return PyWrapperCreatorFactory::invoke(sptr->getData(),
                                           sptr->getTypeInfo(),
                                           sptr);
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

PyObject * assist_load_plugin(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    assist::core::helper::PluginRepository::load_plugin(filename);
    return AssistPython::returnNone();
}

PyObject * assist_load_library(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string filename = *pargs->get<0>();

    assist::core::helper::PluginRepository::load_plugin(filename);
    return AssistPython::returnNone();
}

PyObject * assist_list_plugins(PyObject */*self*/, PyObject * args)  {
    bool show_plugin=true;
    bool show_autoload_plugin=true;
    bool show_internal_plugin=true;
    bool show_system_plugin=true;

    if (Py_SIZE(args)==3) {
        auto pargs = AssistPython::parseArguments<bool,bool,bool,bool>(args);
        if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
        show_plugin = *pargs->get<0>();
        show_autoload_plugin = *pargs->get<1>();
        show_internal_plugin = *pargs->get<2>();
        show_system_plugin = *pargs->get<3>();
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

    if (show_internal_plugin) {
        std::set<std::string> internal_plugins;
        assist::core::helper::PluginRepository::getSystemLibs(internal_plugins);
        std::cout << "Internal Loaded plugins are :" << std::endl;
        for (auto it=internal_plugins.cbegin();it!=internal_plugins.cend();it++) {
            std::cout << "  - " << (*it) << std::endl;
        }
    }


    if (show_system_plugin) {
        std::set<std::string> other_plugins;
        assist::core::helper::PluginRepository::getSystemLibs(other_plugins);
        std::cout << "System Loaded plugins are :" << std::endl;
        for (auto it=other_plugins.cbegin();it!=other_plugins.cend();it++) {
            std::cout << "  - " << (*it) << std::endl;
        }
    }

    return AssistPython::returnNone();
}

PyObject * assist_step(PyObject */*self*/, PyObject */*args*/)  {
    assist::core::helper::Scheduler::step();
    return AssistPython::returnNone();
}

PyObject * assist_start_scheduler(PyObject */*self*/, PyObject */*args*/)  {
    assist::core::helper::Scheduler::start();
    return AssistPython::returnNone();
}

PyObject * assist_start_async_scheduler(PyObject */*self*/, PyObject */*args*/)  {
    static std::thread * s_async_thread = NULL;

    if (s_async_thread!=NULL)
        return AssistPython::returnError("The thread scheduler is already started");

    s_async_thread = new std::thread([=]() {
        assist::core::helper::Scheduler::start();
    });

    return AssistPython::returnNone();
}

static bool promotePythonRuntimeGlobal()
{
    Dl_info info{};

    if (!dladdr(reinterpret_cast<void*>(&Py_Initialize), &info) ||
        !info.dli_fname) {
        std::cerr << "[PYTHON] Cannot locate Python runtime library"
                  << std::endl;
        return false;
    }

    dlerror(); // clear previous error

    void* handle = dlopen(
        info.dli_fname,
        RTLD_NOW | RTLD_NOLOAD | RTLD_GLOBAL);

    if (!handle) {
        const char* error = dlerror();
        std::cerr << "[PYTHON] Cannot promote Python runtime "
                  << info.dli_fname
                  << " to RTLD_GLOBAL: "
                  << (error ? error : "unknown error")
                  << std::endl;
        return false;
    }

    // Deliberately keep the handle open for the lifetime of the process.
    std::cout << "[PYTHON] Python runtime promoted to RTLD_GLOBAL: "
              << info.dli_fname << std::endl;

    return true;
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


int force_global_load(struct dl_phdr_info *info, size_t /*size*/, void */*data*/) {
    const char* name = info->dlpi_name;
    if (!name || name[0] == '\0') return 0;

    std::string libPath(name);

    if (libPath.rfind(core::helper::PluginRepository::getLibDirPath(), 0) == 0) { // starts_with
        std::cout << "[FORCE LOAD]" <<  libPath << std::endl;
        void* handle = dlopen(libPath.c_str(), RTLD_NOW | RTLD_GLOBAL);
        if (handle) dlclose(handle); // optionnel : pour ne pas augmenter refcount
    }

    return 0;
}

void AssistPythonModule::make_module_available(PyObject * module) {
    // Charger le module
    if (module == nullptr) return;

    // Accéder à l'attribut "__name__" du module
    PyObject* nameObj = PyObject_GetAttrString(module, "__name__");
    if (nameObj == NULL) return;

    // Convertir la chaîne unicode en chaîne C
    const char* module_name = PyUnicode_AsUTF8(nameObj);


    // Ajouter le module à sys.modules
    PyObject* sys_modules = PyImport_GetModuleDict();
    if (sys_modules == nullptr) {
        std::cerr << "Failed to get sys.modules" << std::endl;
        return;
    }
    PyDict_SetItemString(sys_modules, module_name, module);

    // Injecter le module dans l'espace global de l'interpréteur
    PyObject* main_module = PyImport_AddModule("__main__");
    if (main_module != nullptr) {
        PyObject* globals = PyModule_GetDict(main_module);
        if (globals != nullptr) {
            PyDict_SetItemString(globals, module_name, module);
        }
    }

    std::cout << "[PYTHON] " << module_name << " is imported and available as module " << std::endl;

    Py_DECREF(nameObj);

    core::helper::PluginRepository::update_libraries();
}


static PyMethodDef module_commands[] = {
    {"load_plugin",  assist_load_plugin, METH_VARARGS, "Load a plugin."},
    {"load_library",  assist_load_library, METH_VARARGS, "Load a library."},
    {"list_plugins",  assist_list_plugins, METH_VARARGS, "List plugins."},
    {"step",  assist_step, METH_NOARGS, "Step scheduler."},
    {"start_scheduler",  assist_start_scheduler, METH_NOARGS, "Start the assist scheduler in current thread (blocking function)."},
    {"start_scheduler_async",  assist_start_async_scheduler, METH_NOARGS, "Start the assist scheduler asynchronously in a dedicated thread (non blocking function)."},
    {NULL, NULL, 0, NULL}        /* Sentinel */
};

static struct PyModuleDef libassist_pylibModule = {
    PyModuleDef_HEAD_INIT,
    "pylib",   /* name of module */
    NULL, /* module documentation, may be NULL */
    -1,       /* size of per-interpreter state of the module,
                 or -1 if the module keeps state in global variables. */
    module_commands,
    NULL,
    NULL,
    NULL,
    NULL
};

PyMODINIT_FUNC PyInit_libassist_pylib(void) {
    static PyObject* s_assistModule = NULL;

    // Every call to a module init function must return a new reference.
    if (s_assistModule != NULL) {
        return Py_NewRef(s_assistModule);
    }

    if (PyType_Ready(&PyAssistObjectType) < 0) {
        return NULL;
    }

    s_assistModule = PyModule_Create(&libassist_pylibModule);
    if (s_assistModule == NULL) {
        std::cerr << "Cannot create python module" << std::endl;
        return NULL;
    }

    // PyModule_AddObject() steals a reference. PyAssistObjectType is static,
    // so give the module its own reference explicitly.
    Py_INCREF(&PyAssistObjectType);
    if (PyModule_AddObject(
            s_assistModule,
            "AssistObject",
            reinterpret_cast<PyObject*>(&PyAssistObjectType)) < 0) {
        Py_DECREF(&PyAssistObjectType);
        Py_DECREF(s_assistModule);
        s_assistModule = NULL;
        return NULL;
    }

    // Keep one reference in s_assistModule and return another one to the caller.
    return Py_NewRef(s_assistModule);
}

void AssistPythonModule::initModule() {
    const bool python_was_initialized = Py_IsInitialized();

    // NumPy extensions expect Python C API symbols to be globally visible.
    promotePythonRuntimeGlobal();

    if (!python_was_initialized) {

        if (PyImport_AppendInittab("pylib", &PyInit_libassist_pylib) == -1) {
            std::cerr << "[PYTHON] Cannot register builtin module 'pylib'"
                      << std::endl;
            return;
        }

        Py_Initialize();

        if (!Py_IsInitialized()) {
            std::cerr << "[PYTHON] Py_Initialize() failed" << std::endl;
            return;
        }
    }

    // initModule() can be reached while loading a plugin through dlopen(), and
    // the caller is not necessarily a Python-owned thread. Always attach the
    // current thread to the main interpreter before using the Python C API.
    PyGILState_STATE gil_state = PyGILState_Ensure();

    // std::cerr << "[PYTHON] initialized=" << Py_IsInitialized()
    //           << " gil=" << PyGILState_Check()
    //           << " thread_state=" << PyThreadState_GetUnchecked()
    //           << std::endl;

    PyObject* module = nullptr;

    if (!python_was_initialized) {
        // The module was registered in the builtin table before Py_Initialize(),
        // so let the normal import machinery initialize it and put it in
        // sys.modules.
        module = PyImport_ImportModule("pylib");
    } else {
        // Python may have been initialized by another plugin (for example
        // SofaPython). At that point it is too late to modify the builtin
        // inittab. Create the module explicitly, then expose it ourselves.
        module = PyInit_libassist_pylib();
    }

    if (module == nullptr) {
        std::cerr << "[PYTHON] Cannot initialize/import module 'pylib'" << std::endl;
        if (PyErr_Occurred()) {
            PyErr_Print();
        }
        PyGILState_Release(gil_state);
        return;
    }

    make_module_available(module);

    // Initialize NumPy only once, after the interpreter and current thread
    // state are valid. The GIL is held here.
    static bool numpy_initialized = false;
    if (!numpy_initialized) {
        initNumpy();

        if (PyErr_Occurred()) {
            PyErr_Print();
        } else {
            numpy_initialized = true;
        }
    }

    // PyInit_libassist_pylib() and PyImport_ImportModule() both return a new
    // reference, so releasing our local reference here is correct.
    Py_DECREF(module);

    PyGILState_Release(gil_state);
}

}
