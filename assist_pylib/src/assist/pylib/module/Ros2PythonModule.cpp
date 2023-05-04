/////////////////////////////////////////////////////////////////////////////////
///////This is to import the module from python//////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////


#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/module/Ros2PythonModule.h>
#include <assist/pylib/module/PyLibModule.h>
#include <assist/core/helper/FileRepository.h>

#define QUOTE(x) Q(x)
#define Q(x) #x

#define DEBUG_PRINT(A)

namespace assist::python {

static PyObject* s_assistModule = NULL;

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

PyObject * getPyRos2ObjectType(PyWrapper::SPtr wrapper) {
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

    return PyType_FromSpec(&spec);
}

PyMODINIT_FUNC PyInit_libassist_pylib(void) {
    if (PyType_Ready(&PyRos2ObjectType) < 0) return NULL;

    s_assistModule = PyModule_Create(PyLibModule::getModule());
    if (s_assistModule == NULL) return NULL;

    PyModule_AddObject(s_assistModule, "Ros2Object", (PyObject *)&PyRos2ObjectType);

    return s_assistModule;
}

PyObject* Ros2PythonModule::createPyObject(PyWrapper::SPtr sptr) {
#ifdef OLD_ATTTRO
    PyObject * pInst = PyObject_CallObject((PyObject *)&PyRos2ObjectType, NULL);
#else
    PyObject * pInst = PyObject_CallObject(getPyRos2ObjectType(sptr), NULL);
#endif
    if (pInst==NULL) {
        return Ros2Python::returnError("PyObject_CallObject is null you have an untracted error");
    }

    PyRos2Object * ros2 = reinterpret_cast<PyRos2Object*>(pInst);
    ros2->sptr=sptr;
//    Py_INCREF(pInst);
    DEBUG_PRINT("ALLOC OBJECT : " << (long) pInst << " type = " << ros2->sptr->getTypeName());
    return pInst;
}

PyWrapper::SPtr Ros2PythonModule::reinterpret_base(PyObject * self) {
    if (!PyObject_TypeCheck(self,&PyRos2ObjectType)) {
//        std::cout << "Error Cannot cast the Object as a getPyRos2ObjectType" << std::endl;
        return NULL;
    }

    PyRos2Object* so = reinterpret_cast<PyRos2Object*>(self);
    if (so) return so->sptr;

    std::cout << "The shared ptr is null" << std::endl;
    return NULL;
}

void Ros2PythonModule::initModule() {
    wchar_t name[] = L"libassist_pylib";
    Py_SetProgramName(name);

    PyImport_AppendInittab("libassist_pylib", &PyInit_libassist_pylib);
    Py_Initialize();

    PyRun_SimpleString("import sys");
    PyRun_SimpleString("import libassist_pylib as pylib");

    initNumpy();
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

std::vector<ModuleCommand> Ros2PythonModule::listPyCommands(const char * module) {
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

void Ros2PythonModule::getCommands(const std::type_info& p, PyWrapper::MapCommand::Map & res) {
    const FactoryType & factory = getFactory();

    for (auto it=factory.cbegin();it!=factory.cend();it++) {
        //first is the cast function
        if (it->first->canCast(p)) {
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

//This buffer is needed for the upcast function but we don't really use it. We just need that it has sufficient size
//I choose 32 int but I don't really know which size is necessary
//If I understand correctly it stores the pointer in the casted type but if we allocate only one pointer size it sometimes crashes (for complex types)
static int s_buffer_upcast_tmp[32];

class CanCast_abi : public CanCast {
public:

    CanCast_abi(const __cxxabiv1::__class_type_info* t) : m_type(t) {}

    bool canCast(const std::type_info & p) override {
        return p.__do_upcast(m_type,
                             (void**)&s_buffer_upcast_tmp);
    }

    bool isEq(const std::type_info & p) override {
        return *m_type == p;
    }

private:
    const __cxxabiv1::__class_type_info* m_type;
};

class CanCast_default : public CanCast {
public:

    CanCast_default(const std::type_info & p) : m_type(p) {}

    bool canCast(const std::type_info & p) override {
        return p == m_type;
    }

    bool isEq(const std::type_info & p) override {
        return p == m_type;
    }

private:
    const std::type_info & m_type;
};

PyWrapper::MapCommand & Ros2PythonModule::getCommandFactory(const std::type_info & p) {
    FactoryType & factory = Ros2PythonModule::getFactory();

    for (auto it=factory.begin();it!=factory.end();it++) {
        if (it->first->isEq(p)) //if the object is already build we append to it
            return it->second;
    }

    const std::type_info & info = p;
    const __cxxabiv1::__class_type_info * abi_type = dynamic_cast<const __cxxabiv1::__class_type_info*>(&info);

    CanCast::UPtr caster;
    if (abi_type) caster = CanCast::UPtr(new CanCast_abi(abi_type));
    else caster = CanCast::UPtr(new CanCast_default(info));

    PyWrapper::MapCommand & command_factory = factory[std::move(caster)];

    return command_factory;
}

void Ros2PythonModule::registerCommand(const std::type_info & p,const char * command, const char * help, PyWrapper::Function f) {
    PyWrapper::MapCommand & command_factory = getCommandFactory(p);
    std::string typeName = assist::core::helper::NameDecoder::decodeFullName(p);

    if (command_factory.map.find(command) != command_factory.map.cend()) {
//                std::string type = sofa::core::objectmodel::BaseClass::decodeClassName(typeid(T));
//                std::string templateName = sofa::core::objectmodel::BaseClass::decodeTemplateName(typeid(T));
        std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
        return;
    }

    command_factory.name = typeName;
    command_factory.map[command] = PyWrapper::FunctionBinding(help,f);
}

}
