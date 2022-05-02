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

int bind_object = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseObject>("getData", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string dataPath;
    if (! Ros2Python::getPy(dataPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::BaseObject * object = Ros2Python::reinterpret_self<ros2::flow::BaseObject>(self);
    if (object == NULL) return Ros2Python::error("Error the object context is null");

    ros2::flow::BaseData * data = object->findData(dataPath);

    if (data == NULL) return Ros2Python::error(std::string("ERROR the object ") + object->getName() + std::string(" does not have data name") + dataPath);
    return Ros2Python::createPyObject(data);
});

int bind_schedulerNode = Ros2Python::RegisterCommand()
.add<ros2::flow::RTScheduler>("popo", "Get an object from the graph",
[] (PyObject * /*self*/, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    return Ros2Python::returnNone();
});



int bind_data = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseData>("getValue", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::BaseData * data = Ros2Python::reinterpret_self<ros2::flow::BaseData>(self);
    if (data == NULL) return Ros2Python::error("Error the is null");

    std::cout << "Value is : " << data->getValueString() << std::endl;
    return Ros2Python::returnNone();
});

int bind_dataString = Ros2Python::RegisterCommand()
.add<ros2::flow::Data<std::string> >("print", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::Data<std::string> * data = Ros2Python::reinterpret_self<ros2::flow::Data<std::string> >(self);
    if (data == NULL) return Ros2Python::error("Error the is null");

    std::cout << "Value print is : " << data->getValue() << std::endl;
    return Ros2Python::returnNone();
});

}
