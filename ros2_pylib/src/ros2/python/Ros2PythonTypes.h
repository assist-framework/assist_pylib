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

//template<typename ... T>
//inline bool parseTuple(PyObject* arg, const char * str, T * ... addr) {
//    return PyArg_ParseTuple(arg, str, addr...);
//}

//template<class T>
//inline bool parseTuple(PyObject* arg, const char * str,T * addr) {
//    return PyArg_Parse(arg, str, addr);
//}

////Default type handler for 1D ements
//template<class TYPE>
//class DefaultNumPyTypes {
//public:



//    static inline unsigned getNpySize() { return 1; }

//    template<class VecType>
//    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
//        void * data = PyArray_DATA(array);
//        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

////        int size = 1;
////        npy_intp dim = PyArray_NDIM(array);
////        for (unsigned i=0;i<dim;i++) size*=PyArray_DIM(array, i);

//        unsigned totalSize = PyArray_SIZE(array);
//        res.resize(totalSize);

//        if (type == NPY_BOOL) fromNumPy_vec(res,(bool *) data);
//        else if (type == NPY_INT) fromNumPy_vec(res,(int *) data);
//        else if (type == NPY_UINT) fromNumPy_vec(res,(unsigned int *) data);
//        else if (type == NPY_FLOAT) fromNumPy_vec(res,(float *) data);
//        else if (type == NPY_DOUBLE) fromNumPy_vec(res,(double *) data);
//        else {
//            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
//            return false;
//        }

//        return true;
//    }

//    template<class MatType>
//    static inline bool matFromNumPy(MatType & res,PyArrayObject * array) {
//        void * data = PyArray_DATA(array);
//        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

//        npy_intp dim = PyArray_NDIM(array);
//        if (dim != 2) {
//            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
//            return false;
//        }

//        unsigned sizeY = PyArray_DIM(array, 0);
//        unsigned sizeX = PyArray_DIM(array, 1);

//        res.resize(sizeY,sizeX);

//        if (type == NPY_BOOL) fromNumPy_mat(res,(bool *) data);
//        else if (type == NPY_INT) fromNumPy_mat(res,(int *) data);
//        else if (type == NPY_UINT) fromNumPy_mat(res,(unsigned int *) data);
//        else if (type == NPY_FLOAT) fromNumPy_mat(res,(float *) data);
//        else if (type == NPY_DOUBLE) fromNumPy_mat(res,(double *) data);
//        else {
//            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
//            return false;
//        }

//        return true;
//    }

//    template<class VecType>
//    static PyObject * vecToNumPy_Cpy(VecType & res) {
//        const int ND{ 1 };
//        npy_intp npysize = res.size();
//        PyObject * obj = PyArray_SimpleNew(ND,&npysize,getNpyType());
//        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

//        unsigned i=0;
//        for (unsigned r=0;r<res.size();r++) {
//            data[i++] = res[r];
//        }

//        return obj;
//    }

//    static PyObject * vecToNumPy_Cpy(int size, void * data_ptr) {
//        const int ND{ 1 };
//        npy_intp npysize = size;
//        PyObject * obj = PyArray_SimpleNew(ND,&npysize,getNpyType());
//        void * data = PyArray_DATA((PyArrayObject*) obj);
//        memcpy(data,data_ptr,size*sizeof(TYPE));
//        return obj;
//    }

//    static PyObject * vecToNumPy_Raw(int size, void * data_ptr) {
//        const int ND{ 1 };
//        npy_intp npysize = size;
//        PyObject * res = PyArray_SimpleNewFromData(ND,&npysize,getNpyType(),data_ptr);
//        return res;
//    }

//    template<class MatType>
//    static PyObject * matToNumPy_Cpy(MatType & res) {
//        const int ND{ 2 };
//        npy_intp npysize[2] = { (npy_intp) res.rowSize(), (npy_intp) res.colSize()};
//        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
//        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

//        for (unsigned j=0;j<res.colSize();j++) {
//            for (unsigned i=0;i<res.rowSize();i++) {
//                data[i*res.colSize() + j] = res[i][j];
//            }
//        }

