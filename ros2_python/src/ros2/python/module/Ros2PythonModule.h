#pragma once

#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <sofa/core/objectmodel/Base.h>

namespace sofa {

namespace sofaterminal {

class SofaPythonModule {
public:
    static void initModule();

    static PyObject* createPyObject(const core::objectmodel::Base::SPtr & sptr);

    static void initNumpy();

    static core::objectmodel::Base::SPtr * reinterpret_base(PyObject * self);

};

}

}
