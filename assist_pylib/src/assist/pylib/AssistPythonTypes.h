#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <iostream>
#include <vector>
#include <iostream>
#include <sstream>
#include <memory>

#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>

#include <assist/pylib/module/AssistPythonModule.h>
#include <assist/core/factory/TypeConvFactory.h>

namespace assist::python {

template<class T>
class AssistPythonTypeConversion;

template<>
class AssistPythonTypeConversion<float> {
public:
    static NPY_TYPES getNpyType(){ return NPY_FLOAT; }
    static PyObject * makePy(const float * v) { return Py_BuildValue("f",*v); }
    static char getNpyChar() { return 'f'; }
    static bool getPy(PyObject * args,float * val) { return PyArg_Parse(args, "f", val); }
};

template<>
class AssistPythonTypeConversion<double> {
public:
    static NPY_TYPES getNpyType(){ return NPY_DOUBLE; }
    static PyObject * makePy(const double * v) { return Py_BuildValue("d",*v); }
    static char getNpyChar() { return 'f'; }
    static bool getPy(PyObject * args,double * val) { return PyArg_Parse(args, "d", val); }
};

template<>
class AssistPythonTypeConversion<int> {
public:
    static NPY_TYPES getNpyType(){ return NPY_INT; }
    static PyObject * makePy(const int * v) { return Py_BuildValue("i",*v); }
    static char getNpyChar() { return 'i'; }
    static bool getPy(PyObject * args,int * val) { return PyArg_Parse(args, "i", val); }
};

template<>
class AssistPythonTypeConversion<char> {
public:
    static NPY_TYPES getNpyType(){ return (NPY_TYPES)26; }
    static PyObject * makePy(const char * v) { return Py_BuildValue("c",*v); }
    static char getNpyChar() { return 'c'; }
    static bool getPy(PyObject * args,char * val) { return PyArg_Parse(args, "c", val); }
};

//template<>
//class AssistPythonTypeConversion<unsigned char> {
//public:
//    static NPY_TYPES getNpyType(){ return NPY_UBYTE; }
//    static PyObject * makePy(const unsigned char * v) { return Py_BuildValue("c",*v); }
//    static char getNpyChar() { return 'c'; }
//    static bool getPy(PyObject * args,unsigned char * val) { return PyArg_Parse(args, "c", val); }
//};

template<>
class AssistPythonTypeConversion<unsigned> {
public:
    static NPY_TYPES getNpyType(){ return NPY_UINT; }
    static PyObject * makePy(const unsigned * v) { return Py_BuildValue("I",*v); }
    static char getNpyChar() { return 'I'; }
    static bool getPy(PyObject * args,unsigned * val) { return PyArg_Parse(args, "I", val); }
};

template<>
class AssistPythonTypeConversion<bool> {
public:
    static NPY_TYPES getNpyType(){ return NPY_BOOL; }
    static PyObject * makePy(const bool * v) {
        if (*v) Py_RETURN_TRUE;
        else Py_RETURN_FALSE;
    }
    static char getNpyChar() { return 'p'; }
    static bool getPy(PyObject * args,bool * val) { return PyArg_Parse(args, "p", val); }
};

template<>
class AssistPythonTypeConversion<std::string> {
public:
    static NPY_TYPES getNpyType(){ return NPY_STRING; }
    static PyObject * makePy(const std::string * v) { return Py_BuildValue("s",v->c_str()); }
    static char getNpyChar() { return 's'; }
    static bool getPy(PyObject * args,std::string * val) {
        char * tmp;
        if(!PyArg_Parse(args, "s", &tmp)) return false;
        *val = std::string(tmp);
        return true;
    }
};

template<>
class AssistPythonTypeConversion<unsigned long long> {
public:
    static NPY_TYPES getNpyType(){ return NPY_ULONGLONG; }
    static PyObject * makePy(const unsigned long long * v) { return Py_BuildValue("K",*v); }
    static char getNpyChar() { return 'K'; }
    static bool getPy(PyObject * args,unsigned long long * val) { return PyArg_Parse(args, "K", val); }
};

template<>
class AssistPythonTypeConversion<long int> {
public:
    static NPY_TYPES getNpyType(){ return NPY_LONG; }
    static PyObject * makePy(const long int * v) { return Py_BuildValue("l",*v); }
    static char getNpyChar() { return 'l'; }
    static bool getPy(PyObject * args,long int * val) { return PyArg_Parse(args, "l", val); }
};


template<>
class AssistPythonTypeConversion<PyArrayObject*> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const PyArrayObject** v) { return Py_BuildValue("O!",*v); }
    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args,PyArrayObject** val) { return PyArg_Parse(args, "O!", val); }
};