//        return obj;
//    }

//private:
//    template<class VecType, class T>
//    static inline void fromNumPy_vec(VecType & res,T * data) {
//        for (unsigned i=0;i<res.size();i++) res[i] = data[i];
//    }

//    template<class MatType, class T>
//    static inline void fromNumPy_mat(MatType & res,T * data) {
//        for (unsigned j=0;j<res.rowSize();j++) {
//            for (unsigned i=0;i<res.colSize();i++) {
//                res[j][i] = data[i*res.rowSize()+j];
//            }
//        }
//    }
//};

//template<>
//inline NPY_TYPES DefaultNumPyTypes<float>::getNpyType() { return NPY_FLOAT; }

//template<>
//inline NPY_TYPES DefaultNumPyTypes<double>::getNpyType() { return NPY_DOUBLE; }

//template<>
//inline NPY_TYPES DefaultNumPyTypes<int>::getNpyType() { return NPY_INT; }

//template<>
//inline NPY_TYPES DefaultNumPyTypes<char>::getNpyType() { return (NPY_TYPES)26; /*NPY_CHAR;*/ }

//template<>
//inline NPY_TYPES DefaultNumPyTypes<unsigned char>::getNpyType() { return NPY_UBYTE; }

//template<>
//inline NPY_TYPES DefaultNumPyTypes<unsigned int>::getNpyType() { return NPY_UINT; }


////Specific type handler for Vec3 elements
//template<NPY_TYPES NTYPE, typename TYPE, unsigned SIZE>
//class NumPyTypesVec {
//public:

//    static inline NPY_TYPES getNpyType() { return NTYPE; }

//    static inline unsigned getNpySize() { return SIZE; }

//    template<class VecType>
//    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
////        res.resize(PyArray_DIM(array, 0));

////        npy_intp dim = PyArray_NDIM(array);
//        unsigned totalSize = PyArray_SIZE(array);
//        res.resize((totalSize + SIZE - 1) / SIZE);

//        void * data = PyArray_DATA(array);
//        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

//        if (type == NPY_BOOL) fromNumPy_vec(res,(bool *) data);
//        else if (type == NPY_INT) fromNumPy_vec(res,(int *) data);
//        else if (type == NPY_UINT) fromNumPy_vec(res,(unsigned int *) data);
//        else if (type == NPY_FLOAT) fromNumPy_vec(res,(float *) data);
//        else if (type == NPY_DOUBLE) fromNumPy_vec(res,(double *) data);
//        else {
//            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
//            return false;
//        }

//        return true;
//    }

//    template<class VecType>
//    static PyObject * vecToNumPy_Cpy(VecType & res) {
//        const int ND{ 2 };
//        npy_intp npysize[2] = {res.size(),SIZE};
//        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
//        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

//        unsigned i=0;
//        for (unsigned r=0;r<res.size();r++) {
//            for (unsigned c=0;c<SIZE;c++) {
//                data[i++] = res[r][c];
//            }
//        }

//        return obj;
//    }

//    static PyObject * vecToNumPy_Cpy(int size, void * data_ptr) {
//        const int ND{ 2 };
//        npy_intp npysize[2] = {size,SIZE};
//        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
//        void * data = PyArray_DATA((PyArrayObject*) obj);
//        memcpy(data,data_ptr,size*SIZE*sizeof(TYPE));
//        return obj;
//    }

//    static PyObject * vecToNumPy_Raw(int size, void * data_ptr) {
//        const int ND{ 2 };
//        npy_intp npysize[2] = {size,SIZE};
//        return PyArray_SimpleNewFromData(ND,npysize,getNpyType(),data_ptr);
//    }

//private:
//    template<class VecType, class T>
//    static inline void fromNumPy_vec(VecType & res, T * data) {
//        unsigned i=0;
//        for (unsigned r=0;r<res.size();r++) {
//            for (unsigned c=0;c<SIZE;c++) {
//                res[r][c] = data[i++];
//            }
//        }
//    }
//};


