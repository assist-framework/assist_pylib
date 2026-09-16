#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <iostream>
#include <vector>
#include <iostream>
#include <sstream>

#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/vector.h>
#include <assist/core/factory/TypeConvFactory.h>
#include <assist/pylib/module/PyWrapper.h>

namespace assist::pylib {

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
    static NPY_TYPES getNpyType() { return NPY_BOOL; }

    static PyObject * makePy(const bool * v) {
        if (*v) Py_RETURN_TRUE;
        else    Py_RETURN_FALSE;
    }

    static char getNpyChar() { return 'p'; }

    static bool getPy(PyObject * args, bool * val) {
        int tmp;
        if (!PyArg_Parse(args, "p", &tmp))
            return false;

        *val = (tmp != 0);
        return true;
    }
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

}
