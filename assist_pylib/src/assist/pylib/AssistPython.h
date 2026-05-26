#pragma once

#include <assist/pylib/module/AssistPythonTypes.h>
#include <assist/pylib/module/AssistPythonModule.h>
#include <assist/pylib/module/ArgumentParser.h>
#include <functional>

namespace assist::pylib {

class AssistPython {
public:

    template<class T>
    static inline T * reinterpret_self(PyObject * self) {
        return AssistPythonModule::reinterpret_self<T>(self);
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

    static inline PyObject * returnError(std::string msg) {
        return AssistPythonModule::returnError(msg);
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
                    return AssistPythonModule::AssistPythonType::getPy<T>(val, PyValue);
                }
            }
        }

        return false;
    }

    template<class ... VArgs>
    static inline typename AssistPythonModule::ParsedArguments<VArgs...>::SPtr parseArguments(PyObject * args) {
        return AssistPythonModule::ArgumentParsing::parseArguments<VArgs...>(args);
    }

    template<class T>
    static inline PyObject * makePy(const T & obj) {
        return AssistPythonModule::AssistPythonType::makePy<T>(obj);
    }

    template<class T>
    static inline PyObject * makePyPtr(const T * obj) {
        return AssistPythonModule::AssistPythonType::makePyPtr<T>(obj);
    }

    template<class T>
    static inline PyObject * makePyCpy(const T & obj) {
        return AssistPythonModule::AssistPythonType::makePyCpy<T>(obj);
    }

    template<typename T, typename... Args >
    static inline PyObject* makePyNew(Args&&... args) {
        return AssistPythonModule::AssistPythonType::makePyNew<T>(args...);
    }

    template<typename T>
    static inline PyObject* makePyNew(T * obj) {
        return AssistPythonModule::AssistPythonType::makePyNew<T>(obj);
    }

    template<typename II>
    static inline PyObject* makePyList(II begin, II end, size_t size = 0) {
        PyObject * list = PyList_New(size);

        while(begin != end) {
            PyList_Append(list, AssistPython::makePyPtr(*begin));
            ++begin;
        }

        return list;
    }

    class RegisterPyAttribute {
    public:
        template<class T>
        RegisterPyAttribute & add(AssistPythonModule::AttributeMethod f) {
            AssistPythonModule::registerAttribute<T>(f);
            return *this;
        }

        operator int() { return 0; }

    };

    class RegisterPyBinding {
    public:

        template<class T>
        RegisterPyBinding & add(const char * command, const char * help, AssistPythonModule::SimpleFunctionBinding::FunctionBinding f) {
            AssistPythonModule::registerCommand<T>(command,help,f);
            return *this;
        }

        template<class T,class... Vargs>
        RegisterPyBinding & add_args(const char * command, const char * help, typename AssistPythonModule::ArgumentParsingFunctionBinding<T,Vargs...>::FunctionBinding f) {
            AssistPythonModule::registerCommandArgs<T,Vargs...>(command,help,f);
            return *this;
        }

        operator int() { return 0; }
    };


    class RegisterPyAttributes {
    public:

        RegisterPyAttributes() {}

        template<class T>
        RegisterPyAttributes & add(std::function<void(T *, PyObject * pyobj)> /*f*/) {
            return *this;
        }

        operator int() { return 0; }
    };

};



template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<double>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<double>(obj));
}
template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<unsigned>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<unsigned>(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<int>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<int>(obj));
}
template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<float>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<float>(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::string>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<std::string>(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<bool>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<bool>(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<PyArrayObject>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::vector<double>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<Vec3d>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<Rigid3d>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::vector<Rigid3d>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::vector<Vec3d>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}


template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::vector<Vec2i>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr AssistPythonModule::ArgumentCreator<std::vector<Vec2u>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}



}