////Vector specialization
//template<class T>
//class NumpyVecHandler : public DefaultNumPyTypes<T> {};

//template<> class NumpyVecHandler<Vector3> : public NumPyTypesVec<NPY_DOUBLE,double,3> {};

//template<> class NumpyVecHandler<Vec3f> : public NumPyTypesVec<NPY_FLOAT,float,3> {};

//template<> class NumpyVecHandler<Vec3i> : public NumPyTypesVec<NPY_INT,int,3> {};

//template<> class NumpyVecHandler<Vec3u> : public NumPyTypesVec<NPY_UINT,unsigned,3> {};

//template<> class NumpyVecHandler<Vec6d> : public NumPyTypesVec<NPY_DOUBLE,double,6> {};

//template<> class NumpyVecHandler<Vec6f> : public NumPyTypesVec<NPY_FLOAT,float,6> {};

//template<> class NumpyVecHandler<Rigid3dTypes> : public NumPyTypesVec<NPY_DOUBLE,double,7> {};

//template<> class NumpyVecHandler<Rigid3fTypes> : public NumPyTypesVec<NPY_DOUBLE,float,7> {};

////template<> class NumpyVecHandler<core::topology::BaseMeshTopology::Edge> : public NumPyTypesVec<NPY_UINT,core::topology::BaseMeshTopology::Index,2> {};

////template<> class NumpyVecHandler<core::topology::BaseMeshTopology::Triangle> : public NumPyTypesVec<NPY_UINT,core::topology::BaseMeshTopology::Index,3> {};


class SofaPythonTypes {
public:

//    template<class T, class VecType>
//    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
//        return NumpyVecHandler<T>::vecFromNumPy(res,array);
//    }

//    template<class T, class MatType>
//    static inline bool matFromNumPy(MatType & res,PyArrayObject * array) {
//        return NumpyVecHandler<T>::matFromNumPy(res,array);
//    }

    template<class T,class DATA_TYPE>
    static PyObject * vecToNumPyVec_Cpy(int size,const T * data_ptr) {
//        std::cout << "GO HERE = " << SIZE << " " << getNpyType<DATA_TYPE>() << " " << size << std::endl;
        const int ND{ 1 };
        npy_intp npysize = size;
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,getNpyType<DATA_TYPE>());
        void * data = PyArray_DATA((PyArrayObject*) obj);
//        memcpy(data,data_ptr,size*sizeof(TYPE));
        return obj;
    }

    template<class T,class DATA_TYPE, int SIZE>
    static PyObject * vecToNumPyMat_Cpy(int size,const T * data_ptr) {
        std::cout << "GO HERE = " << SIZE << " " << getNpyType<DATA_TYPE>() << " " << size << std::endl;
        const int ND{ 2 };
        npy_intp npysize[2] = { (npy_intp) size, (npy_intp) SIZE};
        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType<DATA_TYPE>());
        DATA_TYPE * data = (DATA_TYPE*) PyArray_DATA((PyArrayObject*) obj);
//        void * data = PyArray_SimpleNew((PyArrayObject*) obj);
//        memcpy(data,data_ptr,size*sizeof(TYPE));
        return obj;
    }


//    template<class T>
//    static PyObject * vecToNumPy_Raw(int size,const T * data_ptr) {
//        return NumpyVecHandler<T>::vecToNumPy_Raw(size,(void*) data_ptr);
//    }

//    template<class T, class MatType>
//    static PyObject * matToNumPy_Cpy(MatType & res) {
//        return NumpyVecHandler<T>::matToNumPy_Cpy(res);
//    }


    template<class T>
    static PyObject * makePy(T /*v*/) {
        std::cerr << "Error type " << ros2::flow::helper::NameDecoder::decodeClassName(typeid(T)) << " cannot be created in python" << std::endl;
        Py_RETURN_NONE;
    }

    template<class T>
    static bool getPy(T & /*val*/, PyObject * /*args*/) {
        std::cerr << "Error type " << ros2::flow::helper::NameDecoder::decodeClassName(typeid(T)) << " cannot be read in python" << std::endl;
        return false;
    }

};

