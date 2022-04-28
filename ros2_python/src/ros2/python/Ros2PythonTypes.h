#pragma once

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <sofa/core/objectmodel/Base.h>
#include <sofa/core/topology/BaseMeshTopology.h>
#include <sofa/defaulttype/RigidTypes.h>
#include <sofa/defaulttype/SolidTypes.h>

namespace sofa {

namespace sofaterminal {

//Default type handler for 1D ements
template<class TYPE>
class DefaultNumPyTypes {
public:

    static inline NPY_TYPES getNpyType() { return NPY_VOID; }

    static inline unsigned getNpySize() { return 1; }

    template<class VecType>
    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
        void * data = PyArray_DATA(array);
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

//        int size = 1;
//        npy_intp dim = PyArray_NDIM(array);
//        for (unsigned i=0;i<dim;i++) size*=PyArray_DIM(array, i);

        unsigned totalSize = PyArray_SIZE(array);
        res.resize(totalSize);

        if (type == NPY_BOOL) fromNumPy_vec(res,(bool *) data);
        else if (type == NPY_INT) fromNumPy_vec(res,(int *) data);
        else if (type == NPY_UINT) fromNumPy_vec(res,(unsigned int *) data);
        else if (type == NPY_FLOAT) fromNumPy_vec(res,(float *) data);
        else if (type == NPY_DOUBLE) fromNumPy_vec(res,(double *) data);
        else {
            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
            return false;
        }

        return true;
    }

    template<class MatType>
    static inline bool matFromNumPy(MatType & res,PyArrayObject * array) {
        void * data = PyArray_DATA(array);
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

        npy_intp dim = PyArray_NDIM(array);
        if (dim != 2) {
            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
            return false;
        }

        unsigned sizeY = PyArray_DIM(array, 0);
        unsigned sizeX = PyArray_DIM(array, 1);

        res.resize(sizeY,sizeX);

        if (type == NPY_BOOL) fromNumPy_mat(res,(bool *) data);
        else if (type == NPY_INT) fromNumPy_mat(res,(int *) data);
        else if (type == NPY_UINT) fromNumPy_mat(res,(unsigned int *) data);
        else if (type == NPY_FLOAT) fromNumPy_mat(res,(float *) data);
        else if (type == NPY_DOUBLE) fromNumPy_mat(res,(double *) data);
        else {
            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
            return false;
        }

        return true;
    }

    template<class VecType>
    static PyObject * vecToNumPy_Cpy(VecType & res) {
        const int ND{ 1 };
        npy_intp npysize = res.size();
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,getNpyType());
        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

        unsigned i=0;
        for (unsigned r=0;r<res.size();r++) {
            data[i++] = res[r];
        }

        return obj;
    }

    static PyObject * vecToNumPy_Cpy(int size, void * data_ptr) {
        const int ND{ 1 };
        npy_intp npysize = size;
        PyObject * obj = PyArray_SimpleNew(ND,&npysize,getNpyType());
        void * data = PyArray_DATA((PyArrayObject*) obj);
        memcpy(data,data_ptr,size*sizeof(TYPE));
        return obj;
    }

    static PyObject * vecToNumPy_Raw(int size, void * data_ptr) {
        const int ND{ 1 };
        npy_intp npysize = size;
        PyObject * res = PyArray_SimpleNewFromData(ND,&npysize,getNpyType(),data_ptr);
        return res;
    }

    template<class MatType>
    static PyObject * matToNumPy_Cpy(MatType & res) {
        const int ND{ 2 };
        npy_intp npysize[2] = { (npy_intp) res.rowSize(), (npy_intp) res.colSize()};
        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

        for (unsigned j=0;j<res.colSize();j++) {
            for (unsigned i=0;i<res.rowSize();i++) {
                data[i*res.colSize() + j] = res[i][j];
            }
        }

        return obj;
    }

private:
    template<class VecType, class T>
    static inline void fromNumPy_vec(VecType & res,T * data) {
        for (unsigned i=0;i<res.size();i++) res[i] = data[i];
    }

