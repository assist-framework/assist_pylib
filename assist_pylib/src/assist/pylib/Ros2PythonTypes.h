#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <iostream>
#include <vector>
#include <assist/pylib/module/Ros2PythonModule.h>

namespace assist::python {

template<class T>
class Ros2PythonTypeConversion;

template<>
class Ros2PythonTypeConversion<float> {
public:
    static NPY_TYPES getNpyType(){ return NPY_FLOAT; }
    static PyObject * makePy(const float * v) { return Py_BuildValue("f",*v); }
    static char getNpyChar() { return 'f'; }
    static bool getPy(PyObject * args,float * val) { return PyArg_Parse(args, "f", val); }
};

template<>
class Ros2PythonTypeConversion<double> {
public:
    static NPY_TYPES getNpyType(){ return NPY_DOUBLE; }
    static PyObject * makePy(const double * v) { return Py_BuildValue("d",*v); }
    static char getNpyChar() { return 'f'; }
    static bool getPy(PyObject * args,double * val) { return PyArg_Parse(args, "d", val); }
};

template<>
class Ros2PythonTypeConversion<int> {
public:
    static NPY_TYPES getNpyType(){ return NPY_INT; }
    static PyObject * makePy(const int * v) { return Py_BuildValue("i",*v); }
    static char getNpyChar() { return 'i'; }
    static bool getPy(PyObject * args,int * val) { return PyArg_Parse(args, "i", val); }
};

template<>
class Ros2PythonTypeConversion<char> {
public:
    static NPY_TYPES getNpyType(){ return (NPY_TYPES)26; }
    static PyObject * makePy(const char * v) { return Py_BuildValue("c",*v); }
    static char getNpyChar() { return 'c'; }
    static bool getPy(PyObject * args,char * val) { return PyArg_Parse(args, "c", val); }
};

//template<>
//class Ros2PythonTypeConversion<unsigned char> {
//public:
//    static NPY_TYPES getNpyType(){ return NPY_UBYTE; }
//    static PyObject * makePy(const unsigned char * v) { return Py_BuildValue("c",*v); }
//    static char getNpyChar() { return 'c'; }
//    static bool getPy(PyObject * args,unsigned char * val) { return PyArg_Parse(args, "c", val); }
//};

template<>
class Ros2PythonTypeConversion<unsigned> {
public:
    static NPY_TYPES getNpyType(){ return NPY_UINT; }
    static PyObject * makePy(const unsigned * v) { return Py_BuildValue("I",*v); }
    static char getNpyChar() { return 'I'; }
    static bool getPy(PyObject * args,unsigned * val) { return PyArg_Parse(args, "I", val); }
};

template<>
class Ros2PythonTypeConversion<bool> {
public:
    static NPY_TYPES getNpyType(){ return NPY_BOOL; }
    static PyObject * makePy(const bool * v) {
        if (v) Py_RETURN_TRUE;
        else Py_RETURN_FALSE;
    }
    static char getNpyChar() { return 'p'; }
    static bool getPy(PyObject * args,bool * val) { return PyArg_Parse(args, "p", &val); }
};

template<>
class Ros2PythonTypeConversion<std::string> {
public:
    static NPY_TYPES getNpyType(){ return NPY_STRING; }
    static PyObject * makePy(const std::string * v) { return Py_BuildValue("s",*v); }
    static char getNpyChar() { return 's'; }
    static bool getPy(PyObject * args,std::string * val) { return PyArg_Parse(args, "s", val); }
};

template<>
class Ros2PythonTypeConversion<unsigned long long> {
public:
    static NPY_TYPES getNpyType(){ return NPY_ULONGLONG; }
    static PyObject * makePy(const unsigned long long * v) { return Py_BuildValue("K",*v); }
    static char getNpyChar() { return 'K'; }
    static bool getPy(PyObject * args,unsigned long long * val) { return PyArg_Parse(args, "K", val); }
};

template<>
class Ros2PythonTypeConversion<PyArrayObject*> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const PyArrayObject** v) { return Py_BuildValue("O!",*v); }
    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args,PyArrayObject** val) { return PyArg_Parse(args, "O!", val); }
};

