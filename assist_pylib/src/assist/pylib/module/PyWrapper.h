#pragma once

#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <memory>
#include <assist/core/helper/NameDecoder.h>
#include <typeinfo>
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
        virtual ~BaseFunctionBinding() = default;
        virtual MethodFunction getFunction() const = 0;
        const std::string & getHelp() { return help; }
    protected:
        std::string help;
    };

    class AttributeBinding {
    public:
        PyCFunction getFunction() const  { return fct; }
        const std::string & getHelp() { return help; }

        std::string help;
        PyCFunction fct;
    };

    virtual ~PyWrapper() {}

    // typedef  AttributesFunction;
    typedef std::map<std::string, BaseFunctionBinding::SPtr> MapCommand;

    typedef std::shared_ptr<PyWrapper> SPtr;

    inline const char * getTypeName() { return m_type_name.c_str(); }

    virtual void * getData() = 0;

    template<class C>
    inline C * doCast() {
        return assist::core::helper::AbiCast::abi_dynamic_cast<C>(getData(),getTypeInfo());
    }

    inline void * doCast(const std::type_info & info) {
        return assist::core::helper::AbiCast::abi_dynamic_cast(getData(),getTypeInfo(),info);
    }


    virtual const std::type_info & getTypeInfo() = 0;

protected:
    std::string m_type_name;
};

template<class T>
class PyWrapperPtr : public PyWrapper {
public:

    PyWrapperPtr(T * o)
    : m_object(o)
    , m_type(typeid(*o)) {
        m_type_name += "AssistObjectPtr." + assist::core::helper::NameDecoder::decodeFullName(m_type);
    }

    PyWrapperPtr(const T * o)
    : PyWrapperPtr((T*) o) {}

    const std::type_info & getTypeInfo() override { return m_type; }

    void * getData() override {
        if constexpr (std::is_polymorphic_v<T>) {
            return dynamic_cast<void*>(m_object); // complete object pour polymorphic
        } else {
            return static_cast<void*>(m_object);  // simple cast pour non-polymorphic
        }
    }

private:
    T * m_object;
    const std::type_info & m_type;

};



}