    template<class MatType, class T>
    static inline void fromNumPy_mat(MatType & res,T * data) {
        for (unsigned j=0;j<res.rowSize();j++) {
            for (unsigned i=0;i<res.colSize();i++) {
                res[j][i] = data[i*res.rowSize()+j];
            }
        }
    }
};

template<>
inline NPY_TYPES DefaultNumPyTypes<float>::getNpyType() { return NPY_FLOAT; }

template<>
inline NPY_TYPES DefaultNumPyTypes<double>::getNpyType() { return NPY_DOUBLE; }

template<>
inline NPY_TYPES DefaultNumPyTypes<int>::getNpyType() { return NPY_INT; }

template<>
inline NPY_TYPES DefaultNumPyTypes<char>::getNpyType() { return (NPY_TYPES)26; /*NPY_CHAR;*/ }

template<>
inline NPY_TYPES DefaultNumPyTypes<unsigned char>::getNpyType() { return NPY_UBYTE; }

template<>
inline NPY_TYPES DefaultNumPyTypes<unsigned int>::getNpyType() { return NPY_UINT; }


//Specific type handler for Vec3 elements
template<NPY_TYPES NTYPE, typename TYPE, unsigned SIZE>
class NumPyTypesVec {
public:

    static inline NPY_TYPES getNpyType() { return NTYPE; }

    static inline unsigned getNpySize() { return SIZE; }

    template<class VecType>
    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
//        res.resize(PyArray_DIM(array, 0));

//        npy_intp dim = PyArray_NDIM(array);
        unsigned totalSize = PyArray_SIZE(array);
        res.resize((totalSize + SIZE - 1) / SIZE);

        void * data = PyArray_DATA(array);
        NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);

        if (type == NPY_BOOL) fromNumPy_vec(res,(bool *) data);
        else if (type == NPY_INT) fromNumPy_vec(res,(int *) data);
        else if (type == NPY_UINT) fromNumPy_vec(res,(unsigned int *) data);
        else if (type == NPY_FLOAT) fromNumPy_vec(res,(float *) data);
        else if (type == NPY_DOUBLE) fromNumPy_vec(res,(double *) data);
        else {
            std::cerr << "Type " << type << " not handeled in fromNumPy function" << std::endl;
            return false;
        }

        return true;
    }

    template<class VecType>
    static PyObject * vecToNumPy_Cpy(VecType & res) {
        const int ND{ 2 };
        npy_intp npysize[2] = {res.size(),SIZE};
        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
        TYPE * data = (TYPE*) PyArray_DATA((PyArrayObject*) obj);

        unsigned i=0;
        for (unsigned r=0;r<res.size();r++) {
            for (unsigned c=0;c<SIZE;c++) {
                data[i++] = res[r][c];
            }
        }

        return obj;
    }

    static PyObject * vecToNumPy_Cpy(int size, void * data_ptr) {
        const int ND{ 2 };
        npy_intp npysize[2] = {size,SIZE};
        PyObject * obj = PyArray_SimpleNew(ND,npysize,getNpyType());
        void * data = PyArray_DATA((PyArrayObject*) obj);
        memcpy(data,data_ptr,size*SIZE*sizeof(TYPE));
        return obj;
    }

    static PyObject * vecToNumPy_Raw(int size, void * data_ptr) {
        const int ND{ 2 };
        npy_intp npysize[2] = {size,SIZE};
        return PyArray_SimpleNewFromData(ND,npysize,getNpyType(),data_ptr);
    }

private:
    template<class VecType, class T>
    static inline void fromNumPy_vec(VecType & res, T * data) {
        unsigned i=0;
        for (unsigned r=0;r<res.size();r++) {
            for (unsigned c=0;c<SIZE;c++) {
                res[r][c] = data[i++];
            }
        }
    }
};


//Vector specialization
template<class T>
class NumpyVecHandler : public DefaultNumPyTypes<T> {};

template<> class NumpyVecHandler<type::Vec3d> : public NumPyTypesVec<NPY_DOUBLE,double,3> {};

template<> class NumpyVecHandler<type::Vec3f> : public NumPyTypesVec<NPY_FLOAT,float,3> {};

template<> class NumpyVecHandler<type::Vec3i> : public NumPyTypesVec<NPY_INT,int,3> {};

