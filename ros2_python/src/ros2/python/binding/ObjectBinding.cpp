#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python::binding {

int bind_object = Ros2Python::RegisterCommand()
.add<ros2::flow::BaseObject>("getData", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string dataPath;
    if (! Ros2Python::getPy(dataPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::BaseObject * object = Ros2Python::reinterpret_self<ros2::flow::BaseObject>(self);

    ros2::flow::BaseData * data = object->findData(dataPath);

    if (data == NULL)
        return Ros2Python::error(std::string("ERROR the object ") + object->getName() + std::string(" does not have data name") + dataPath);

    return Ros2Python::createPyObject(data);
});


}
