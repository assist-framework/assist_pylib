#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/RTScheduler.h>


namespace ros2::python::binding {

int bind_rootNode = Ros2Python::RegisterCommand()
.add<ros2::flow::Context>("getObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string objectPath;
    if (! Ros2Python::getPy(objectPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::Context * root = Ros2Python::reinterpret_self<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    ros2::flow::BaseObject * obj = root->getObject(objectPath).get();

    if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + objectPath + std::string(" does not exists"));
    return Ros2Python::createPyObject(obj);
});





int bind_schedulerNode = Ros2Python::RegisterCommand()
.add<ros2::flow::RTScheduler>("popo", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    return Ros2Python::returnNone();
});

}
