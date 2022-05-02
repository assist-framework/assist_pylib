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

namespace ros2::python {

class PyWrapper {
public:
    typedef std::function<PyObject * (PyObject * ,PyObject *,PyObject * )> Function;
//    typedef PyObject * Function(PyObject * ,PyObject * );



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

    typedef std::shared_ptr<PyWrapper> SPtr;

    virtual std::string getTypeName() = 0;

    virtual MapCommand::Map & getCommandMap() { return m_map; }


protected:
    MapCommand::Map m_map;
};

class Ros2PythonModule {
public:



    typedef std::unordered_map<const std::type_info *,PyWrapper::MapCommand> FactoryType; // bind cast function with list of commands

    static void initModule();

    static PyObject* createPyObject(PyWrapper::SPtr &sptr);

    static void initNumpy();

    static PyWrapper::SPtr reinterpret_base(PyObject * self);

    static FactoryType & getFactory() {
        static FactoryType * s_factory = NULL;
        if (s_factory == NULL) s_factory = new FactoryType();
        return *s_factory;
    }

    static bool operator_lesser(const std::type_info &a_info, const std::type_info &b_info) {
        if (a_info == b_info) {
            return true;
        } else {
            const __cxxabiv1::__si_class_type_info* other__si_class_type_info = dynamic_cast<const __cxxabiv1::__si_class_type_info*>(&b_info);

            if (!other__si_class_type_info) {
                return false;
            } else {
                const std::type_info *other_base_info = other__si_class_type_info->__base_type;

                if (a_info == *other_base_info) {
                    return true;
                } else {
                    return operator_lesser(a_info, *other_base_info);
                }
            }
        }
    }

    static void getCommands(const std::type_info& p, PyWrapper::MapCommand::Map & res) {
        const FactoryType & factory = getFactory();

        for (auto it=factory.cbegin();it!=factory.cend();it++) {
            //first is the cast function
            if (operator_lesser(*it->first,p)) {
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

    TPyWrapper(T * o)  : m_object(o) {
        Ros2PythonModule::getCommands(typeid(T),m_map);
    }

    std::string getTypeName() override {
        return ros2::flow::helper::NameDecoder::decodeClassName(typeid(T));
    }

    T * getData() {
        return m_object;
    }

private:
    T * m_object;
};



}
