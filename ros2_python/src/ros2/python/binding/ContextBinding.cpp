#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>

namespace ros2::python::binding {


struct RegisterNodeCommand {

    template<class CONTEXT>
    RegisterNodeCommand & add() {
        Ros2Python::RegisterCommand()
        .add<CONTEXT>("getObject", "Get an object from the graph",
        [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
            std::string objectPath;
            if (! Ros2Python::getPy(objectPath,args)) return Ros2Python::error("the function takes one argument (string)");

            CONTEXT * root = Ros2Python::reinterpret_self<CONTEXT>(self);
            if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

            ros2::flow::BaseObject * obj = root->getObject(objectPath).get();

            if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + objectPath + std::string(" does not exists"));
            return Ros2Python::createPyObject(obj);
        });
        return *this;
    }

    operator int() { return 0; }
};

int bind_rootNode = RegisterNodeCommand()
.add<ros2::flow::Context>();

}
