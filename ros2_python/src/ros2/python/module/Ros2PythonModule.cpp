/////////////////////////////////////////////////////////////////////////////////
///////This is to import the module from python//////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


#include <ros2/python/Ros2Python.h>
#include <ros2/python/module/SofaPythonModule.h>
#include <ros2/python/module/sofa_commands.h>
#include <SofaSimulationGraph/DAGNode.h>
#include <sofa/helper/Utils.h>
#include <sofa/helper/system/SetDirectory.h>
#include <sofa/helper/system/FileSystem.h>
#include <sofa/helper/BackTrace.h>
#include <sofa/gui/GuiDataRepository.h>
#include <SofaSimulationGraph/init.h>

#define QUOTE(x) Q(x)
#define Q(x) #x

////This function is linux dependant it provides the name of the so file (since it may be loaded from anywhere in python)
////in order to add the parent directory to the plugin directory of sofa
////#define _GNU_SOURCE
//#include <dlfcn.h>
//const std::string currentSoDirPath(void) {
//    Dl_info dl_info;
//    dladdr((void*)currentSoDirPath, &dl_info);

//    std::filesystem::path p(dl_info.dli_fname);

//    return p.parent_path();
//}

#define DEBUG_PRINT(A)
//#define DEBUG_PRINT(A) std::cout << A << std::endl;

