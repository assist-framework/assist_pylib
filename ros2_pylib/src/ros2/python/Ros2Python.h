#pragma once

#include <ros2/python/Ros2PythonTypes.h>
#include <ros2/python/module/Ros2PythonModule.h>
#include <functional>
#include <map>
#include <memory>
#include <ros2/flow/Context.h>
#include <ros2/flow/BaseObject.h>
#include <cxxabi.h>

namespace ros2::python {

class Ros2Python {
public:

    template<class T>
    inline static NPY_TYPES getNpyType() { return NPY_VOID; }

    template<class T>
    static T * reinterpret_self(PyObject * self) {
        PyWrapper::SPtr base = Ros2PythonModule::reinterpret_base(self);
        if (base==NULL) return NULL;

        return reinterpret_cast<T*>(base->getData());
        return NULL;
    }

//    template<class T>
//    static T * dynamic_py_cast(PyObject * self) {
//        PyWrapper::SPtr base = Ros2PythonModule::reinterpret_base(self);
//        if (base==NULL) {
//            std::cout << "Cannot cast base wrapper" << std::endl;
//            return NULL;
//        }

//        std::cout << "OK BASE PTR = " << base << std::endl;

//        typename TPyWrapper<T>::SPtr wrapper = std::dynamic_pointer_cast<TPyWrapper<T>>(base);
//        if (wrapper==NULL) {
//            std::cout << "Cannot cast TWrapper " << std::endl;
//            return NULL;
//        }

//        std::cout << "OK CAST WRAPPER : " << flow::helper::NameDecoder::decodeFullName(typeid(T)) << std::endl;

//        return wrapper->getData();
//    }

    static bool executePyFile(const char * filename) {
        //Load the file and define all the function in the python environement
        FILE* fp = fopen(filename, "r");
        if (! fp) {
            std::cerr << std::string("CANNOT OPEN ").append(filename) << std::endl;
            return false;
        }

        PyErr_Clear();
        PyRun_SimpleFile(fp, filename);
        if (PyErr_Occurred()) PyErr_Print();

        fclose(fp);

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");

        return true;
    }

    static PyObject *buildArguments(const char *format,...) {
        va_list va;
        va_start( va, format );

        PyObject* pArgs = Py_VaBuildValue( (char*)format, va );
        va_end( va );

        if ( ! pArgs ) {
            PyErr_Print();
            return NULL;
        }

        if ( ! PyTuple_Check( pArgs ) ) {    // if only one arg ...
            PyObject* t = PyTuple_New( 1 );
            PyTuple_SET_ITEM( t, 0, pArgs );
            pArgs = t;
        }

        return pArgs;
    }

    static PyObject *executePyFunction(const char * fctName, PyObject *args) {
    //    std::string command;
    //    command.append("if (\"").append(fctName).append("\" in dir()):\n");
    //    command.append("    ").append(fctName).append("()\n");
    //    PyRun_SimpleString(command.c_str());
    //    if (PyErr_Occurred()) PyErr_Print();
    //    PyRun_SimpleString("sys.stdout.flush()");
    //    PyRun_SimpleString("sys.stderr.flush()");

        PyObject *pName = PyUnicode_FromString("__main__");
        if (pName == NULL) return NULL;

        PyObject *pModule = PyImport_Import(pName);
        Py_XDECREF(pName);
        if (pModule == NULL) return NULL;

        PyObject * pFunc = PyObject_GetAttrString(pModule, fctName);
        Py_XDECREF(pModule);
        if (pFunc == NULL) return NULL;

        PyObject * pReturn = PyObject_CallObject(pFunc, args);
        Py_XDECREF(pFunc);

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");

        return pReturn;
    }

    static void executeCommand(const std::string & command) {
        PyErr_Clear();
        PyRun_SimpleString(command.c_str());
        if (PyErr_Occurred()) PyErr_Print();

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");
    }

    static PyObject * returnNone() {
        Py_RETURN_NONE;
    }

    static PyObject * getAttribute(PyObject * res,const char * name) {
        return PyObject_GetAttrString(res,name);
    }

    static unsigned size(PyObject * args) {
        return Py_SIZE(args);
    }

    static PyObject * error(std::string msg) {
        PyErr_SetString(PyExc_RuntimeError,msg.c_str());
        return NULL;
    }

    static PyObject * error(PyObject * self,const char * msg) {
        PyErr_SetString(self,msg);
        return NULL;
    }


    template<class T, class VecType>
    static bool vecFromNumPy(VecType & res,PyObject * object) {
        _import_array();
        PyArrayObject * array;
        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
        return SofaPythonTypes::vecFromNumPy<T>(res,array);
    }

    template<class T, class VecType>
    static PyObject * vecToNumPy_Cpy(VecType & res) {
        _import_array();
        return SofaPythonTypes::vecToNumPy_Cpy<T>(res);
    }

    template<class T>
    static PyObject * vecToNumPy_Cpy(int size,const T * data_ptr) {
        _import_array();
        return SofaPythonTypes::vecToNumPy_Cpy<T>(size,data_ptr);
    }

    template<class T>
    static PyObject * vecToNumPy_Raw(int size,const T * data_ptr) {
        _import_array();
        return SofaPythonTypes::vecToNumPy_Raw<T>(size,data_ptr);
    }

    template<class T, class MatType>
    static bool matFromNumPy(MatType & res,PyObject * object) {
        _import_array();
        PyArrayObject * array;
        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
        return SofaPythonTypes::matFromNumPy<T>(res,array);
    }

    template<class T, class MatType>
    static PyObject * matToNumPy_Cpy(MatType & res) {
        _import_array();
        return SofaPythonTypes::matToNumPy_Cpy<T>(res);
    }