template<>
inline PyObject * SofaPythonTypes::makePy<int>(int v) {
    return Py_BuildValue("i",v);
}

template<>
inline PyObject * SofaPythonTypes::makePy<bool>(bool v) {
    if (v) return Py_True;
    else return Py_False;
}

template<>
inline PyObject * SofaPythonTypes::makePy<unsigned>(unsigned v) {
    return Py_BuildValue("I",v);
}

template<>
inline PyObject * SofaPythonTypes::makePy<double>(double v) {
    return Py_BuildValue("d",v);
}

template<>
inline PyObject * SofaPythonTypes::makePy<unsigned long long>(unsigned long long v) {
    return Py_BuildValue("K",v);
}

template<>
inline PyObject * SofaPythonTypes::makePy<float>(float v) {
    return Py_BuildValue("f",v);
}

template<>
inline PyObject * SofaPythonTypes::makePy<std::string>(std::string v) {
    return Py_BuildValue("s",v.c_str());
}



class PyArgument {
public:
    friend class Ros2Python;

    PyArgument() : m_argument(NULL) {}

    template<typename ... Tn, std::size_t...  Idx>
    inline bool get_py_expand_pack(const char * str,
                                   std::index_sequence<Idx...>,
                                   void ** addr) {

        return PyArg_ParseTuple(m_argument, str, addr[Idx]...);
    }

    template<typename ... Tn, std::size_t...  Idx>
    inline PyObject* make_py_expand_pack(const char * str,
                                         std::index_sequence<Idx...>,
                                         const void ** addr) {
        return Py_BuildValue(str, *((Tn*) addr[Idx])...);
    }

    template<class ... T>
    inline bool getPy(void * val) {
        std::string parse;

        constexpr unsigned SIZE = sizeof...(T);

        ([&] {// Lambda loop over arguments
            char code = getNpyChar<T>();
            parse.push_back(code);
        } (), ...);


        if (SIZE == 1) {
            return PyArg_Parse(m_argument, parse.c_str(), val);
        } else {
            void * addr[SIZE];
            unsigned i=0;

            ([&] {// Lambda loop over arguments
                addr[i]=val;
                val=((char*) val) + sizeof(T);
                i++;
            } (), ...);

            return get_py_expand_pack<T...>(parse.c_str(), std::index_sequence_for<T...>{}, addr);
        }
    }




    template<class ... T>
    inline bool makePy(const void * val) {
        std::string parse;
        constexpr unsigned SIZE = sizeof...(T);

        ([&] {// Lambda loop over arguments
            char code = getNpyChar<T>();
            parse.push_back(code);
        } (), ...);


        if (SIZE == 1) {
            ([&] {// Lambda loop over arguments
                m_argument = Py_BuildValue(parse.c_str(),*((T*)val));
            } (), ...);
        } else {
            const void * addr[SIZE];
            unsigned i=0;

            ([&] {// Lambda loop over arguments
                addr[i]=val;
                val=((char*) val) + sizeof(T);
                i++;
            } (), ...);

            m_argument = make_py_expand_pack<T...>(parse.c_str(), std::index_sequence_for<T...>{}, addr);
        }

        return m_argument!=NULL;
    }

    std::string getType() {
        return std::string(Py_TYPE(m_argument)->tp_name);
    }



    template<class T>
    T * getPyObject() {
//        PyObject * args1;
//        if (! PyArg_ParseTuple(args, "O", &args1)) return NULL;

        PyWrapper::SPtr wrapper = Ros2PythonModule::reinterpret_base(m_argument);
        if (wrapper == NULL) return NULL;

        typename TPyWrapper<T>::SPtr twrapper = std::dynamic_pointer_cast<TPyWrapper<T>>(wrapper);
        if (!twrapper) return NULL;

        return (T*) twrapper->getData();
    }

private:
    PyObject * m_argument;
};


}
