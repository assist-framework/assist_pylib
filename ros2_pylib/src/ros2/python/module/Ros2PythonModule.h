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

protected:
    unsigned m_nbmethods;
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

        //temp data for the upcast
        static int data_tmp[32];

        for (auto it=factory.cbegin();it!=factory.cend();it++) {
            //first is the cast function

            if (p.__do_upcast(it->first,(void**)&data_tmp)) {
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
        MapCommand::Map map;
        Ros2PythonModule::getCommands(typeid(*m_object),map);

        m_nbmethods = map.size();
        m_methods = (PyMethodDef*) malloc(sizeof(PyMethodDef)*(m_nbmethods+1));

        unsigned id=0;
        for (auto it=map.cbegin();it!=map.cend();it++) {
            m_methods[id].ml_name = strdup(it->first.c_str());
            m_methods[id].ml_meth = (PyCFunction)it->second.command;
            m_methods[id].ml_flags = METH_VARARGS|METH_KEYWORDS;
            m_methods[id].ml_doc = strdup(it->second.help.c_str());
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
};

}