    template<class T>
    static bool getFromKwd(T & v,std::string kw,PyObject * kwds) {
        if (kwds != NULL && Py_SIZE(kwds)>0) {
            PyObject *PyKey, *PyValue;
            Py_ssize_t PyPos = 0;
            while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
                PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
                std::string key (PyBytes_AS_STRING(key_bytes));
                if (key == kw) return SofaPythonTypes::getPy(v,PyValue);
            }
        }

        return false;

    }

    static std::string getType(PyObject * args) {
        return std::string(Py_TYPE(args)->tp_name);
    }

    template<class T>
    static PyObject * makePy(T v) {
        return SofaPythonTypes::makePy<T>(v);
    }

    template<class T>
    static T * getPyObject(PyObject * args) {
        PyObject * args1;
        if (! PyArg_ParseTuple(args, "O", &args1)) return NULL;

        PyWrapper::SPtr wrapper = Ros2PythonModule::reinterpret_base(args1);
        if (wrapper == NULL) return NULL;

        typename TPyWrapper<T>::SPtr twrapper = std::dynamic_pointer_cast<TPyWrapper<T>>(wrapper);
        if (!twrapper) return NULL;

        return (T*) twrapper->getData();
    }

    template<class T>
    static bool getPy(T & val1, PyObject * args) {
        PyObject * args1;
        if (! PyArg_ParseTuple(args, "O", &args1)) return false;

        return SofaPythonTypes::getPy<T>(val1,args1);
    }

    template<class T1,class T2>
    static bool getPy(T1 & val1, T2 & val2, PyObject * args) {
        PyObject * args1;
        PyObject * args2;
        if (! PyArg_ParseTuple(args, "OO", &args1,&args2)) return false;

        if (! SofaPythonTypes::getPy<T1>(val1,args1)) return false;
        if (! SofaPythonTypes::getPy<T2>(val2,args2)) return false;
        return true;
    }

    template<class T1,class T2,class T3>
    static bool getPy(T1 & val1, T2 & val2,T2 & val3, PyObject * args) {
        PyObject * args1;
        PyObject * args2;
        PyObject * args3;
        if (! PyArg_ParseTuple(args, "OOO", &args1,&args2,&args3)) return false;

        if (! SofaPythonTypes::getPy<T1>(val1,args1)) return false;
        if (! SofaPythonTypes::getPy<T2>(val2,args2)) return false;
        if (! SofaPythonTypes::getPy<T3>(val3,args3)) return false;
        return true;
    }

    static PyObject * makeTuple(std::initializer_list<PyObject*> pyobjects) {
        PyObject* pArgs = PyTuple_New(pyobjects.size());

        unsigned i=0;
        for(auto it=pyobjects.begin();it!=pyobjects.end();it++) {
            PyTuple_SetItem(pArgs, i, *it);
            i++;
        }

        return pArgs;
    }


    template<class T>
    static PyObject* createPyObject(T * obj) {
        PyWrapper::SPtr wrapper(new TPyWrapper<T>(obj));
        return Ros2PythonModule::createPyObject(wrapper);
    }

    template<typename T, typename... Args >
    static PyObject* createNewPyObject(Args&&... args) {
        PyWrapper::SPtr wrapper(new TPyWrapper<T*>(new T(args...)));
        return Ros2PythonModule::createPyObject(wrapper);
    }

    class RegisterCommand {
    public:

        RegisterCommand() {}

//        template<class Internal, class T>
//        static bool castInternalObject(Internal * base) {
//            return dynamic_cast<T*>(base) != NULL;
//        }

//        template<class T>
//        static bool castRegisteredObject(const std::type_info& p) {
////            if (auto bo = dynamic_cast<TPyWrapper<ros2::flow::BaseObject>*>(base))
////                return castInternalObject<ros2::flow::BaseObject,T>(bo->getData());

////            return dynamic_cast<TPyWrapper<T>*>(base) != NULL;

//            std::cout << "CAST " << typeid(T).name() << std::endl;
//            std::cout << "CAST " << p.name() << std::endl;
//            const __cxxabiv1::__si_class_type_info* test = dynamic_cast<const __cxxabiv1::__si_class_type_info*>(&p);
//            if (test) {
//                std::cout << "TEST OK" << std::endl;
//                std::cout << "INTERNAL TEST " << (typeid(T) == *test->__base_type) << std::endl;
//                return typeid(T) == *test->__base_type ;
//            }

//            std::cout << "TEST NON OK" << std::endl;
//            return false;
//        }

        template<class T>
        RegisterCommand & add(const char * command, const char * help, PyWrapper::Function f) {
            Ros2PythonModule::FactoryType & factory = Ros2PythonModule::getFactory();

            const std::type_info & info = typeid(T);
            const __cxxabiv1::__class_type_info * abi_type = dynamic_cast<const __cxxabiv1::__class_type_info*>(&info);

            if (! abi_type) {
                std::cerr << "Cannot create __cxxabiv1 class for command " << command << " in class " << ros2::flow::helper::NameDecoder::decodeClassName(typeid(T)) << std::endl;
                return *this;
            }

            PyWrapper::MapCommand & command_factory = factory[abi_type];
            std::string typeName = ros2::flow::helper::NameDecoder::decodeClassName(typeid(T));

            if (command_factory.map.find(command) != command_factory.map.cend()) {
//                std::string type = sofa::core::objectmodel::BaseClass::decodeClassName(typeid(T));
//                std::string templateName = sofa::core::objectmodel::BaseClass::decodeTemplateName(typeid(T));
                std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
                return *this;
            }

            command_factory.name = typeName;
            command_factory.map[command] = PyWrapper::FunctionBinding(help,f);

            return *this;
        }

        operator int() { return 0; }
    };
};

}
