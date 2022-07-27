/////////////////////////////////////////////////////////////////////////////////
///////This is to import the module from python//////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


#include <ros2/python/Ros2Python.h>
#include <ros2/python/module/Ros2PythonModule.h>
#include <ros2/python/module/commands.h>
#include <ros2/flow/helper/FileRepository.h>

//#define OLD_ATTTRO



#define QUOTE(x) Q(x)
#define Q(x) #x

#define DEBUG_PRINT(A)
//#define DEBUG_PRINT(A) std::cout << A << std::endl;

namespace ros2::python {

//Python object containing a ros2base sptr and the map of binding functions avalaible
typedef struct {
    PyObject_HEAD
    PyWrapper::SPtr sptr = NULL;
} PyRos2Object;

static void PyRos2Object_dealloc(PyRos2Object* self) {
    DEBUG_PRINT("DEALOC OBJECT : " << (long) self << " type = " << self->sptr->getTypeName());
    self->sptr = NULL; // call destructor of shared pointer
    Py_TYPE(self)->tp_free((PyObject*)self);
}

#ifdef OLD_ATTTRO

//Object created when a function is called
typedef struct {
    PyObject_HEAD
    PyObject * calling_object;
    PyWrapper::Function func;
} PyRos2Function;

void PyRos2Function_dealloc(PyRos2Function* self) {
    DEBUG_PRINT("DEALOC FUNCTION : " << (long) self);
//    Py_XDECREF(self);
    Py_TYPE(self)->tp_free((PyObject*)self);
}

static PyObject *PyRos2Function_callNoParams(PyObject *self, PyObject *args, PyObject * kwargs) {
    PyRos2Function * f = reinterpret_cast<PyRos2Function*>(self);
    DEBUG_PRINT("> CALL " << (long) self << " on object " << (long) f->calling_object);
    PyObject * res = f->func(f->calling_object,args,kwargs);
    DEBUG_PRINT("< CALL " << (long) self);
    Py_CLEAR(self); // delete function
    Py_XDECREF(f->calling_object); // remove protection of calling object
    return res;
}

static PyTypeObject PyRos2FunctionType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "ros2.Ros2Function",             /* tp_name */
    .tp_basicsize = sizeof(PyRos2Function),             /* tp_basicsize */
    0,                         /* tp_itemsize */
    .tp_dealloc = (destructor) PyRos2Function_dealloc, /* tp_dealloc */
    0,                         /* tp_print */
    0,                         /* tp_getattr */
    0,                         /* tp_setattr */
    0,                         /* tp_reserved */
    0,                         /* tp_repr */
    0,                         /* tp_as_number */
    0,                         /* tp_as_sequence */
    0,                         /* tp_as_mapping */
    0,                         /* tp_hash  */
    .tp_call = PyRos2Function_callNoParams,                         /* tp_call */
    0,                         /* tp_str */
    0,//.tp_getattro = PyRos2Object_getattro,                         /* tp_getattro */
    0,                         /* tp_setattro */
    0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Ros2 Command Callable objects",           /* tp_doc */
    0,                         /* tp_traverse */
    0,                         /* tp_clear */
    0,                         /* tp_richcompare */
    0,                         /* tp_weaklistoffset */
    0,                         /* tp_iter */
    0,                         /* tp_iternext */
    .tp_methods = NULL, //PyRos2Object_methods,             /* tp_methods */
    .tp_members = NULL, //Ros2_members,             /* tp_members */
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

static PyWrapper::Function findCommand(unsigned size, PyMethodDef * methods, const char * method) {
    for (unsigned i=0;i<size;i++) {
        if (!strcmp(method,methods[i].ml_name)) {
            return (PyWrapper::Function) methods[i].ml_meth;
        }
    }
    return NULL;
}

/* The Test.__getattr__() instance method for obtaining instance attributes. */
static PyObject * PyRos2Object_getattro(PyObject *self, PyObject *attrs) {
    /* The variable name and object name. */
    PyObject *objname_bytes = PyUnicode_AsEncodedString(attrs, "utf-8", "strict");
    char *objname = PyBytes_AsString(objname_bytes);

    PyRos2Object * object = reinterpret_cast<PyRos2Object*>(self);

    PyWrapper::Function func = findCommand(object->sptr->getNbCommands(),
                                           object->sptr->getMethods(),
                                           objname);
    if (func == NULL) {
        std::cerr << "Cannot find command " << objname << " in object " << object->sptr->getTypeName() << std::endl;
        std::cout << "Avalaible commands are : " << std::endl;
        for (unsigned i=0;i<object->sptr->getNbCommands();i++) {
            std::cout << " - " << object->sptr->getMethods()[i].ml_name << std::endl;
        }

        return PyObject_GenericGetAttr((PyObject *)self, attrs);
    }

    //Create The function
    PyObject * pInst = PyObject_CallObject((PyObject *)&PyRos2FunctionType, NULL);
    PyRos2Function * ros2callable = reinterpret_cast<PyRos2Function*>(pInst);
    ros2callable->calling_object=self;
    ros2callable->func=func;
    Py_INCREF(pInst); // add referece to function to avoid garbage
    Py_INCREF(self); // protect the calling object until the end of the function exectution

    DEBUG_PRINT("ALLOC FUNCTION : " << (long) pInst);

    return pInst;
}

static PyTypeObject PyRos2ObjectType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "Ros2Object",             /* tp_name */
    .tp_basicsize = sizeof(PyRos2Object),             /* tp_basicsize */
    0,                         /* tp_itemsize */
    .tp_dealloc = (destructor)PyRos2Object_dealloc, /* tp_dealloc */
    0,                         /* tp_print */
    0,                         /* tp_getattr */
    0,                         /* tp_setattr */
    0,                         /* tp_reserved */
    0,                         /* tp_repr */
    0,                         /* tp_as_number */
    0,                         /* tp_as_sequence */
    0,                         /* tp_as_mapping */
    0,                         /* tp_hash  */
    0,//.tp_call = PyRos2Object_callFunc,                         /* tp_call */
    0,                         /* tp_str */
    .tp_getattro = PyRos2Object_getattro,                         /* tp_getattro */
    0,//.tp_setattro = PyRos2Object_setattro,                         /* tp_setattro */
    0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Ros2 Command objects",           /* tp_doc */
    0,                         /* tp_traverse */
    0,                         /* tp_clear */
    0,                         /* tp_richcompare */
    0,                         /* tp_weaklistoffset */
    0,                         /* tp_iter */
    0,                         /* tp_iternext */
    .tp_methods = NULL,        /* tp_methods */
    .tp_members = NULL,        //Ros2_members,             /* tp_members */
    0,                         /* tp_getset */
    0,                         /* tp_base */
    0,                         /* tp_dict */
    0,                         /* tp_descr_get */
    0,                         /* tp_descr_set */
    0,                         /* tp_dictoffset */
    .tp_init = NULL, //(initproc)Ros2_init,      /* tp_init */
    .tp_alloc = PyType_GenericAlloc,                         /* tp_alloc */
    .tp_new = PyType_GenericNew,                 /* tp_new */
};