template<> class NumpyVecHandler<type::Vec3u> : public NumPyTypesVec<NPY_UINT,unsigned,3> {};

template<> class NumpyVecHandler<type::Vec6d> : public NumPyTypesVec<NPY_DOUBLE,double,6> {};

template<> class NumpyVecHandler<type::Vec6f> : public NumPyTypesVec<NPY_FLOAT,float,6> {};

template<> class NumpyVecHandler<type::RGBAColor> : public NumPyTypesVec<NPY_FLOAT,float,4> {};

template<> class NumpyVecHandler<defaulttype::Rigid3dTypes::Coord> : public NumPyTypesVec<NPY_DOUBLE,double,7> {};

template<> class NumpyVecHandler<defaulttype::Rigid3fTypes::Coord> : public NumPyTypesVec<NPY_DOUBLE,float,7> {};

template<> class NumpyVecHandler<core::topology::BaseMeshTopology::Edge> : public NumPyTypesVec<NPY_UINT,core::topology::BaseMeshTopology::Index,2> {};

template<> class NumpyVecHandler<core::topology::BaseMeshTopology::Triangle> : public NumPyTypesVec<NPY_UINT,core::topology::BaseMeshTopology::Index,3> {};


class SofaPythonTypes {
public:

    template<class T, class VecType>
    static inline bool vecFromNumPy(VecType & res,PyArrayObject * array) {
        return NumpyVecHandler<T>::vecFromNumPy(res,array);
    }

    template<class T, class MatType>
    static inline bool matFromNumPy(MatType & res,PyArrayObject * array) {
        return NumpyVecHandler<T>::matFromNumPy(res,array);
    }

    template<class T, class VecType>
    static PyObject * vecToNumPy_Cpy(VecType & res) {
        return NumpyVecHandler<T>::vecToNumPy_Cpy(res);
    }

    template<class T>
    static PyObject * vecToNumPy_Cpy(int size,const T * data_ptr) {
        return NumpyVecHandler<T>::vecToNumPy_Cpy(size,(void*) data_ptr);
    }

    template<class T>
    static PyObject * vecToNumPy_Raw(int size,const T * data_ptr) {
        return NumpyVecHandler<T>::vecToNumPy_Raw(size,(void*) data_ptr);
    }

    template<class T, class MatType>
    static PyObject * matToNumPy_Cpy(MatType & res) {
        return NumpyVecHandler<T>::matToNumPy_Cpy(res);
    }


    template<class T>
    static PyObject * makePy(T /*v*/) {
        std::cerr << "Error type " << sofa::helper::NameDecoder::decodeTypeName(typeid(T)) << " cannot be created in python" << std::endl;
        Py_RETURN_NONE;
    }

