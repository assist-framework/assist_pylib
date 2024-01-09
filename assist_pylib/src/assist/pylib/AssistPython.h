#pragma once

#include <assist/pylib/AssistPythonTypes.h>
#include <assist/pylib/module/AssistPythonModule.h>
#include <functional>
#include <map>
#include <memory>

namespace assist::python {

class AssistPython {
public:

    template<class T>
    static T * reinterpret_self(PyObject * self) {
        PyWrapper::SPtr base = AssistPythonModule::reinterpret_base(self);
        if (base==NULL) return NULL;

        T * res;
        base->doCast(typeid(T),(void**) &res);
        return res;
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
        if (pFunc == NULL) return AssistPython::returnError("Error the function is NULL");

        PyObject * pReturn = PyObject_CallObject(pFunc, args);
        Py_XDECREF(pFunc);

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");

        return pReturn;
    }



    static ModuleCommand getPyFunction(const char * fctName, const char * module) {
        if (std::string(fctName).empty())
            return ModuleCommand();

        PyObject *pName = PyUnicode_FromString(module);
        if (pName == NULL) return ModuleCommand();

        PyObject *pModule = PyImport_Import(pName);
        Py_XDECREF(pName);
        if (pModule == NULL) return ModuleCommand();

        PyObject * pFunc = PyObject_GetAttrString(pModule, fctName);
        Py_XDECREF(pModule);
        if (pFunc == NULL) return ModuleCommand();

        return ModuleCommand(fctName,pFunc);
    }

    static std::vector<ModuleCommand> listPyCommands(const char * module) {
        return AssistPythonModule::listPyCommands(module);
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

    static std::string type(PyObject * args) {
        return std::string(Py_TYPE(args)->tp_name);
    }

    static PyObject * returnError(std::string msg) {
        PyErr_SetString(PyExc_RuntimeError,msg.c_str());
        return PyExc_RuntimeError;
    }

    template<class T>
    static inline bool getFromKwd(T& val, std::string kw,PyObject * kwds) {
        if (kwds != NULL && Py_SIZE(kwds)>0) {
            PyObject *PyKey, *PyValue;
            Py_ssize_t PyPos = 0;
            while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
                PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
                std::string key (PyBytes_AS_STRING(key_bytes));
                if (key == kw) {
                    return AssistPythonType::getPy<T>(val, PyValue);
                }
            }
        }

        return false;
    }

    template<class ... VArgs>
    static inline typename ParsedArguments<VArgs...>::SPtr parseArguments(PyObject * args) {
        auto res = typename ParsedArguments<VArgs...>::SPtr(new ParsedArguments<VArgs...>());

        constexpr unsigned SIZE = sizeof...(VArgs);
        if (size(args) != SIZE) {
            res->setError("Wrong number of parameters");
            return res;
        }

        std::index_sequence_for<VArgs...> seqId{};

        std::string parse_pack;

        void * addr[SIZE];
        PyObject * objects[SIZE];

        for (unsigned i=0;i<SIZE;i++) {
            parse_pack.push_back('O');
            addr[i] = &objects[i];
        }

        if (! parseArguments_unpack(args, parse_pack.c_str(), seqId, addr)) {
            res->setError("Cannot unpack parameters");
            return res;
        }

        unsigned i=0;
        ([&] {// Lambda loop over arguments
//            const std::type_info & p = typeid(VArgs);
            PyObject * arg_i = objects[i];
            res->template createArgument<VArgs>(i, arg_i);
            i++;
        } (), ...);

        return res;
    }

//    template<class T>
//    static PyObject* createPyObject(T * obj) {
//        PyWrapper::SPtr wrapper(new TPyWrapper<T>(obj));
//        return AssistPythonModule::createPyObject(wrapper);
//    }



    template<class T>
    static inline PyObject * makePy(const T & obj) {
        return AssistPythonType::makePy<T>(obj);
    }

    template<class T>
    static inline PyObject * makePyPtr(const T * obj, const std::type_info & derived = typeid(T)) {
        return AssistPythonType::makePyPtr<T>(const_cast<T*>(obj),derived);
    }

    template<class T>
    static inline PyObject * makePyCpy(const T & obj) {
        return AssistPythonType::makePyCpy<T>(obj);
    }

    template<typename T, typename... Args >
    static inline PyObject* makePyNew(Args&&... args) {
        return AssistPythonType::makePyNew<T>(args...);
    }

    template<typename T>
    static inline PyObject* makePyNew(T * obj) {
        return AssistPythonType::makePyNew<T>(obj);
    }

    class RegisterCommand {
    public:

        RegisterCommand() {}

        template<class T>
        RegisterCommand & add(const char * command, const char * help, PyWrapper::Function f) {
            AssistPythonModule::registerCommand<T>(command,help,f);
            return *this;
        }

        operator int() { return 0; }
    };

    static void init() { AssistPythonModule::init(); }

private:
    template<std::size_t...  Idx>
    static inline bool parseArguments_unpack(PyObject * args,
                                             const char * str,
                                             std::index_sequence<Idx...>,
                                             void ** addr) {
        return PyArg_ParseTuple(args, str, addr[Idx]...);
    }

};

}