#else

static PyTypeObject PyRos2ObjectType = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "Ros2Object",             /* tp_name */
    .tp_basicsize = sizeof(PyRos2Object),             /* tp_basicsize */
    0,                         /* tp_itemsize */
    .tp_dealloc = (destructor)PyRos2Object_dealloc, /* tp_dealloc */
    0,                         /* tp_print */
    0,                         /* tp_getattr */
    0,                         /* tp_setattr */
    0,                         /* tp_reserved */
    0,                         /* tp_repr */
    0,                         /* tp_as_number */
    0,                         /* tp_as_sequence */
    0,                         /* tp_as_mapping */
    0,                         /* tp_hash  */
    0,//.tp_call = PyRos2Object_callFunc,                         /* tp_call */
    0,                         /* tp_str */
    0,                         /* tp_getattro */
    0,//.tp_setattro = PyRos2Object_setattro,                         /* tp_setattro */
    0,                         /* tp_as_buffer */
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,   /* tp_flags */
    .tp_doc = "Ros2 Command objects",           /* tp_doc */
    0,                         /* tp_traverse */
    0,                         /* tp_clear */
    0,                         /* tp_richcompare */
    0,                         /* tp_weaklistoffset */
    0,                         /* tp_iter */
    0,                         /* tp_iternext */
    .tp_methods = NULL,        /* tp_methods */
    .tp_members = NULL,        //Ros2_members,             /* tp_members */
    0,                         /* tp_getset */
    0,                         /* tp_base */
    0,                         /* tp_dict */
    0,                         /* tp_descr_get */
    0,                         /* tp_descr_set */
    0,                         /* tp_dictoffset */
    .tp_init = NULL, //(initproc)Ros2_init,      /* tp_init */
    .tp_alloc = PyType_GenericAlloc,                         /* tp_alloc */
    .tp_new = PyType_GenericNew,                 /* tp_new */
};

PyTypeObject * getPyRos2ObjectType(PyWrapper::SPtr wrapper) {
    PyType_Slot my_slots[] = {
        { Py_tp_doc, wrapper->getTypeName() },
        { Py_tp_base, &PyRos2ObjectType },
        { Py_tp_methods, wrapper->getMethods() },
//        { Py_tp_getattr, (void*) &PyObject_GenericGetAttr },
//        { Py_tp_getattro, (void*) &PyObject_GenericGetAttr },
        { 0 },
    };

    PyType_Spec spec = {
        "Ros2Object.derived", sizeof(PyRos2ObjectType), 0,
        Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HEAPTYPE, my_slots
    };

    return (PyTypeObject *) PyType_FromSpec(&spec);
}

