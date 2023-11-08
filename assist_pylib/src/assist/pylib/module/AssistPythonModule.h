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

namespace assist::python {

class PyWrapper {
    friend class AssistPythonModule;
public:

    typedef PyObject * (*Function) (PyObject * ,PyObject *,PyObject * );

    struct FunctionBinding {
        std::string help;
        Function command;

        FunctionBinding() {}

        FunctionBinding(std::string h, Function c) : help(h), command(c) {}
    };

    struct MapCommand {
        typedef std::map<std::string,FunctionBinding> Map;
        std::string name;
        Map map; // list of commands with their respective <help msg, functions>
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

protected:
    unsigned m_nbmethods;
    char * m_type_name;
    PyMethodDef * m_methods;
};


//class CanCast {
//public:
//    typedef std::unique_ptr<CanCast> UPtr;

//    virtual bool canCast(const std::type_info &) = 0;

//    virtual bool isEq(const std::type_info & p) = 0;

//    virtual void doCast(const std::type_info & info,void ** buffer) = 0;

//    static UPtr create_cast(const std::type_info & p);
//};

class ModuleCommand {
public:
    ModuleCommand();
    ModuleCommand(const char*, PyObject *f);
    virtual ~ModuleCommand() {}
    const char * toString() const { return m_name.c_str(); }
    bool isValid() const { return m_function!=NULL; }
    PyObject* execute(PyObject * args = NULL) const;
    inline bool operator==(const ModuleCommand & m) { return m_function == m.m_function; }
    int getNbArguments();

private:
    std::string m_name;
    PyObject * m_function;
};

class AssistPythonModule {
public:

    typedef std::unordered_map<core::helper::CanCast::UPtr, PyWrapper::MapCommand> FactoryType; // bind cast function with list of commands

    static void initModule();

    static void init();

    static PyObject* createPyObject(PyWrapper::SPtr sptr);

    static void initNumpy();

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

    static void registerCommand(const std::type_info & ,const char * command, const char * help, PyWrapper::Function f);

    static void getCommands(const std::type_info& p, PyWrapper::MapCommand::Map & res);

    static std::vector<ModuleCommand> listPyCommands(const char * module);

    static void setUpCommand(PyWrapper * wrapper, const std::type_info & p) {
        PyWrapper::MapCommand::Map map;
        AssistPythonModule::getCommands(p,map);

        wrapper->m_nbmethods = map.size();
        wrapper->m_methods = (PyMethodDef*) malloc(sizeof(PyMethodDef)*(wrapper->m_nbmethods+1));

        unsigned id=0;
        for (auto it=map.cbegin();it!=map.cend();it++) {
            wrapper->m_methods[id].ml_name = strdup(it->first.c_str());
            wrapper->m_methods[id].ml_meth = (PyCFunction) (void*)it->second.command;
            wrapper->m_methods[id].ml_flags = METH_VARARGS|METH_KEYWORDS;
            wrapper->m_methods[id].ml_doc = strdup(it->second.help.c_str());
            id++;
        }
        wrapper->m_methods[id].ml_name = NULL;
        wrapper->m_methods[id].ml_meth = NULL;
        wrapper->m_methods[id].ml_flags = 0;
        wrapper->m_methods[id].ml_doc = NULL;

        std::string type = "AssistObject.";
        type += assist::core::helper::NameDecoder::decodeFullName(p);
        wrapper->m_type_name = strdup(type.c_str());
    }

private:
    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

    static PyWrapper::MapCommand & getCommandFactory(const std::type_info & p);

//    static CanCast::UPtr createCast(const std::type_info &);


};

class PyWrapperInfo : public PyWrapper {
public:

    PyWrapperInfo(const std::type_info & info,void * data)
    : m_data(data) {
        AssistPythonModule::setUpCommand(this,info);
    }

    void * getData() { return m_data; }

    bool canCast(const std::type_info & ) {
        return false;
    }

    void doCast(const std::type_info & /*info*/,void ** buffer) override {
        *buffer = NULL;
    }

private:
    void * m_data;
};

template<class T>
class TPyWrapper : public PyWrapper {
public:

    typedef std::shared_ptr<TPyWrapper<T> > SPtr;

    TPyWrapper(const std::type_info & info) {
        AssistPythonModule::setUpCommand(this,info);
    }

    bool canCast(const std::type_info & info) override {
        return core::helper::CanCast::create(info)->canCast(typeid(T));
    }

    virtual T * getTData() = 0;

    virtual void doCast(const std::type_info & info,void ** buffer) {
        core::helper::CanCast::UPtr cast = core::helper::CanCast::create(info);
        cast->doCast(typeid(T),buffer,getTData());
    }
};

template<class T>
class TPyWrapperPtr : public TPyWrapper<T> {
public:

    TPyWrapperPtr(T * o)
//    : TPyWrapper(typeid(*o))
    : TPyWrapper<T>(typeid(T)) //which one ?
    , m_object(o) {}

    void * getData() { return (void*) m_object; }

    T * getTData() { return m_object; }

private:
    T * m_object;

};

template<class T>
class TPyWrapperCpy : public TPyWrapper<T> {
public:

    TPyWrapperCpy(const T & o)
    : TPyWrapper<T>(typeid(T))
    , m_object(o) {}

    void * getData() { return (void*) &m_object; }

    T * getTData() { return m_object; }

private:
    T m_object;
};


template<class T,typename... Args>
class TPyWrapperNew : public TPyWrapper<T> {
public:

    TPyWrapperNew(T * obj)
    : TPyWrapper<T>(typeid(T))
    , m_object(obj) {}

    virtual ~TPyWrapperNew() {
        delete m_object;
    }

    void * getData() { return (void*) &m_object; }

    T * getTData() { return m_object; }

private:
    T * m_object;
};

}
