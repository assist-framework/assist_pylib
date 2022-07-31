#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <iostream>
#include <vector>
#include <ros2/python/module/Ros2PythonModule.h>

namespace ros2::python {


template<class TYPE>
static inline NPY_TYPES getNpyType() { return NPY_VOID; }

template<>
inline NPY_TYPES getNpyType<float>() { return NPY_FLOAT; }

template<>
inline NPY_TYPES getNpyType<double>() { return NPY_DOUBLE; }

template<>
inline NPY_TYPES getNpyType<int>() { return NPY_INT; }

template<>
inline NPY_TYPES getNpyType<char>() { return (NPY_TYPES)26; /*NPY_CHAR;*/ }

template<>
inline NPY_TYPES getNpyType<unsigned char>() { return NPY_UBYTE; }

template<>
inline NPY_TYPES getNpyType<unsigned int>() { return NPY_UINT; }



template<class TYPE>
static inline char getNpyChar() { return 0; }

template<>
inline char getNpyChar<int>() { return 'i'; }

template<>
inline char getNpyChar<bool>() { return 'p'; }

template<>
inline char getNpyChar<unsigned>() { return 'U'; }

template<>
inline char getNpyChar<double>() { return 'd'; }

template<>
inline char getNpyChar<unsigned long long>() { return 'K'; }

template<>
inline char getNpyChar<float>() { return 'f'; }

template<>
inline char getNpyChar<std::string>() { return 's'; }

class PyArgument {
public:
    typedef std::unique_ptr<PyArgument> UPtr;

    PyArgument() {}

    virtual void * data() = 0;

    bool isValid() { return m_error.str().empty(); }

    std::stringstream & error() { return m_error; }

    template<class T>
    static PyArgument::UPtr create(PyObject * obj);

protected:
    std::stringstream m_error;
};

inline std::ostream& operator << ( std::ostream& out, const PyArgument::UPtr & d) {
    out << d->error().str();
    return out;
}

template <std::size_t I, typename T, typename ...Ts>
struct N_type_impl {
    using type = typename N_type_impl<I-1, Ts...>::type;
};

template <typename T, typename ...Ts>
struct N_type_impl<0, T, Ts...> {
    using type = T;
};



template<class... VArgs>
class ParsedArguments {
public:

    typedef std::shared_ptr<ParsedArguments<VArgs...>> SPtr;

    //Automatic cast the data to the Siem type
    template<int S = 0>
    inline typename N_type_impl<S,VArgs...>::type * get() {
        return (typename N_type_impl<S,VArgs...>::type *) m_arguments[S]->data();
    }

//    template<int S>
//    inline std::tuple_element_t<S, std::tuple<VArgs...>> * get() {
//        return (std::tuple_element_t<S, std::tuple<VArgs...>> *) m_arguments[S]->data();
//    }

    PyArgument::UPtr * getArguments() { return m_arguments; }

    PyObject * error() {
        if (m_error.size()) {
            PyErr_SetString(PyExc_RuntimeError,m_error.c_str());
            return NULL;
        }

        std::ostringstream err;
        err << "Some arguments are invalid :" << std::endl;;
        for (unsigned i=0;i<sizeof...(VArgs);i++) {
            err << " - " << i << " : " << m_arguments[i] << std::endl;;
        }

        PyErr_SetString(PyExc_RuntimeError,err.str().c_str());
        return NULL;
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

private:
    PyArgument::UPtr m_arguments[sizeof...(VArgs)];
    std::string m_error;
};

template<class T>
class WrapperArgument : public PyArgument {
public:

    WrapperArgument(PyObject * obj)
    : m_pointer(NULL) {
        PyWrapper::SPtr wrapper = Ros2PythonModule::reinterpret_base(obj);
        if (wrapper==NULL) {
            error() << flow::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            return;
        }

        m_pointer = std::dynamic_pointer_cast<TPyWrapper<T>>(wrapper);

        if (m_pointer==NULL)
            error() << flow::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << wrapper->getTypeName() << " is provided ";
    }

    void * data() override { return m_pointer->getData(); }

private:
    typename TPyWrapper<T>::SPtr m_pointer;
};

template<>
class WrapperArgument<double> : public PyArgument {
public:

