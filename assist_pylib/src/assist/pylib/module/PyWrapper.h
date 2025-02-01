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
    typedef PyObject * (*MethodFunction) (PyObject * ,PyObject *,PyObject * );
    typedef PyObject * (*AttributeFunction) (PyObject * , const char* );

    class BaseFunctionBinding {
    public :
        typedef std::shared_ptr<BaseFunctionBinding> SPtr;
        virtual PyCFunction getFunction() = 0;
        const std::string & getHelp() { return help; }
    protected:
        std::string help;
    };

    class AttributeBinding {
    public:
        PyCFunction getFunction() { return fct; }
        const std::string & getHelp() { return help; }

        std::string help;
        PyCFunction fct;
    };

    PyWrapper() {
        addSentinel();
    }

    // typedef  AttributesFunction;
    typedef std::map<std::string, BaseFunctionBinding::SPtr> MapCommand;

    typedef std::shared_ptr<PyWrapper> SPtr;

    inline const char * getTypeName() { return m_type_name.c_str(); }

    virtual void * getData() = 0;

    template<class C>
    inline C * doCast() {
        return assist::core::helper::CanCast::abi_down_dynamic_cast<C>(getData(),getTypeInfo());
    }

    inline void * doCast(const std::type_info & info) {
        return assist::core::helper::CanCast::abi_down_dynamic_cast(getData(),getTypeInfo(),info);
    }


    virtual const std::type_info & getTypeInfo() = 0;

    // const std::map<std::string,AttributeBinding > & getAttributes() { return m_attributes; }

    void addAttribute(std::string n, std::string doc, AttributeFunction f) {
        PyGetSetDef & getset = m_getset[m_getset.size()-1];

        getset.closure = strdup(n.c_str());
        getset.doc = strdup(doc.c_str());
        getset.name = strdup(n.c_str());
        getset.get = (getter) f;
        getset.set = NULL;

        addSentinel();
    }

    PyGetSetDef * dynamic_getset() { return m_getset.data(); }

protected:
    std::string m_type_name;
    // std::map<std::string, AttributeBinding > m_attributes;
    std::vector<PyGetSetDef> m_getset;

    void addSentinel() {
        m_getset.resize(m_getset.size()+1);
        PyGetSetDef & getset = m_getset[m_getset.size()-1];
        getset.closure = NULL;
        getset.doc = NULL;
        getset.get = NULL;
        getset.name = NULL;
        getset.set = NULL;
    }
};


}
