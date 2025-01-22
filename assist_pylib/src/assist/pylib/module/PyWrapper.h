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

    struct MapCommand {
        typedef std::map<std::string,BaseFunctionBinding::SPtr> BindingMap;

        std::string name;
        BindingMap map; // list of commands with their respective <help msg, functions>
        core::helper::CanCast::UPtr cast;
    };

    PyWrapper()
    : m_nbmethods(0)
    , m_type_name(NULL)
    , m_methods(NULL) {}

    virtual ~PyWrapper() {
        free(m_type_name);
        for (unsigned i=0;i<m_nbmethods;i++) {
            free((char*) m_methods[i].ml_name);
            free((char*) m_methods[i].ml_doc);
        }
        free(m_methods);
    }

    typedef std::shared_ptr<PyWrapper> SPtr;

    inline char * getTypeName() { return m_type_name; }

    inline PyMethodDef * getMethods() { return m_methods; }

    virtual void * getData() = 0;

    inline unsigned getNbCommands() { return m_nbmethods; }

    virtual bool canCast(const std::type_info & info) = 0;

    virtual void doCast(const std::type_info & info,void ** buffer) = 0;

    virtual const std::type_info & getTypeInfo() = 0;

protected:
    unsigned m_nbmethods;
    char * m_type_name;
    PyMethodDef * m_methods;
};


}
