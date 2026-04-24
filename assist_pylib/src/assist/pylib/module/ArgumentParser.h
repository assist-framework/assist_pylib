#pragma once

#include <Python.h>
#include <numpy/arrayobject.h>
#include <memory>
#include <assist/core/helper/NameDecoder.h>
#include <typeinfo>
#include <assist/core/helper/Cast.h>
#include <assist/pylib/module/AssistPythonTypes.h>

namespace assist::pylib {

class PyArgument {
public:
    typedef std::unique_ptr<PyArgument> UPtr;

    PyArgument() : is_valid(true) {}

    virtual ~PyArgument() {}

    bool isValid() { return is_valid; }

    std::string & error() { return m_error; }

    virtual void doCast(void ** buffer) = 0;

protected:
    std::string m_error;
    bool is_valid;

    void setError(const std::string & e) {
        is_valid = false;
        m_error = e;
    }
};



}