    WrapperArgument(PyObject * obj)
    : m_data(0.0) {
        if (! PyArg_Parse(obj, "d", &m_data))
            error() << " double is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
    }

    void * data() override { return &m_data; }

private:
    double m_data;
};

template<>
class WrapperArgument<std::string> : public PyArgument {
public:

    WrapperArgument(PyObject * obj) {
        char * tmp;

        if(!PyArg_Parse(obj, "s", &tmp))
            error() << " string is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
        else
            m_data = std::string(tmp);
    }

    void * data() override { return &m_data; }

private:
    std::string m_data;
};

template<class T>
PyArgument::UPtr PyArgument::create(PyObject * obj) {
    return PyArgument::UPtr(new WrapperArgument<T>(obj));
}


//class SofaPythonTypes {
//public:
//    friend class Ros2Python;

//    SofaPythonTypes() : m_argument(NULL) {}

//    SofaPythonTypes(PyObject * o) : m_argument(o) {}

//    std::string getType() {
//        return std::string(Py_TYPE(m_argument)->tp_name);
//    }

//    template<class T>
//    T * getPyObject() {
//        PyWrapper::SPtr wrapper = Ros2PythonModule::reinterpret_base(m_argument);
//        if (wrapper == NULL) return NULL;

//        typename TPyWrapper<T>::SPtr twrapper = std::dynamic_pointer_cast<TPyWrapper<T>>(wrapper);
//        if (!twrapper) return NULL;

//        return (T*) twrapper->getData();
//    }

//    template<class T,int SIZE = 1>
//    inline bool makeNumPyVec_cpy(unsigned size, const void * val) {
//        _import_array();

//        if (SIZE == 1) {
//            const int ND{ 1 };
//            npy_intp npysize = size;
//            m_argument = PyArray_SimpleNew(ND,&npysize,getNpyType<T>());
//            void * data = PyArray_DATA((PyArrayObject*) m_argument);
//            memcpy(data,val,size*sizeof(T));
//        } else {
//            const int ND{ 2 };
//            npy_intp npysize[2] = {(npy_intp) size, (npy_intp) SIZE};
//            m_argument = PyArray_SimpleNew(ND,npysize,getNpyType<T>());
//            void * data = PyArray_DATA((PyArrayObject*) m_argument);
//            memcpy(data,val,size*SIZE*sizeof(T));
//        }

//        return m_argument!=NULL;
//    }

//    static PyObject * vecToNumPy_Raw(int size, void * data_ptr) {
//        const int ND{ 2 };
//        npy_intp npysize[2] = {size,SIZE};
//        return PyArray_SimpleNewFromData(ND,npysize,getNpyType(),data_ptr);
//    }

//private:
//    PyObject * m_argument;

//    template<std::size_t...  Idx>
//    inline bool get_py_expand_pack(const char * str,
//                                   std::index_sequence<Idx...>,
//                                   void ** addr) {

//        return PyArg_ParseTuple(m_argument, str, addr[Idx]...);
//    }

//    template<typename ... Tn, std::size_t...  Idx>
//    inline PyObject* make_py_expand_pack(const char * str,
//                                         std::index_sequence<Idx...>,
//                                         const void ** addr) {
//        return Py_BuildValue(str, *((Tn*) addr[Idx])...);
//    }
//};

template<class T>
static PyObject * _makePy(T * obj) {
    PyWrapper::SPtr wrapper(new TPyWrapper<T>(obj));
    return Ros2PythonModule::createPyObject(wrapper);
}

template<>
inline PyObject * _makePy<int>(int * v) {
    return Py_BuildValue("i",*v);
}

template<>
inline PyObject * _makePy<bool>(bool * v) {
    if (*v) return Py_True;
    else return Py_False;
}

template<>
inline PyObject * _makePy<unsigned>(unsigned * v) {
    return Py_BuildValue("I",*v);
}

template<>
inline PyObject * _makePy<double>(double * v) {
    return Py_BuildValue("d",*v);
}

template<>
inline PyObject * _makePy<unsigned long long>(unsigned long long * v) {
    return Py_BuildValue("K",*v);
}

template<>
inline PyObject * _makePy<float>(float * v) {
    return Py_BuildValue("f",*v);
}

template<>
inline PyObject * _makePy<std::string>(std::string * v) {
    return Py_BuildValue("s",v->c_str());
}


}
