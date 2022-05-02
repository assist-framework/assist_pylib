#pragma once

#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <memory>
#include <ros2/flow/helper/NameDecoder.h>

namespace ros2::python {

class PyWrapper {
public:
    typedef std::shared_ptr<PyWrapper> SPtr;

    virtual std::string getTypeName() = 0;
};

template<class T>
class TPyWrapper : public PyWrapper {
public:

    typedef std::shared_ptr<TPyWrapper<T> > SPtr;

    TPyWrapper(T * o)  : m_object(o) {}

    std::string getTypeName() override {
        return ros2::flow::helper::NameDecoder::decodeClassName(typeid(T));
    }

    T * getData() {
        return m_object;
    }

private:
    T * m_object;
};

class Ros2PythonModule {
public:
    static void initModule();

    static PyObject* createPyObject(PyWrapper::SPtr &sptr);

    static void initNumpy();

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

};

}