template<class T>
class AssistPythonTypeConversion< std::vector<T> > {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const std::vector<T> * vec)
    {        
        _import_array();
        const int ND{ 1 };
        npy_intp npysize = vec->size();
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,AssistPythonTypeConversion<T>::getNpyType());
        void * pyData = PyArray_DATA((PyArrayObject*) obj);
        memcpy(pyData,vec->data(),vec->size()*sizeof(T));
        return obj;
    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args,std::vector<T> * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;

        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<T>::getNpyType()) {
            std::stringstream err;
            err << "Type " << type << " is incompatible with std::vector<double>";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        void * data = PyArray_DATA(array);
        vec->resize(totalSize);
        memcpy(vec->data(),data,totalSize*sizeof(T));

        return true;
    }
};



template<>
class AssistPythonTypeConversion<Vec3d> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const Vec3d * vec)
    {
        _import_array();
        const int ND{ 1 };
        npy_intp npysize = vec->size();
        NPY_TYPES type = AssistPythonTypeConversion<double>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData,&vec[0],vec->size()*sizeof(double));
        return obj;

    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args, Vec3d * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;

        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<double>::getNpyType()) {
            std::stringstream err;
            err << "Type " << type << " is incompatible with std::vector<double>";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        void * data = PyArray_DATA(array);

        memcpy(vec->data(),data,totalSize*sizeof(double));

        return true;
    }

};


template<>
class AssistPythonTypeConversion<Rigid3d> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const Rigid3d * vec)
    {
        _import_array();
        const int ND{ 1 };
        npy_intp npysize = vec->size();
        NPY_TYPES type = AssistPythonTypeConversion<double>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData,&vec[0],vec->size()*sizeof(double));
        return obj;

    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args, Rigid3d* vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;

        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<double>::getNpyType()) {
            std::stringstream err;
            err << "Type " << type << " is incompatible with Rigid3d";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        void * data = PyArray_DATA(array);

        memcpy(vec->data(),data,totalSize*sizeof(double));

        return true;
    }



};

template<>
class AssistPythonTypeConversion<std::vector<Rigid3d>> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const std::vector<Rigid3d>* vec)
    {
        _import_array();

        constexpr unsigned rigid_size = sizeof(Rigid3d);

        const int ND{ 2 };
        npy_intp npysize[2] ={(npy_intp) vec->size() , (npy_intp) rigid_size / sizeof(double)};

        NPY_TYPES type = AssistPythonTypeConversion<double>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData, vec->data(), vec->size()*rigid_size);
        return obj;

    }
//PyArrayObject** val) { return PyArg_Parse(args, "O!", val); }
    static char getNpyChar() { return 'O'; }


    static bool getPy(PyObject * args, std::vector<Rigid3d> * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;

        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<double>::getNpyType()) {
            std::stringstream err;
            err << "Type " << type << " is incompatible with std::vector<Rigid3d>";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        vec->resize(totalSize/(sizeof(Rigid3d)/sizeof(double)));
        void * data = PyArray_DATA(array);

        memcpy((char*) vec->data(),data,totalSize*sizeof(double));

        return true;
    }

};


template<>
class AssistPythonTypeConversion<std::vector<Vec3d>> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const std::vector<Vec3d>* vec)
    {
        _import_array();
        constexpr unsigned vec3d_size = sizeof(Vec3d);

        const int ND{ 2 };
        npy_intp npysize[2] ={(npy_intp) vec->size() , (npy_intp) vec3d_size / sizeof(double)};        
        NPY_TYPES type = AssistPythonTypeConversion<double>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData, vec->data(), vec->size()*vec3d_size);
        return obj;

    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args, std::vector<Vec3d> * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<double>::getNpyType()) {
            std::stringstream err;
            std::cout << "Type " << type << " is incompatible with std::vector<Vec3d>";
            err << "Type " << type << " is incompatible with std::vector<Vec3d>";

            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        vec->resize(totalSize/(sizeof(Vec3d)/sizeof(double)));
        void * data = PyArray_DATA(array);
        memcpy(vec->data(),data,totalSize*sizeof(double));
        return true;
    }

};


template<>
class AssistPythonTypeConversion<std::vector<Vec2i>> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const std::vector<Vec2i>* vec)
    {
        _import_array();
        constexpr unsigned vec2i_size = sizeof(Vec2i);

        const int ND{ 2 };
        npy_intp npysize[2] ={(npy_intp) vec->size() , (npy_intp) vec2i_size / sizeof(int)};
        std::cout << "Vector of Vec2i len:" << vec->size() << std::endl;
        NPY_TYPES type = AssistPythonTypeConversion<int>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData, vec->data(), vec->size()*vec2i_size);
        return obj;

    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args, std::vector<Vec2i> * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<int>::getNpyType()) {
            std::cout << "getNpyType:  " << AssistPythonTypeConversion<int>::getNpyType() << std::endl;
            std::cout << "Type " << type << " is incompatible with std::vector<Vec2i>";
            std::stringstream err;
            err << "Type " << type << " is incompatible with std::vector<Vec2i>";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        vec->resize(totalSize/(sizeof(Vec2i)/sizeof(int)));
        void * data = PyArray_DATA(array);
        memcpy(vec->data(),data,totalSize*sizeof(int));
        return true;
    }

};