class Ros2PythonTypeFactory {
public:
    typedef bool (*GetPyFUNC)(...);
    typedef PyObject* (*MakePyFUNC)(...);
    typedef NPY_TYPES (*GetNpyType)();
    typedef char (*GetNpyChar)();

    Ros2PythonTypeFactory() {}

    Ros2PythonTypeFactory(GetPyFUNC getPyFUNC,MakePyFUNC makePyFUNC,GetNpyType getNpyType,GetNpyChar getNpyChar)
    : m_GetPyFUNC(getPyFUNC)
    , m_MakePyFUNC(makePyFUNC)
    , m_GetNpyType(getNpyType)
    , m_GetNpyChar(getNpyChar) {}

    template<class T>
    static inline int add_factory() {
        getMap()[typeid(T).hash_code()] = Ros2PythonTypeFactory((GetPyFUNC) &Ros2PythonTypeConversion<T>::getPy,
                                                                (MakePyFUNC) &Ros2PythonTypeConversion<T>::makePy,
                                                                (GetNpyType) &Ros2PythonTypeConversion<T>::getNpyType,
                                                                (GetNpyChar) &Ros2PythonTypeConversion<T>::getNpyChar);
        return getMap().size();
    }

    static const Ros2PythonTypeFactory & get(const std::type_info& info) {
        auto it = getMap().find(info.hash_code());
        if (it==getMap().cend()) return getDefault();
        else return it->second;
    }

    inline PyObject * makePy(void * data) { return m_MakePyFUNC(data); }

    inline bool getPy(PyObject *obj,void * data) { return m_GetPyFUNC(obj,data); }

    inline NPY_TYPES getNpyType() { return m_GetNpyType(); }

    inline char getNpyChar() { return m_GetNpyChar(); }



private:
    GetPyFUNC m_GetPyFUNC;
    MakePyFUNC m_MakePyFUNC;
    GetNpyType m_GetNpyType;
    GetNpyChar m_GetNpyChar;

    static std::map<std::size_t, Ros2PythonTypeFactory> & getMap();
    static const Ros2PythonTypeFactory & getDefault();


};

class Ros2PythonType {
public:


    template<class T>
    static inline NPY_TYPES getNpyType() {
        return Ros2PythonTypeConversion<T>::getNpyType();
    }

    template<class T>
    static inline char getNpyChar() {
        return Ros2PythonTypeConversion<T>::getNpyChar();
    }

    template<class T>
    static inline bool getPy(T & val, PyObject * obj) {
        return Ros2PythonTypeConversion<T>::getPy(obj,&val);
    }

    template<class T>
    static inline PyObject * makePy(const T & obj) {
        return Ros2PythonTypeConversion<T>::makePy(&obj);
    }

    //ptr type
    template<class T>
    static inline PyObject * makePyPtr(T * obj) {
        PyWrapper::SPtr wrapper(new TPyWrapperPtr<T>(obj));
        return Ros2PythonModule::createPyObject(wrapper);
    }

    //copy data to python object (delete if python delete the object)
    template<class T>
    static inline PyObject * makePyCpy(const T & obj) {
        PyWrapper::SPtr wrapper(new TPyWrapperCpy<T>(obj));
        return Ros2PythonModule::createPyObject(wrapper);
    }


    //copy data to python object (delete if python delete the object)
    template<class T, typename... Args>
    static inline PyObject * makePyNew(Args&&... args) {
        T * obj = new T(args...);
        PyWrapper::SPtr wrapper(new TPyWrapperNew<T>(obj));
        return Ros2PythonModule::createPyObject(wrapper);
    }
};












class PyArgument {
public:
    typedef std::unique_ptr<PyArgument> UPtr;

    PyArgument() : is_valid(true) {}

    virtual void * data() = 0;

    bool isValid() { return is_valid; }

    std::string & error() { return m_error; }

protected:
    std::string m_error;
    bool is_valid;

    void setError(const std::string & e) {
        is_valid = false;
        m_error = e;
    }
};

template<class T>
class WrapperArgument : public PyArgument {
public:

