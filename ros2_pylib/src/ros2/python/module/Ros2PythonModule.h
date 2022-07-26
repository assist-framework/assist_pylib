#pragma once

#define PY_SSIZE_T_CLEAN
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION

#include <Python.h>
#include <numpy/arrayobject.h>
#include <memory>
#include <ros2/flow/helper/NameDecoder.h>
#include <ros2/flow/BaseObject.h>
#include <typeinfo>
#include <cxxabi.h>
#include <dlfcn.h>


namespace ros2::python {

class PyWrapper {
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


    virtual ~PyWrapper() {
        free(m_type_name);
        free(m_methods);
    }

    typedef std::shared_ptr<PyWrapper> SPtr;

    inline char * getTypeName() { return m_type_name; }

    inline PyMethodDef * getMethods() { return m_methods; }

    virtual void * getData() = 0;

protected:
    char * m_type_name;
    PyMethodDef * m_methods;
};

class Ros2PythonModule {
public:

    typedef std::unordered_map<const __cxxabiv1::__class_type_info*, PyWrapper::MapCommand> FactoryType; // bind cast function with list of commands

    static void initModule();

    static PyObject* createPyObject(PyWrapper::SPtr sptr);

    static void initNumpy();

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

    static void getCommands(const std::type_info& p, PyWrapper::MapCommand::Map & res) {
        const FactoryType & factory = getFactory();

        for (auto it=factory.cbegin();it!=factory.cend();it++) {
            //first is the cast function
            void * data_tmp;

            if (p.__do_upcast(it->first,&data_tmp)) {
                //If the cast function is ok then we append all the command (in the second) to the object

                const PyWrapper::MapCommand & cast_commands = it->second;
                for (auto it2=cast_commands.map.cbegin();it2!=cast_commands.map.cend();it2++) {
                    const std::string & command_name = it2->first;

                    if (res.find(command_name) != res.end()) {
                        std::cerr << "Warning the command " << command_name << " is registered several times for the object" << std::endl;
                    }

                    res[command_name] = it2->second;
                }
            }
        }
    }
};

template<class T>
class TPyWrapper : public PyWrapper {
public:

    typedef std::shared_ptr<TPyWrapper<T> > SPtr;

    TPyWrapper(T * o)
    : m_object(o) {
        Ros2PythonModule::getCommands(typeid(*m_object),m_map);

        m_methods = (PyMethodDef*) malloc(sizeof(PyMethodDef)*(m_map.size()+1));

        unsigned id=0;
        for (auto it=m_map.cbegin();it!=m_map.cend();it++) {
            m_methods[id].ml_name = it->first.c_str();
            m_methods[id].ml_meth = (PyCFunction)it->second.command;
            m_methods[id].ml_flags = METH_VARARGS|METH_KEYWORDS;
            m_methods[id].ml_doc = it->second.help.c_str();
            id++;
        }
        m_methods[id].ml_name = NULL;
        m_methods[id].ml_meth = NULL;
        m_methods[id].ml_flags = 0;
        m_methods[id].ml_doc = NULL;

        m_type_name = strdup(ros2::flow::helper::NameDecoder::decodeClassName(typeid(*m_object)).c_str());
    }

    void * getData() {
        return m_object;
    }

private:
    T * m_object;
    MapCommand::Map m_map;
};

}