template<>
class AssistPythonTypeConversion<std::vector<Vec2u>> {
public:
    static NPY_TYPES getNpyType(){ return NPY_OBJECT; }
    static PyObject * makePy(const std::vector<Vec2u>* vec)
    {
        _import_array();
        constexpr unsigned vec2u_size = sizeof(Vec2u);

        const int ND{ 2 };
        npy_intp npysize[2] ={(npy_intp) vec->size() , (npy_intp) vec2u_size / sizeof(unsigned)};
        std::cout << "Vector of Vec2u len:" << vec->size() << std::endl;
        NPY_TYPES type = AssistPythonTypeConversion<unsigned>::getNpyType();
        PyObject * obj = PyArray_SimpleNew(ND,npysize,type);
        void * pyData = PyArray_DATA((PyArrayObject*) obj);

        memcpy(pyData, vec->data(), vec->size()*vec2u_size);
        return obj;

    }

    static char getNpyChar() { return 'O'; }
    static bool getPy(PyObject * args, std::vector<Vec2u> * vec)
    {
        PyArrayObject * array = (PyArrayObject*) args;        
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
        if (type != AssistPythonTypeConversion<unsigned>::getNpyType()) {
            std::cout << "getNpyType:  " << AssistPythonTypeConversion<unsigned>::getNpyType() << std::endl;
            std::cout << "Type " << type << " is incompatible with std::vector<Vec2u>";
            std::stringstream err;
            err << "Type " << type << " is incompatible with std::vector<Vec2u>";
            return false;
        }

        unsigned totalSize = PyArray_SIZE(array);
        vec->resize(totalSize/(sizeof(Vec2u)/sizeof(unsigned)));
        void * data = PyArray_DATA(array);
        memcpy(vec->data(),data,totalSize*sizeof(unsigned));
        return true;
    }

};

//class AssistPythonTypeConv {
//public:
//    typedef std::shared_ptr<AssistPythonTypeConv> SPtr;

//    virtual PyObject * makePy(void * data) const = 0;

//    virtual bool getPy(PyObject *obj,void * data) const = 0;

//    virtual NPY_TYPES getNpyType() const = 0;

//    virtual char getNpyChar() const = 0;
//};

class AssistPythonTypeFactory {
public:
    typedef bool (*GetPyFUNC)(...);
    typedef PyObject* (*MakePyFUNC)(...);
    typedef NPY_TYPES (*GetNpyType)();
    typedef char (*GetNpyChar)();

    template<class T>
    static inline int add() {
        core::TypeConvFactory::RegisterConversion conv("PythonConv");

        conv.add<T,PyObject*>([](const T * in,PyObject* * out) {
            *out = AssistPythonTypeConversion<T>::makePy(in);
        });

        conv.add<PyObject*,T>([](PyObject * const * in,T * out) {
            if(! AssistPythonTypeConversion<T>::getPy(*in,out)) PyErr_Print();
        });

        (*getRegisteredTypes())[typeid(T).hash_code()] = AssistPythonTypeConversion<T>::getNpyType();
        (*getRegisteredChar())[typeid(T).hash_code()] = AssistPythonTypeConversion<T>::getNpyChar();

        return 0;
    }

    static inline NPY_TYPES getNpyType(const std::type_info& info) {
        auto it = getRegisteredTypes()->find(info.hash_code());
        if (it == getRegisteredTypes()->cend()) return NPY_USERDEF;
        return it->second;
    }

    static inline char getNpyChar(const std::type_info& info) {
        auto it = getRegisteredChar()->find(info.hash_code());
        if (it == getRegisteredChar()->cend()) return 0;
        return it->second;
    }

private:

    static inline std::map<std::size_t,NPY_TYPES> * getRegisteredTypes() {
        static std::map<std::size_t,NPY_TYPES> s_npy_type;
        return &s_npy_type;
    }

    static inline std::map<std::size_t,char> * getRegisteredChar() {
        static std::map<std::size_t,char> s_npy_char;
        return &s_npy_char;
    }

};

class RegisterPyTypeConversion {
public:

    RegisterPyTypeConversion(const std::string& /*description*/) {}

    template<class RealObject>
    RegisterPyTypeConversion& add() {
        AssistPythonTypeFactory::add<RealObject>();
        return *this;
    }