    WrapperArgument(PyObject * obj)
    : m_pointer(NULL) {
        PyWrapper::SPtr wrapper = Ros2PythonModule::reinterpret_base(obj);
		std::cout<<"WrapperArgument 1 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;

		if (wrapper==NULL) {
            std::stringstream str_err;
            str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
            return;
        }
		std::cout<<"WrapperArgument 2 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;
        m_pointer = std::dynamic_pointer_cast<TPyWrapper<T>>(wrapper);

        if (m_pointer==NULL) {
            std::stringstream str_err;
            str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << wrapper->getTypeName() << " is provided ";
            setError(str_err.str());
        }
    }

    void * data() override { return m_pointer->getData(); }

private:
    typename TPyWrapperPtr<T>::SPtr m_pointer;
};

template<class T>
class SimpleArgument : public PyArgument {
public:

    SimpleArgument(PyObject * obj) {
        if (! Ros2PythonType::getPy<T>(m_data,obj)) {
            std::stringstream str_err;
            str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) << " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
        }
    }

    void * data() override { return &m_data; }

private:
    T m_data;
};


class ArrayArgument : public PyArgument {
public:

    ArrayArgument(PyObject * obj) {
        if (! Ros2PythonType::getPy<PyArrayObject*>(m_data,obj)) {
            std::stringstream str_err;
            str_err << " PyArrayObject is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
        }
    }

    void * data() override { return m_data; }

private:
    PyArrayObject * m_data;
};

template<class T>
class ArgumentCreator {
public:

    static inline PyArgument::UPtr create(PyObject * obj) {
        return PyArgument::UPtr(new WrapperArgument<T>(obj));
    }

};

template<>
inline PyArgument::UPtr ArgumentCreator<double>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<double>(obj));
}
template<>
inline PyArgument::UPtr ArgumentCreator<unsigned>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<unsigned>(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<int>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<int>(obj));
}
template<>
inline PyArgument::UPtr ArgumentCreator<float>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<float>(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<std::string>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<std::string>(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<bool>::create(PyObject * obj) {
    return PyArgument::UPtr(new SimpleArgument<bool>(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<PyArrayObject>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}


template<class... VArgs>
class ParsedArguments {
public:

    template <std::size_t I, typename T, typename ...Ts>
    struct N_type_impl {
        using type = typename N_type_impl<I-1, Ts...>::type;
    };

    template <typename T, typename ...Ts>
    struct N_type_impl<0, T, Ts...> {
        using type = T;
    };

    typedef std::shared_ptr<ParsedArguments<VArgs...>> SPtr;

    //Automatic cast the data to the Siem type
    template<int S>
    inline typename N_type_impl<S,VArgs...>::type * get() {
        return (typename N_type_impl<S,VArgs...>::type *) m_arguments[S]->data();
    }

//    template<int S>
//    inline std::tuple_element_t<S, std::tuple<VArgs...>> * get() {
//        return (std::tuple_element_t<S, std::tuple<VArgs...>> *) m_arguments[S]->data();
//    }

    std::string error() {
        if (m_error.size()) return m_error;

        std::ostringstream err;
        err << "Some arguments are invalid :" << std::endl;;
        for (unsigned i=0;i<sizeof...(VArgs);i++) {
            if (m_arguments[i] == NULL)
                err << " - Argument " << i << " is NULL " << std::endl;;

            if (! m_arguments[i]->isValid())
                err << " - " << i << " : " << m_arguments[i]->error() << std::endl;;
        }

        return err.str();
    }

    void setError(const char * err) {
        m_error = std::string(err);
    }

    bool isValid() {
        if (m_error.size()) return false;
        for (unsigned i=0;i<sizeof...(VArgs);i++) {
            if (!m_arguments[i]->isValid()) return false;
        }
        return true;
    }

    template<class T>
    inline void createArgument(unsigned i, PyObject * obj) {
        m_arguments[i] = ArgumentCreator<T>::create(obj);
    }

private:
    PyArgument::UPtr m_arguments[sizeof...(VArgs)];
    std::string m_error;
};








}
