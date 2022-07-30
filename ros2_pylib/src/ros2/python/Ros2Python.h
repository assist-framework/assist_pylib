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

template<class... VArgs>
class ParsedArguments {
public:


    typedef std::shared_ptr<ParsedArguments<VArgs...>> SPtr;

    //Automatic cast the data to the Siem type
    template<int S>
    std::tuple_element_t<S, std::tuple<VArgs...>> * get() {
        return (std::tuple_element_t<S, std::tuple<VArgs...>> *) m_wrappers[S]->getData();
    }

    PyObject ** getObjects() { return m_objects; }

    PyWrapper::SPtr * getWrappers() { return m_wrappers; }

private:
    PyObject * m_objects[sizeof...(VArgs)];
    PyWrapper::SPtr m_wrappers[sizeof...(VArgs)];
};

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

    static unsigned size(PyObject * args) {
        return Py_SIZE(args);
    }

    static PyObject * returnError(std::string msg) {
        PyErr_SetString(PyExc_RuntimeError,msg.c_str());
        return NULL;
    }

//    template<class T, class VecType>
//    static bool vecFromNumPy(VecType & res,PyObject * object) {
//        _import_array();
//        PyArrayObject * array;
//        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
//        return SofaPythonTypes::vecFromNumPy<T>(res,array);
//    }

//    template<class T,class DATA_TYPE, int SIZE>
//    static PyObject * vecToNumPyMat_Cpy(int size,const T * data_ptr) {
//        _import_array();
//        return SofaPythonTypes::vecToNumPyMat_Cpy<T,DATA_TYPE,SIZE>(size,data_ptr);
//    }

//    template<class T,class DATA_TYPE, int SIZE>
//    static PyObject * vecToNumPyVec_Cpy(int size,const T * data_ptr) {
//        _import_array();
//        return SofaPythonTypes::vecToNumPyVec_Cpy<T,DATA_TYPE,SIZE>(size,data_ptr);
//    }

//    template<class VecType, class T,class DATA_TYPE, int SIZE>
//    static PyObject * vecToNumPy_Cpy(VecType & res) {
//        return vecToNumPy_Cpy<T,DATA_TYPE,SIZE>(res.size(),res.data());
//    }

//    template<class T,class DATA_TYPE, int SIZE>
//    static PyObject * vecToNumPy_Raw(int size,const T * data_ptr) {
//        _import_array();
//        return SofaPythonTypes::vecToNumPy_Raw<T,DATA_TYPE,SIZE>(size,data_ptr);
//    }

//    template<class T, class MatType>
//    static bool matFromNumPy(MatType & res,PyObject * object) {
//        _import_array();
//        PyArrayObject * array;
//        if (!PyArg_Parse(object, "O!", &PyArray_Type, &array)) return false;
//        return SofaPythonTypes::matFromNumPy<T>(res,array);
//    }

//    template<class T, class MatType>
//    static PyObject * matToNumPy_Cpy(MatType & res) {
//        _import_array();
//        return SofaPythonTypes::matToNumPy_Cpy<T>(res);
//    }


    static inline bool getFromKwd(PyArgument & v,std::string kw,PyObject * kwds) {
        if (kwds != NULL && Py_SIZE(kwds)>0) {
            PyObject *PyKey, *PyValue;
            Py_ssize_t PyPos = 0;
            while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
                PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
                std::string key (PyBytes_AS_STRING(key_bytes));
                if (key == kw) {
                    v.m_argument = PyValue;
                    return true;
                }
            }
        }

        return false;

    }

    template<class... VArgs>
    static inline bool parseArguments(PyObject * args, VArgs & ... parsed_args) {
        std::string parse_pack;

        // Lambda loop over arguments
        ([&] {
            PyArgument  * tmp = &parsed_args; //check type
            if (tmp==NULL) std::cerr << "Provided parsed argument is null" << std::endl;;
            parse_pack.push_back('O');
        } (), ...);

        if (! PyArg_ParseTuple(args, parse_pack.c_str(), &parsed_args...)) return false;
        return true;
    }

    template<std::size_t...  Idx>
    static inline bool parseArguments_unpack(PyObject * args,
                                             const char * str,
                                             std::index_sequence<Idx...>,
                                             void ** addr) {
        return PyArg_ParseTuple(args, str, addr[Idx]...);
    }

    template<class ... VArgs>
    static inline typename ParsedArguments<VArgs...>::SPtr parseArguments(PyObject * args) {
        constexpr unsigned SIZE = sizeof...(VArgs);
        if (size(args) != SIZE) return NULL;

        std::string parse_pack;

        void * addr[SIZE];

        auto res = typename ParsedArguments<VArgs...>::SPtr(new ParsedArguments<VArgs...>());
        PyObject ** objects = res->getObjects();
        PyWrapper::SPtr * wrappers = res->getWrappers();

        for (unsigned i=0;i<SIZE;i++) {
            parse_pack.push_back('O');
            addr[i] = &objects[i];
        }

        if (! parseArguments_unpack(args, parse_pack.c_str(), std::index_sequence_for<VArgs...>{}, addr))
            return NULL;


        unsigned i=0;
        ([&] {// Lambda loop over arguments
            const std::type_info & p = typeid(VArgs);

            PyObject * arg_i = objects[i];

            PyWrapper::SPtr w = Ros2PythonModule::reinterpret_base(arg_i);
            if (w != NULL && w->isType(p)) wrappers[i] = w;
            else wrappers[i] = NULL;
        } (), ...);

        for (unsigned i=0;i<SIZE;i++) {
            if (wrappers[i] == NULL)
                return NULL;
        }

        return res;
    }


    static inline PyObject * returnArguments(PyArgument & arg) {
        if (arg.m_argument==NULL) return returnError("Provided parsed argument is null");
        return arg.m_argument;
    }

    template<class... VArgs>
    static PyObject * returnArguments(VArgs & ... args) {
        constexpr unsigned SIZE = sizeof...(VArgs);

        PyObject* pArgs = PyTuple_New(SIZE);

        unsigned i=0;
        ([&] {
            PyObject * object = args.m_argument;
            if (object==NULL) return returnError("Provided parsed argument is null");
            PyTuple_SetItem(pArgs, i, object);
            i++;
        } (), ...);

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

        template<class T>
        RegisterCommand & add(const char * command, const char * help, PyWrapper::Function f) {
            Ros2PythonModule::registerCommand(typeid(T), command,help,f);
            return *this;
        }

        operator int() { return 0; }
    };
};

}