    operator int() { return 0; }

};

class AssistPythonType {
public:

    template<class T>
    static inline NPY_TYPES getNpyType() {
        return AssistPythonTypeConversion<T>::getNpyType();
    }

    template<class T>
    static inline char getNpyChar() {
        return AssistPythonTypeConversion<T>::getNpyChar();
    }

    template<class T>
    static inline bool getPy(T & val, PyObject * obj) {
        return AssistPythonTypeConversion<T>::getPy(obj,&val);
    }

    template<class T>
    static inline PyObject * makePy(const T & obj) {
        return AssistPythonTypeConversion<T>::makePy(&obj);
    }

    //ptr type
    template<class T>
    static inline PyObject * makePyPtr(T * obj, const std::type_info & derived = typeid(T)) {
        PyWrapper::SPtr wrapper(new TPyWrapperPtr<T>(obj,derived));
        return AssistPythonModule::createPyObject(wrapper);
    }

    //copy data to python object (delete if python delete the object)
    template<class T>
    static inline PyObject * makePyCpy(const T & obj) {
        PyWrapper::SPtr wrapper(new TPyWrapperCpy<T>(obj));
        return AssistPythonModule::createPyObject(wrapper);
    }

    //copy data to python object (delete if python delete the object)
    template<class T, typename... Args>
    static inline PyObject * makePyNew(Args&&... args) {
        T * obj = new T(args...);
        PyWrapper::SPtr wrapper(new TPyWrapperNew<T>(obj));
        return AssistPythonModule::createPyObject(wrapper);
    }

    //copy data to python object (delete if python delete the object)
    template<class T>
    static inline PyObject * makePyNew(T * obj) {
        PyWrapper::SPtr wrapper(new TPyWrapperNew<T>(obj));
        return AssistPythonModule::createPyObject(wrapper);
    }
};












class PyArgument {
public:
    typedef std::unique_ptr<PyArgument> UPtr;

    PyArgument() : is_valid(true) {}

//    virtual void * data() = 0;

    bool isValid() { return is_valid; }

    std::string & error() { return m_error; }

    virtual void doCast(const std::type_info & info,void ** buffer) = 0;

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

    WrapperArgument(PyObject * obj) {
        m_wrapper = AssistPythonModule::reinterpret_base(obj);
//		std::cout<<"WrapperArgument 1 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;

        if (m_wrapper==NULL) {
            std::stringstream str_err;
            str_err << "Cannot cast to PyWrapper::SPtr ! " << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
            return;
        }
//		std::cout<<"WrapperArgument 2 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;

        if (!m_wrapper->canCast(typeid(T))) {
            std::stringstream str_err;
            str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                       " is required but " << m_wrapper->getTypeName() << " is provided ";
            setError(str_err.str());
        }

//        m_pointer = (TPyWrapper<T> *) m_wrapper.get();
    }

    void doCast(const std::type_info & info,void ** buffer) override {
        m_wrapper->doCast(info,buffer);
    }

private:
    PyWrapper::SPtr m_wrapper;
//    TPyWrapper<T> * m_pointer;
};

template<class T>
class SimpleArgument : public PyArgument {
public:

    SimpleArgument(PyObject * obj) {
        if (! AssistPythonType::getPy<T>(m_data,obj)) {
            std::stringstream str_err;
            str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) << " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
        }
    }

    virtual void doCast(const std::type_info & /*info*/,void ** buffer) {
        *buffer = &m_data;
    }

private:
    T m_data;
};


class ArrayArgument : public PyArgument {
public:

    ArrayArgument(PyObject * obj) {
        if (! AssistPythonType::getPy<PyArrayObject*>(m_data,obj)) {
            std::stringstream str_err;
            str_err << " PyArrayObject is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
            setError(str_err.str());
        }
    }

    void doCast(const std::type_info & /*info*/,void ** buffer) override {
        *buffer = *buffer;
    }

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

template<>
inline PyArgument::UPtr ArgumentCreator<std::vector<double>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<Vec3d>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<Rigid3d>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<std::vector<Rigid3d>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<std::vector<Vec3d>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}


template<>
inline PyArgument::UPtr ArgumentCreator<std::vector<Vec2i>>::create(PyObject * obj) {
    return PyArgument::UPtr(new ArrayArgument(obj));
}

template<>
inline PyArgument::UPtr ArgumentCreator<std::vector<Vec2u>>::create(PyObject * obj) {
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
        typename N_type_impl<S,VArgs...>::type * ptr = NULL;
        m_arguments[S]->doCast(typeid(typename N_type_impl<S,VArgs...>::type),(void**) &ptr);
        return ptr;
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
            if (m_arguments[i] == NULL) return false;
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