#endif




//static PyObject * PyRos2Object_getattr(PyObject *self, char *attrs) {
//    return NULL;
//}

//static PyObject * PyRos2Object_getattro(PyObject *self, PyObject *attrs) {
//    return NULL;
//}


static PyMethodDef libros2_pylibMethods[] = {
    {"root",  ros2_root, METH_NOARGS, "Get the root context."},
    {"load_plugin",  ros2_load_plugin, METH_VARARGS, "Load a plugin."},
    {"load_gl",  ros2_load_gl, METH_VARARGS, "Activate/Desactivate gl loading."},
    {"load_qt",  ros2_load_qt, METH_VARARGS, "Activate/Desactivate qt loading."},
    {"list_plugins",  ros2_list_plugins, METH_VARARGS, "List plugins."},
    {"start",  ros2_start, METH_VARARGS, "Start scheduler."},
    {NULL, NULL, 0, NULL}        /* Sentinel */
};

static struct PyModuleDef libros2_pylibModule = {
    PyModuleDef_HEAD_INIT,
    "libros2_pylib",   /* name of module */
    NULL, /* module documentation, may be NULL */
    -1,       /* size of per-interpreter state of the module,
                 or -1 if the module keeps state in global variables. */
    libros2_pylibMethods,
    NULL,
    NULL,
    NULL,
    NULL
};

PyMODINIT_FUNC PyInit_libros2_pylib(void) {
    if (PyType_Ready(&PyRos2ObjectType) < 0) return NULL;

#ifdef OLD_ATTTRO
    if (PyType_Ready(&PyRos2FunctionType) < 0) return NULL;
#endif

    PyObject* m_ros2Object = PyModule_Create(&libros2_pylibModule);
    if (m_ros2Object == NULL) return NULL;

//    Py_INCREF(&PyRos2ObjectType);
    PyModule_AddObject(m_ros2Object, "Ros2.object", (PyObject *)&PyRos2ObjectType);

#ifdef OLD_ATTTRO
    PyModule_AddObject(m_ros2Object, "Ros2.function", (PyObject *)&PyRos2FunctionType);
#endif

//    PyObject* m_ros2Callable = PyModule_Create(&ros2module);
//    if (m_ros2Callable == NULL) return NULL;

//    if (! dlopen("libros2_pylib.so", RTLD_NOW | RTLD_LOCAL)) {
//        PyErr_SetString(PyExc_ImportError, dlerror());
//        return NULL;
//    }


    return m_ros2Object;
}

PyObject* Ros2PythonModule::createPyObject(PyWrapper::SPtr sptr) {
#ifdef OLD_ATTTRO
    PyObject * pInst = PyObject_CallObject((PyObject *)&PyRos2ObjectType, NULL);
#else
    PyObject * pInst = PyObject_CallObject((PyObject *)getPyRos2ObjectType(sptr), NULL);
#endif
    if (pInst==NULL) {
        return Ros2Python::error("PyObject_CallObject is null you have an untracted error");
    }

    PyRos2Object * ros2 = reinterpret_cast<PyRos2Object*>(pInst);
    ros2->sptr=sptr;
//    Py_INCREF(pInst);
    DEBUG_PRINT("ALLOC OBJECT : " << (long) pInst << " type = " << ros2->sptr->getTypeName());
    return pInst;
}

PyWrapper::SPtr Ros2PythonModule::reinterpret_base(PyObject * self) {
    if (!PyObject_TypeCheck(self,&PyRos2ObjectType)) {
        std::cout << "Error Cannot cast the Object as a getPyRos2ObjectType" << std::endl;
        return NULL;
    }

    PyRos2Object* so = reinterpret_cast<PyRos2Object*>(self);
    if (so) return so->sptr;

    std::cout << "The shared ptr is null" << std::endl;
    return NULL;
}

void Ros2PythonModule::initModule() {
    wchar_t name[] = L"libros2_pylib";
    Py_SetProgramName(name);

    PyImport_AppendInittab("libros2_pylib", &PyInit_libros2_pylib);
    Py_Initialize();

    //solve the unlinked to dynamic lib of python
//    dlopen("libpython3.8.so.1.0", RTLD_GLOBAL | RTLD_NOW );

    PyRun_SimpleString("import sys");
    PyRun_SimpleString("import libros2_pylib as pylib");

//    initNumpy();
}

void Ros2PythonModule::initNumpy() {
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