namespace sofa {

namespace sofaterminal {

//Python object containing a sofabase sptr and the map of binding functions avalaible
typedef struct {
    PyObject_HEAD
    core::objectmodel::Base::SPtr sptr = NULL;
    SofaPython::MapCommand::Map * map = NULL;
} PySofaObject;

//Object created when a function is called
typedef struct {
    PyObject_HEAD
    PyObject * calling_object;
    SofaPython::Function func;
} PySofaFunction;

static void PySofaObject_dealloc(PySofaObject* self) {
    DEBUG_PRINT("DEALOC OBJECT : " << (long) self << " type = " << self->sptr->getTypeName());
    self->sptr = NULL; // call destructor of shared pointer
    delete self->map;
    self->map=NULL;
//    Py_XDECREF(self);
    Py_TYPE(self)->tp_free((PyObject*)self);
}

void PySofaFunction_dealloc(PySofaFunction* self) {
    DEBUG_PRINT("DEALOC FUNCTION : " << (long) self);
//    Py_XDECREF(self);
    Py_TYPE(self)->tp_free((PyObject*)self);
}

static PyObject *PySofaFunction_callNoParams(PyObject *self, PyObject *args, PyObject * kwargs) {
    PySofaFunction * f = reinterpret_cast<PySofaFunction*>(self);
    DEBUG_PRINT("> CALL " << (long) self << " on object " << (long) f->calling_object);
    PyObject * res = f->func(f->calling_object,args,kwargs);
    DEBUG_PRINT("< CALL " << (long) self);
    Py_CLEAR(self); // delete function
    Py_XDECREF(f->calling_object); // remove protection of calling object
    return res;
}

static PyTypeObject PySofaFunctionType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "sofa.SofaFunction",             /* tp_name */
    .tp_basicsize = sizeof(PySofaFunction),             /* tp_basicsize */
    0,                         /* tp_itemsize */
    .tp_dealloc = (destructor) PySofaFunction_dealloc, /* tp_dealloc */
    0,                         /* tp_print */
    0,                         /* tp_getattr */
    0,                         /* tp_setattr */
    0,                         /* tp_reserved */
    0,                         /* tp_repr */
    0,                         /* tp_as_number */
    0,                         /* tp_as_sequence */
    0,                         /* tp_as_mapping */
    0,                         /* tp_hash  */
    .tp_call = PySofaFunction_callNoParams,                         /* tp_call */
    0,                         /* tp_str */
    0,//.tp_getattro = PySofaObject_getattro,                         /* tp_getattro */
    0,                         /* tp_setattro */
    0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Sofa Command Callable objects",           /* tp_doc */
    0,                         /* tp_traverse */
    0,                         /* tp_clear */
    0,                         /* tp_richcompare */
    0,                         /* tp_weaklistoffset */
    0,                         /* tp_iter */
    0,                         /* tp_iternext */
    .tp_methods = NULL, //PySofaObject_methods,             /* tp_methods */
    .tp_members = NULL, //Sofa_members,             /* tp_members */
    0,                         /* tp_getset */
    0,                         /* tp_base */
    0,                         /* tp_dict */
    0,                         /* tp_descr_get */
    0,                         /* tp_descr_set */
    0,                         /* tp_dictoffset */
    .tp_init = NULL,      /* tp_init */
    .tp_alloc = PyType_GenericAlloc,                         /* tp_alloc */
    .tp_new = PyType_GenericNew,                 /* tp_new */
};

/* The Test.__getattr__() instance method for obtaining instance attributes. */
static PyObject * PySofaObject_getattro(PyObject *self, PyObject *attrs) {
    /* The variable name and object name. */
    PyObject *objname_bytes = PyUnicode_AsEncodedString(attrs, "utf-8", "strict");
    char *objname = PyBytes_AsString(objname_bytes);

    PySofaObject * object = reinterpret_cast<PySofaObject*>(self);

    auto it = object->map->find(objname);
    if (it == object->map->end()) return PyObject_GenericGetAttr((PyObject *)self, attrs);

    //Create The function
    PyObject * pInst = PyObject_CallObject((PyObject *)&PySofaFunctionType, NULL);
    PySofaFunction * sofacallable = reinterpret_cast<PySofaFunction*>(pInst);
    sofacallable->calling_object=self;
    sofacallable->func=it->second.command;
    Py_INCREF(pInst); // add referece to function to avoid garbage
    Py_INCREF(self); // protect the calling object until the end of the function exectution

    DEBUG_PRINT("ALLOC FUNCTION : " << (long) pInst);

    return pInst;
}

static PyObject * Sofa_help(PySofaObject* self) {
    if (self->map == NULL) {
        PyErr_SetString(PyExc_AttributeError, "map");
        return NULL;
    }

    std::cout << "Type of the object is '" << self->sptr->getTypeName() << "' avalailbe functions are: " << std::endl;
    for (auto itc=self->map->cbegin();itc!=self->map->cend();itc++) {
        std::cout << "- " << itc->first << " : " << itc->second.help << std::endl;;
    }

    Py_RETURN_NONE;
}

static PyMethodDef PySofaObject_methods[] = {
    {"help", (PyCFunction)Sofa_help, METH_NOARGS, "Return the name, combining the first and last name" },
    {NULL, NULL, 0, NULL}  /* Sentinel */
};

static PyTypeObject PySofaObjectType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "sofa.SofaObject",             /* tp_name */
    .tp_basicsize = sizeof(PySofaObject),             /* tp_basicsize */
    0,                         /* tp_itemsize */
    .tp_dealloc = (destructor)PySofaObject_dealloc, /* tp_dealloc */
    0,                         /* tp_print */
    0,                         /* tp_getattr */
    0,                         /* tp_setattr */
    0,                         /* tp_reserved */
    0,                         /* tp_repr */
    0,                         /* tp_as_number */
    0,                         /* tp_as_sequence */
    0,                         /* tp_as_mapping */
    0,                         /* tp_hash  */
    0,//.tp_call = PySofaObject_callFunc,                         /* tp_call */
    0,                         /* tp_str */
    .tp_getattro = PySofaObject_getattro,                         /* tp_getattro */
    0,//.tp_setattro = PySofaObject_setattro,                         /* tp_setattro */
    0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Sofa Command objects",           /* tp_doc */
    0,                         /* tp_traverse */
    0,                         /* tp_clear */
    0,                         /* tp_richcompare */
    0,                         /* tp_weaklistoffset */
    0,                         /* tp_iter */
    0,                         /* tp_iternext */
    .tp_methods = PySofaObject_methods,             /* tp_methods */
    .tp_members = NULL, //Sofa_members,             /* tp_members */
    0,                         /* tp_getset */
    0,                         /* tp_base */
    0,                         /* tp_dict */
    0,                         /* tp_descr_get */
    0,                         /* tp_descr_set */
    0,                         /* tp_dictoffset */
    .tp_init = NULL, //(initproc)Sofa_init,      /* tp_init */
    .tp_alloc = PyType_GenericAlloc,                         /* tp_alloc */
    .tp_new = PyType_GenericNew,                 /* tp_new */
};

static PyMethodDef libsofaTerminalMethods[] = {
    {"open",  sofa_open, METH_VARARGS, "Execute a shell command."},
    {"gui",  sofa_gui, METH_NOARGS, "Execute a shell command."},
    {"step",  sofa_step, METH_VARARGS, "Execute n steps of simulation."},
    {"root",  sofa_root, METH_NOARGS, "Execute a shell command."},
    {"factory", sofa_factory, METH_NOARGS, "Show the factory with registered bindings."},
    {"clear", sofa_clear, METH_NOARGS, "Clear Python Environement."},
    {"exit", sofa_exit, METH_NOARGS, "Quit sofa."},
    {"glut", sofa_glut, METH_NOARGS, "Open glut windows."},
    {"load",  sofa_load, METH_VARARGS, "Import a plugin."},
    {"timer",  sofa_timer, METH_VARARGS, "Get the timer."},
    {NULL, NULL, 0, NULL}        /* Sentinel */
};