    template<class T>
    static bool getPy(T & /*val*/, PyObject * /*args*/) {
        std::cerr << "Error type " << sofa::helper::NameDecoder::decodeTypeName(typeid(T)) << " cannot be read in python" << std::endl;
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

template<>
inline PyObject * SofaPythonTypes::makePy<type::Vec3d>(type::Vec3d v) {
    return Py_BuildValue("ddd",v[0],v[1],v[2]);
}

template<>
inline PyObject * SofaPythonTypes::makePy<sofa::type::RGBAColor>(sofa::type::RGBAColor v) {
    return Py_BuildValue("ffff",v[0],v[1],v[2],v[3]);
}

template<>
inline PyObject * SofaPythonTypes::makePy<type::Vec6d>(type::Vec6d v) {
    return Py_BuildValue("dddddd",v[0],v[1],v[2],v[3],v[4],v[5]);
}

template<>
inline PyObject * SofaPythonTypes::makePy<type::Vec6f>(type::Vec6f v) {
    return Py_BuildValue("ffffff",v[0],v[1],v[2],v[3],v[4],v[5]);
}

template<>
inline PyObject * SofaPythonTypes::makePy<defaulttype::Rigid3dTypes::Coord>(defaulttype::Rigid3dTypes::Coord v) {
    return Py_BuildValue("ddddddd",v.getCenter()[0],v.getCenter()[1],v.getCenter()[2],v.getOrientation()[0],v.getOrientation()[1],v.getOrientation()[2],v.getOrientation()[3]);
}

template<>
inline PyObject * SofaPythonTypes::makePy<defaulttype::Rigid3fTypes::Coord>(defaulttype::Rigid3fTypes::Coord v) {
    return Py_BuildValue("fffffff",v.getCenter()[0],v.getCenter()[1],v.getCenter()[2],v.getOrientation()[0],v.getOrientation()[1],v.getOrientation()[2],v.getOrientation()[3]);
}



template<>
inline bool SofaPythonTypes::getPy<PyObject*>(PyObject* & val, PyObject * args) {
    val=args;
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<int>(int & val, PyObject * args) {
    int tmp;
    if (! PyArg_Parse(args, "i", &tmp)) return false;
    val=tmp;
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<bool>(bool & val, PyObject * args) {
    int tmp;
    if (! PyArg_Parse(args, "p", &tmp)) return false;
    val=tmp;
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<double>(double & val, PyObject * args) {
    double tmp;
    if (! PyArg_Parse(args, "d", &tmp)) return false;
    val=tmp;
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<float>(float & val, PyObject * args) {
    float tmp;
    if (! PyArg_Parse(args, "f", &tmp)) return false;
    val=tmp;
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<type::Vec3d>(type::Vec3d & val, PyObject * args) {
    double tmp[3];
    if (! PyArg_ParseTuple(args, "ddd", &tmp[0],&tmp[1],&tmp[2])) return false;
    val=type::Vec3d(tmp[0],tmp[1],tmp[2]);
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<sofa::type::RGBAColor>(sofa::type::RGBAColor & val, PyObject * args) {
    float tmp[4];
    if (! PyArg_ParseTuple(args, "ffff", &tmp[0],&tmp[1],&tmp[2],&tmp[3])) return false;
    val=sofa::type::RGBAColor(tmp[0],tmp[1],tmp[2],tmp[3]);
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<type::Vec6d>(type::Vec6d & val, PyObject * args) {
    double tmp[6];
    if (! PyArg_ParseTuple(args, "dddddd", &tmp[0],&tmp[1],&tmp[2], &tmp[3],&tmp[4],&tmp[5])) return false;
    val=type::Vec6d(tmp[0],tmp[1],tmp[2],tmp[3],tmp[4],tmp[5]);
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<type::Vec6f>(type::Vec6f & val, PyObject * args) {
    float tmp[6];
    if (! PyArg_ParseTuple(args, "ffffff", &tmp[0],&tmp[1],&tmp[2], &tmp[3],&tmp[4],&tmp[5])) return false;
    val=type::Vec6f(tmp[0],tmp[1],tmp[2],tmp[3],tmp[4],tmp[5]);
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<defaulttype::Rigid3dTypes::Coord>(defaulttype::Rigid3dTypes::Coord & val, PyObject * args) {
    double tmp[7];
    if (! PyArg_ParseTuple(args, "ddddddd", &tmp[0],&tmp[1],&tmp[2],&tmp[3],&tmp[4],&tmp[5],&tmp[6])) return false;
    val=defaulttype::Rigid3dTypes::Coord(type::Vec3d(tmp[0],tmp[1],tmp[2]),type::Quat(tmp[3],tmp[4],tmp[5],tmp[6]));
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<defaulttype::Rigid3fTypes::Coord>(defaulttype::Rigid3fTypes::Coord & val, PyObject * args) {
    float tmp[7];
    if (! PyArg_ParseTuple(args, "fffffff", &tmp[0],&tmp[1],&tmp[2],&tmp[3],&tmp[4],&tmp[5],&tmp[6])) return false;
    val=defaulttype::Rigid3dTypes::Coord(type::Vec3d(tmp[0],tmp[1],tmp[2]),type::Quat(tmp[3],tmp[4],tmp[5],tmp[6]));
    return true;
}

template<>
inline bool SofaPythonTypes::getPy<std::string>(std::string & val, PyObject * args) {
    char * tmp;
    if(!PyArg_Parse(args, "s", &tmp)) return false;
    val = std::string(tmp);
    return true;
}

}

}
