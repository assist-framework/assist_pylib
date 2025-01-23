#pragma once

#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <memory>
#include <assist/core/helper/NameDecoder.h>
#include <typeinfo>
#include <unordered_map>
#include <assist/core/helper/Cast.h>

namespace assist::pylib {

class PyWrapper {
    friend class AssistPythonModule;
public:
    typedef PyObject * (*Function) (PyObject * ,PyObject *,PyObject * );

    class BaseFunctionBinding {
    public :
        typedef std::shared_ptr<BaseFunctionBinding> SPtr;
        virtual PyCFunction getFunction() = 0;
        const std::string & getHelp() { return help; }
    protected:
        std::string help;
    };

    typedef std::function<PyObject*(PyObject*)> AttributesFunction;
    typedef std::map<std::string, BaseFunctionBinding::SPtr> MapCommand;

    typedef std::shared_ptr<PyWrapper> SPtr;

    inline const char * getTypeName() { return m_type_name.c_str(); }

    virtual void * getData() = 0;

    virtual bool canCast(const std::type_info & info) = 0;

    virtual void doCast(const std::type_info & info,void ** buffer) = 0;

    virtual const std::type_info & getTypeInfo() = 0;

    const std::map<std::string,AttributesFunction > & getAttributes() { return m_attributes; }

    void addAttribute(std::string n, AttributesFunction f) { m_attributes[n] = f; }

protected:
    std::string m_type_name;
    std::map<std::string, AttributesFunction > m_attributes;
};


}
