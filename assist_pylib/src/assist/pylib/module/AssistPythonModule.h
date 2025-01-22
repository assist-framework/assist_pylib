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
#include "PyWrapper.h"
#include "ArgumentParser.h"
#include <iostream>
#include <sys/mman.h>
#include <cstring>
#include <unistd.h>

namespace assist::pylib {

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

    class AssistPythonType {
    public:

        template<class T>
        static inline NPY_TYPES getNpyType() {
            return AssistPythonTypeConversion<T>::getNpyType();
        }

        template<class T>
        static inline char getNpyChar() {
            return AssistPythonTypeConversion<T>::getNpyChar();
        }

        template<class T>
        static inline bool getPy(T & val, PyObject * obj) {
            return AssistPythonTypeConversion<T>::getPy(obj,&val);
        }

        template<class T>
        static inline PyObject * makePy(const T & obj) {
            return AssistPythonTypeConversion<T>::makePy(&obj);
        }

        //ptr type
        template<class T>
        static inline PyObject * makePyPtr(T * obj, const std::type_info & derived = typeid(T)) {
            PyWrapper::SPtr wrapper(new TPyWrapperPtr<T>(obj,derived));
            return AssistPythonModule::createPyObject(wrapper);
        }

        //copy data to python object (delete if python delete the object)
        template<class T>
        static inline PyObject * makePyCpy(const T & obj) {
            PyWrapper::SPtr wrapper(new TPyWrapperCpy<T>(obj));
            return AssistPythonModule::createPyObject(wrapper);
        }

        //copy data to python object (delete if python delete the object)
        template<class T, typename... Args>
        static inline PyObject * makePyNew(Args&&... args) {
            T * obj = new T(args...);
            PyWrapper::SPtr wrapper(new TPyWrapperNew<T>(obj));
            return AssistPythonModule::createPyObject(wrapper);
        }

        //copy data to python object (delete if python delete the object)
        template<class T>
        static inline PyObject * makePyNew(T * obj) {
            PyWrapper::SPtr wrapper(new TPyWrapperNew<T>(obj));
            return AssistPythonModule::createPyObject(wrapper);
        }
    };


    template<class T>
    class WrapperArgument : public PyArgument {
    public:

        WrapperArgument(PyObject * obj) {
            m_wrapper = AssistPythonModule::reinterpret_base(obj);
            //		std::cout<<"WrapperArgument 1 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;

            if (m_wrapper==NULL) {
                std::stringstream str_err;
                str_err << "Cannot cast to PyWrapper::SPtr ! " << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                    " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
                setError(str_err.str());
                return;
            }
            //		std::cout<<"WrapperArgument 2 : "<<core::helper::NameDecoder::decodeFullName(typeid(T))<<std::endl;

            if (!m_wrapper->canCast(typeid(T))) {
                std::stringstream str_err;
                str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) <<
                    " is required but " << m_wrapper->getTypeName() << " is provided ";
                setError(str_err.str());
            }

            //        m_pointer = (TPyWrapper<T> *) m_wrapper.get();
        }

        void doCast(const std::type_info & info,void ** buffer) override {
            m_wrapper->doCast(info,buffer);
        }

