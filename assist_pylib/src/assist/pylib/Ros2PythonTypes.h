#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <iostream>
#include <vector>
#include <assist/pylib/module/Ros2PythonModule.h>

namespace assist::python {


class Ros2PythonType {
public:

    template<class T>
    static inline NPY_TYPES getNpyType() { return NPY_VOID; }

    template<class T>
    static inline char getNpyChar() { return 0; }

    template<class T>
    static inline bool getPy(T & val, PyObject * obj) { return false; }

    //simple type
    template<class T>
    static inline PyObject * makePy(const T & obj);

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

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<float>() { return NPY_FLOAT; }

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<double>() { return NPY_DOUBLE; }

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<int>() { return NPY_INT; }

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<char>() { return (NPY_TYPES)26; /*NPY_CHAR;*/ }

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<unsigned char>() { return NPY_UBYTE; }

template<>
inline NPY_TYPES Ros2PythonType::getNpyType<unsigned int>() { return NPY_UINT; }

template<>
inline char Ros2PythonType::getNpyChar<float>() { return 'f'; }

template<>
inline char Ros2PythonType::getNpyChar<double>() { return 'd'; }

template<>
inline char Ros2PythonType::getNpyChar<char>() { return 'c'; }

template<>
inline char Ros2PythonType::getNpyChar<int>() { return 'i'; }

template<>
inline char Ros2PythonType::getNpyChar<bool>() { return 'p'; }

template<>
inline char Ros2PythonType::getNpyChar<unsigned>() { return 'I'; }

template<>
inline char Ros2PythonType::getNpyChar<unsigned long long>() { return 'K'; }

template<>
inline char Ros2PythonType::getNpyChar<std::string>() { return 's'; }

template<>
inline PyObject * Ros2PythonType::makePy<int>(const int & v) {
    return Py_BuildValue("i",v);
}

template<>
inline PyObject * Ros2PythonType::makePy<bool>(const bool & v) {
    if (v) Py_RETURN_TRUE;
    else Py_RETURN_FALSE;
}



template<>
inline PyObject * Ros2PythonType::makePy<unsigned>(const unsigned & v) {
    return Py_BuildValue("I",v);
}

template<>
inline PyObject * Ros2PythonType::makePy<double>(const double & v) {
    return Py_BuildValue("d",v);
}

template<>
inline PyObject * Ros2PythonType::makePy<unsigned long long>(const unsigned long long & v) {
    return Py_BuildValue("K",v);
}

template<>
inline PyObject * Ros2PythonType::makePy<float>(const float & v) {
    return Py_BuildValue("f",v);
}

template<>
inline PyObject * Ros2PythonType::makePy<std::string>(const std::string & v) {
    return Py_BuildValue("s",v.c_str());
}


template<>
inline bool Ros2PythonType::getPy<unsigned>(unsigned & val, PyObject * args) {
    return PyArg_Parse(args, "I", &val);
}


template<>
inline bool Ros2PythonType::getPy<int>(int & val, PyObject * args) {
    return PyArg_Parse(args, "i", &val);
}

template<>
inline bool Ros2PythonType::getPy<bool>(bool & val, PyObject * args) {
    return PyArg_Parse(args, "p", &val);
}

template<>
inline bool Ros2PythonType::getPy<double>(double & val, PyObject * args) {
    return PyArg_Parse(args, "d", &val);
}

template<>
inline bool Ros2PythonType::getPy<float>(float & val, PyObject * args) {
    return PyArg_Parse(args, "f", &val);
}

template<>
inline bool Ros2PythonType::getPy<std::string>(std::string & val, PyObject * args) {
    char * tmp;
    if(!PyArg_Parse(args, "s", &tmp)) return false;
    val = std::string(tmp);
    return true;
}

template<>
inline bool Ros2PythonType::getPy<PyArrayObject*>(PyArrayObject* & val, PyObject * args) {
    return PyArg_Parse(args, "O!", &PyArray_Type, &val);
}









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