static struct PyModuleDef libsofaTerminalmodule = {
    PyModuleDef_HEAD_INIT,
    "libsofaTerminal",   /* name of module */
    NULL, /* module documentation, may be NULL */
    -1,       /* size of per-interpreter state of the module,
                 or -1 if the module keeps state in global variables. */
    libsofaTerminalMethods,
    NULL,
    NULL,
    NULL,
    NULL
};

PyMODINIT_FUNC PyInit_libsofaTerminal(void) {
    if (PyType_Ready(&PySofaObjectType) < 0) return NULL;
    if (PyType_Ready(&PySofaFunctionType) < 0) return NULL;

    PyObject* m_sofaObject = PyModule_Create(&libsofaTerminalmodule);
    if (m_sofaObject == NULL) return NULL;

//    Py_INCREF(&PySofaObjectType);
    PyModule_AddObject(m_sofaObject, "Sofa.object", (PyObject *)&PySofaObjectType);

//    Py_INCREF(&PySofaFunctionType);
    PyModule_AddObject(m_sofaObject, "Sofa.function", (PyObject *)&PySofaFunctionType);

//    PyObject* m_sofaCallable = PyModule_Create(&sofamodule);
//    if (m_sofaCallable == NULL) return NULL;
#ifdef SOFA_BUILD_DIR
    sofa::helper::system::PluginRepository.addFirstPath(std::string(QUOTE(SOFA_BUILD_DIR)) + "/lib");
#endif

#ifdef SOFA_SOURCE_DIR
    sofa::helper::system::DataRepository.addLastPath(std::string(QUOTE(SOFA_SOURCE_DIR)));
    sofa::helper::system::DataRepository.addLastPath(std::string(QUOTE(SOFA_SOURCE_DIR)) + "/share");
#endif
    sofa::simulation::graph::init();

    sofa::helper::BackTrace::autodump();

    if (sofa::simulation::getSimulation() == NULL)
        sofa::simulation::setSimulation(new sofa::simulation::graph::DAGSimulation());

    if (SofaPython::getRootContext() == NULL)
        SofaPython::getRootContext() = sofa::core::objectmodel::New<sofa::simulation::graph::DAGNode>();

    return m_sofaObject;
}

PyObject* SofaPythonModule::createPyObject(const core::objectmodel::Base::SPtr & sptr) {
    PyObject * pInst = PyObject_CallObject((PyObject *)&PySofaObjectType, NULL);
    PySofaObject * sofa = reinterpret_cast<PySofaObject*>(pInst);
    sofa->sptr=sptr;
    sofa->map=new SofaPython::MapCommand::Map();
    SofaPython::getCommands(sptr,*sofa->map);
//    Py_INCREF(pInst);
    DEBUG_PRINT("ALLOC OBJECT : " << (long) pInst << " type = " << sofa->sptr->getTypeName());
    return pInst;
}

core::objectmodel::Base::SPtr * SofaPythonModule::reinterpret_base(PyObject * self) {
    PySofaObject* so = reinterpret_cast<PySofaObject*>(self);
    if (so) return &so->sptr;
    return NULL;
}

void SofaPythonModule::initModule() {
    wchar_t name[] = L"sofa";
    Py_SetProgramName(name);

    PyImport_AppendInittab("libsofaTerminal", &PyInit_libsofaTerminal);
    Py_Initialize();

//    PyRun_SimpleString("import sys");

//#ifdef SOFA_BUILD_DIR
//    std::string cmd = std::string("sys.path.append('") + std::string(QUOTE(SOFA_BUILD_DIR)) + std::string("/lib')");
//#endif


//    std::cout << cmd << std::endl;
//    PyRun_SimpleString(cmd.c_str());
//    PyRun_SimpleString("import libsofaTerminal as sofa");

    initNumpy();

//        PyObject *pName_sys = PyUnicode_FromString("sys");
//        PyObject *pModule_sys = PyImport_Import(pName_sys);

//        Py_XDECREF(pName_sys);
//        Py_XDECREF(pModule_sys);

//        PyObject *pName_sofa = PyUnicode_FromString("sofa");
//        PyObject *pModule_sofa = PyImport_Import(pName_sofa);

//        Py_XDECREF(pName_sofa);
//        Py_XDECREF(pModule_sofa);

}

void SofaPythonModule::initNumpy() {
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

}

}
