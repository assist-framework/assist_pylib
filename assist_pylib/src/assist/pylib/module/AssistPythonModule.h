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


    class MapCommand {
    public:
        typedef std::shared_ptr<MapCommand> SPtr;

        virtual bool canCast(PyWrapper * wrapper) = 0;

        typedef std::map<std::string,FunctionBinding> Map;
        std::string name;
        Map map; // list of commands with their respective <help msg, functions>
    };

    template<class T>
    class TMapCommand : public MapCommand{
    public:
        typedef std::shared_ptr<MapCommand> SPtr;

        TMapCommand() {
            m_cast = core::helper::CanCast::create(typeid(T));
        }

        bool canCast(PyWrapper * wrapper) override {
//            if (typeid(T) == wrapper->getTypeInfo()) return true;

//            auto cast = core::helper::CanCast::create(wrapper->getTypeInfo());

            std::cout << (/*cast->canCast(typeid(T)) || */m_cast->canCast(wrapper->getTypeInfo())) << " : " <<
                         core::helper::NameDecoder::decodeFullName(typeid(T)) << " " <<
                         core::helper::NameDecoder::decodeFullName(wrapper->getTypeInfo()) <<
                         std::endl;

            return
//                    cast->canCast(typeid(T))
//                    ||
                    m_cast->canCast(wrapper->getTypeInfo());

//            return core::helper::CanCast::create(wrapper->getTypeInfo())->canCast(typeid(T));

//            if (typeid(T) == wrapper->getTypeInfo()) return true;

//            m_tmp = NULL;
//            m_cast->doCast(typeid(T),
//                           (void**) &m_tmp,
//                           wrapper->getData());

//            if ((long) m_tmp - (long) wrapper->getData()) {
//                std::cout << "CAST OK " << core::helper::NameDecoder::decodeFullName(typeid(T)) << std::endl;
//            }

//            return ((long) m_tmp - (long) wrapper->getData());
//            return false;
        }

        core::helper::CanCast::UPtr m_cast;
//        T * m_tmp;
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

    typedef std::unordered_map<const std::type_info *, PyWrapper::MapCommand::SPtr> FactoryType; // bind cast function with list of commands

    static void initModule();

    static void init();

    static PyObject* createPyObject(PyWrapper::SPtr sptr);

    static void initNumpy();

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

//    static void registerCommand(const std::type_info & ,const char * command, const char * help, PyWrapper::Function f);
    template<class T>
    static inline void registerCommand(const char * command, const char * help, PyWrapper::Function f) {
        PyWrapper::MapCommand::SPtr command_factory = getCommandFactory<T>();
        std::string typeName = assist::core::helper::NameDecoder::decodeFullName(typeid(T));

        if (command_factory->map.find(command) != command_factory->map.cend()) {
    //                std::string type = sofa::core::objectmodel::BaseClass::decodeClassName(typeid(T));
    //                std::string templateName = sofa::core::objectmodel::BaseClass::decodeTemplateName(typeid(T));
            std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
            return;
        }

        command_factory->name = typeName;
        command_factory->map[command] = PyWrapper::FunctionBinding(help,f);
    }

    static void getCommands(PyWrapper * wrapper, PyWrapper::MapCommand::Map & res);

    static std::vector<ModuleCommand> listPyCommands(const char * module);

    static inline void setUpCommand(PyWrapper * wrapper) {
        PyWrapper::MapCommand::Map map;
        AssistPythonModule::getCommands(wrapper,map);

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
        type += assist::core::helper::NameDecoder::decodeFullName(wrapper->getTypeInfo());
        wrapper->m_type_name = strdup(type.c_str());
    }

private:
    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

//    static PyWrapper::MapCommand::SPtr getCommandFactory(const std::type_info & p);
    template<class T>
    static PyWrapper::MapCommand::SPtr getCommandFactory() {
        FactoryType & factory = AssistPythonModule::getFactory();

        auto it = factory.find(&typeid(T));
        if (it != factory.cend()) return it->second;

        PyWrapper::MapCommand::SPtr command_factory(new PyWrapper::TMapCommand<T>());
        factory[&typeid(T)] = command_factory;
        return command_factory;
    }
//    static CanCast::UPtr createCast(const std::type_info &);


};

class PyWrapperInfo : public PyWrapper {
public:

    PyWrapperInfo(const std::type_info & info,void * data)
    : m_data(data)
    , m_info(info){
        AssistPythonModule::setUpCommand(this);
    }

    void * getData() { return m_data; }

    bool canCast(const std::type_info & ) {
        return false;
    }

    void doCast(const std::type_info & /*info*/,void ** buffer) override {
        *buffer = NULL;
    }

    const std::type_info & getTypeInfo() override { return m_info; }

private:
    void * m_data;
    const std::type_info & m_info;
};

template<class T>
class TPyWrapper : public PyWrapper {
public:

    typedef std::shared_ptr<TPyWrapper<T> > SPtr;

    TPyWrapper(const std::type_info & t)
    : m_derived_type(t) {}

    bool canCast(const std::type_info & info) override {
        return core::helper::CanCast::create(info)->canCast(typeid(T));
    }

    void * getData() { return getTData(); }

    virtual T * getTData() = 0;

    virtual void doCast(const std::type_info & info,void ** buffer) {
        core::helper::CanCast::UPtr cast = core::helper::CanCast::create(info);
        cast->doCast(typeid(T),buffer,getTData());
    }

    const std::type_info & getTypeInfo() override { return m_derived_type; }

private:
    const std::type_info & m_derived_type;
};

template<class T>
class TPyWrapperPtr : public TPyWrapper<T> {
public:

    TPyWrapperPtr(T * o, const std::type_info & d = typeid(T))
    : TPyWrapper<T>(d)
    , m_object(o) {
        AssistPythonModule::setUpCommand(this);
    }

    T * getTData() { return m_object; }

private:
    T * m_object;

};

template<class T>
class TPyWrapperCpy : public TPyWrapper<T> {
public:

    TPyWrapperCpy(const T & o)
    : TPyWrapper<T>(typeid(T))
    , m_object(o) {
        AssistPythonModule::setUpCommand(this);
    }

    T * getTData() { return m_object; }

private:
    T m_object;
};


template<class T,typename... Args>
class TPyWrapperNew : public TPyWrapper<T> {
public:

    TPyWrapperNew(T * obj)
    : TPyWrapper<T>(typeid(T))
    , m_object(obj) {
        AssistPythonModule::setUpCommand(this);
    }

    virtual ~TPyWrapperNew() {
        delete m_object;
    }

    T * getTData() { return m_object; }

private:
    T * m_object;
};

}