    private:
        PyWrapper::SPtr m_wrapper;
    };

    template<class T>
    class SimpleArgument : public PyArgument {
    public:

        SimpleArgument(PyObject * obj) {
            if (! AssistPythonType::getPy<T>(m_data,obj)) {
                std::stringstream str_err;
                str_err << core::helper::NameDecoder::decodeFullName(typeid(T)) << " is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
                setError(str_err.str());
            }
        }

        virtual void doCast(const std::type_info & /*info*/,void ** buffer) {
            *buffer = &m_data;
        }

    private:
        T m_data;
    };

    class ArrayArgument : public PyArgument {
    public:

        ArrayArgument(PyObject * obj) {
            if (! AssistPythonType::getPy<PyArrayObject*>(m_data,obj)) {
                std::stringstream str_err;
                str_err << " PyArrayObject is required but " << std::string(Py_TYPE(obj)->tp_name) << " is provided ";
                setError(str_err.str());
            }
        }

        void doCast(const std::type_info & /*info*/,void ** buffer) override {
            *buffer = *buffer;
        }

    private:
        PyArrayObject * m_data;
    };



    template<class T>
    class ArgumentCreator {
    public:

        static inline PyArgument::UPtr create(PyObject * obj) {
            return PyArgument::UPtr(new WrapperArgument<T>(obj));
        }

    };

    template<class... VArgs>
    class ParsedArguments {
    public:

        template <std::size_t I, typename T, typename ...Ts>
        struct N_type_impl {
            using type = typename N_type_impl<I-1, Ts...>::type;
        };

        template <typename T, typename ...Ts>
        struct N_type_impl<0, T, Ts...> {
            using type = T;
        };

        typedef std::shared_ptr<ParsedArguments<VArgs...>> SPtr;

        //Automatic cast the data to the Siem type
        template<int S>
        inline typename N_type_impl<S,VArgs...>::type * get() {
            typename N_type_impl<S,VArgs...>::type * ptr = NULL;
            m_arguments[S]->doCast(typeid(typename N_type_impl<S,VArgs...>::type),(void**) &ptr);
            return ptr;
        }

        //    template<int S>
        //    inline std::tuple_element_t<S, std::tuple<VArgs...>> * get() {
        //        return (std::tuple_element_t<S, std::tuple<VArgs...>> *) m_arguments[S]->data();
        //    }

        std::string error() {
            if (m_error.size()) return m_error;

            std::ostringstream err;
            err << "Some arguments are invalid :" << std::endl;;
            for (unsigned i=0;i<sizeof...(VArgs);i++) {
                if (m_arguments[i] == NULL)
                    err << " - Argument " << i << " is NULL " << std::endl;;

                if (! m_arguments[i]->isValid())
                    err << " - " << i << " : " << m_arguments[i]->error() << std::endl;;
            }

            return err.str();
        }

        void setError(const char * err) {
            m_error = std::string(err);
        }

        bool isValid() {
            if (m_error.size()) return false;
            for (unsigned i=0;i<sizeof...(VArgs);i++) {
                if (m_arguments[i] == NULL) return false;
                if (!m_arguments[i]->isValid()) return false;
            }
            return true;
        }

        template<class T>
        inline void createArgument(unsigned i, PyObject * obj) {
            m_arguments[i] = ArgumentCreator<T>::create(obj);
        }

    private:
        PyArgument::UPtr m_arguments[sizeof...(VArgs)];
        std::string m_error;
    };

    class ArgumentParsing {
    public:

        static inline unsigned size(PyObject * args) {
            return Py_SIZE(args);
        }

        template<class ... VArgs>
        static inline typename ParsedArguments<VArgs...>::SPtr parseArguments(PyObject * args) {
            auto res = typename ParsedArguments<VArgs...>::SPtr(new ParsedArguments<VArgs...>());

            constexpr unsigned SIZE = sizeof...(VArgs);
            if (size(args) != SIZE) {
                res->setError("Wrong number of parameters");
                return res;
            }

            std::index_sequence_for<VArgs...> seqId{};

            std::string parse_pack;

            void * addr[SIZE];
            PyObject * objects[SIZE];

            for (unsigned i=0;i<SIZE;i++) {
                parse_pack.push_back('O');
                addr[i] = &objects[i];
            }

            if (! parseArguments_unpack(args, parse_pack.c_str(), seqId, addr)) {
                res->setError("Cannot unpack parameters");
                return res;
            }

            unsigned i=0;
            ([&] {// Lambda loop over arguments
                //            const std::type_info & p = typeid(VArgs);
                PyObject * arg_i = objects[i];
                res->template createArgument<VArgs>(i, arg_i);
                i++;
            } (), ...);

            return res;
        }


    private:
        template<std::size_t...  Idx>
        static inline bool parseArguments_unpack(PyObject * args,
                                                 const char * str,
                                                 std::index_sequence<Idx...>,
                                                 void ** addr) {
            return PyArg_ParseTuple(args, str, addr[Idx]...);
        }
    };

    class SimpleFunctionBinding : public PyWrapper::BaseFunctionBinding {
    public:
        typedef PyWrapper::Function FunctionBinding;

        SimpleFunctionBinding(std::string h, FunctionBinding c) {
            this->help = h;
            this->command = c;
        }

        PyCFunction getFunction() override { return (PyCFunction) command;}

    private:
        PyWrapper::Function command;
    };

    template<class SELF, class... ARGS>
    class ArgumentParsingFunctionBinding : public PyWrapper::BaseFunctionBinding {
    public:
        typedef PyObject* (*FunctionBinding)(SELF *, ParsedArguments<ARGS...> * args);

        ArgumentParsingFunctionBinding(std::string h, FunctionBinding c) {
            this->help = h;
            // this->m_command = c;

            void * fct = create_dynamic_function();
            getStaticBindingMap()[fct] = c;
            this->m_ptr_wrapper = (PyCFunction) fct;
        }

        PyCFunction getFunction() override { return m_ptr_wrapper; }

        // Génération d'une fonction dynamique
        void* create_dynamic_function() {
            const size_t code_size = 64;

            // Allocation de mémoire exécutable
            void* memory = mmap(nullptr, code_size, PROT_READ | PROT_WRITE | PROT_EXEC,
                                MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (memory == MAP_FAILED) {
                throw std::runtime_error("Failed to allocate executable memory");
            }

            uint8_t* code = static_cast<uint8_t*>(memory);
            size_t offset = 0;

            // 1. Sauvegarder les registres critiques
            code[offset++] = 0x51; // push rcx (sauvegarder RCX)
            code[offset++] = 0x52; // push rdx (sauvegarder RDX)
            code[offset++] = 0x53; // push rbx (sauvegarder RBX)

            // 2. Charger l'adresse de la fonction courante dans RCX (quatrième paramètre)
            uintptr_t function_address = reinterpret_cast<uintptr_t>(memory);
            code[offset++] = 0x48; // REX.W
            code[offset++] = 0xb9; // movabs rcx, <immediate>
            std::memcpy(&code[offset], &function_address, sizeof(uintptr_t));
            offset += sizeof(uintptr_t);

            // 3. Charger l'adresse de target_function_wrapper dans RAX
            uintptr_t target_function_address = reinterpret_cast<uintptr_t>(&target_function_wrapper);
            code[offset++] = 0x48; // REX.W
            code[offset++] = 0xb8; // movabs rax, <immediate>
            std::memcpy(&code[offset], &target_function_address, sizeof(uintptr_t));
            offset += sizeof(uintptr_t);

            // 4. Appeler target_function_wrapper
            code[offset++] = 0xff; // call rax
            code[offset++] = 0xd0; // call rax

            // 5. Restaurer les registres sauvegardés
            code[offset++] = 0x5b; // pop rbx (restaurer RBX)
            code[offset++] = 0x5a; // pop rdx (restaurer RDX)
            code[offset++] = 0x59; // pop rcx (restaurer RCX)

            // 6. Retourner au point appelant
            code[offset++] = 0xc3; // ret

            // Vérifier que le code généré ne dépasse pas la taille allouée
            if (offset > code_size) {
                munmap(memory, code_size);
                throw std::runtime_error("Generated code exceeds allocated size");
            }

            return memory;
        }

    private:
        // FunctionBinding m_command;
        PyCFunction m_ptr_wrapper;

        static std::map<void*,FunctionBinding> & getStaticBindingMap() {
            static std::map<void*,FunctionBinding> s_functions_parsed;
            return s_functions_parsed;
        }


        static PyObject * target_function_wrapper(PyObject * self,PyObject * args,PyObject * /*kword*/,void * call_fct) {
            SELF * root = AssistPythonModule::reinterpret_self<SELF>(self);
            if (root == NULL) return AssistPythonModule::returnError("Cannot cast Sefl");

            typename ParsedArguments<ARGS...>::SPtr pargs = ArgumentParsing::parseArguments<ARGS...>(args);
            if (! pargs->isValid()) return AssistPythonModule::returnError(pargs->error());

            auto it = getStaticBindingMap().find(call_fct);
            if (it == getStaticBindingMap().cend()) {
                return AssistPythonModule::returnError("Cannot find binding wrapper");
            }
            FunctionBinding fct = it->second;
            return fct(root,pargs.get());
        }
    };


    typedef std::unordered_map<const std::type_info *, PyWrapper::MapCommand> FactoryType; // bind cast function with list of commands

    static PyObject* createPyObject(PyWrapper::SPtr sptr);

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

    template<class T>
    static inline T * reinterpret_self(PyObject * self) {
        PyWrapper::SPtr base = AssistPythonModule::reinterpret_base(self);
        if (base==NULL) return NULL;

        T * res;
        base->doCast(typeid(T),(void**) &res);
        return res;
    }

    static void initModule();

    static PyObject * returnError(std::string msg) {
        PyErr_SetString(PyExc_RuntimeError,msg.c_str());
        return PyExc_RuntimeError;
    }

    template<class T>
    static inline void registerCommand(const char * command, const char * help, PyWrapper::Function f) {
        PyWrapper::MapCommand & command_factory = getCommandFactory<T>();
        std::string typeName = assist::core::helper::NameDecoder::decodeFullName(typeid(T));

        if (command_factory.map.find(command) != command_factory.map.cend()) {
            std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
            return;
        }

        command_factory.name = typeName;
        command_factory.map[command] = PyWrapper::BaseFunctionBinding::SPtr(new SimpleFunctionBinding(help,f));
    }

    template<class T,class... Vargs>
    static inline void registerCommandArgs(const char * command, const char * help, typename ArgumentParsingFunctionBinding<T,Vargs...>::FunctionBinding func) {
        PyWrapper::MapCommand & command_factory = getCommandFactory<T>();
        std::string typeName = assist::core::helper::NameDecoder::decodeFullName(typeid(T));

        if (command_factory.map.find(command) != command_factory.map.cend()) {
            std::cerr << "Error, this command " << command << " is already registered for type " << typeName << std::endl;
            return;
        }

        command_factory.name = typeName;
        command_factory.map[command] = PyWrapper::BaseFunctionBinding::SPtr(new ArgumentParsingFunctionBinding(help,func));
    }

    static void getCommands(PyWrapper * wrapper, PyWrapper::MapCommand::BindingMap & res);

    static std::vector<ModuleCommand> listPyCommands(const char * module);

    static inline void setUpCommand(PyWrapper * wrapper) {
        PyWrapper::MapCommand::BindingMap map;
        AssistPythonModule::getCommands(wrapper,map);

        wrapper->m_nbmethods = map.size();
        wrapper->m_methods = (PyMethodDef*) malloc(sizeof(PyMethodDef)*(wrapper->m_nbmethods+1));

        unsigned id=0;
        for (auto it=map.cbegin();it!=map.cend();it++) {
            wrapper->m_methods[id].ml_name = strdup(it->first.c_str());
            wrapper->m_methods[id].ml_meth = (PyCFunction) (void*)it->second->getFunction();
            wrapper->m_methods[id].ml_flags = METH_VARARGS|METH_KEYWORDS;
            wrapper->m_methods[id].ml_doc = strdup(it->second->getHelp().c_str());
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

    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

private:
//    static PyWrapper::MapCommand::SPtr getCommandFactory(const std::type_info & p);
    template<class T>
    static PyWrapper::MapCommand & getCommandFactory() {
        FactoryType & factory = AssistPythonModule::getFactory();

        auto it = factory.find(&typeid(T));
        if (it != factory.cend()) return it->second;

        auto & res = factory[&typeid(T)];
        res.cast = core::helper::CanCast::create(typeid(T));
        return res;
    }
};

using AssistPythonType=AssistPythonModule::AssistPythonType;


}
