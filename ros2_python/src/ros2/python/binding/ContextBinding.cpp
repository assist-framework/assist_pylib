#include <ros2/flow/Context.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python::binding {

int bind_rootNode = Ros2Python::RegisterCommand()
.add<ros2::flow::Context>("getObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    std::string objectPath;
    if (! Ros2Python::getPy(objectPath,args)) return Ros2Python::error("the function takes one argument (string)");

    ros2::flow::Context * root = Ros2Python::dynamic_py_cast<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    ros2::flow::BaseObject * obj = root->findObject(objectPath);

    if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + objectPath + std::string(" does not exists"));
    return Ros2Python::createPyObject(obj);
})
.add<ros2::flow::Context>("addObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * kwds) -> PyObject * {
    ros2::flow::Context * root = Ros2Python::dynamic_py_cast<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    flow::BaseObjectDescription arg;
    if (! Ros2Python::getPy(arg.className,args)) return Ros2Python::error("the function needs one argument (string)");

    if (kwds != NULL && Py_SIZE(kwds)>0) {
        PyObject *PyKey, *PyValue;
        Py_ssize_t PyPos = 0;
        while (PyDict_Next(kwds, &PyPos, &PyKey, &PyValue)) {
            PyObject * key_bytes = PyUnicode_AsEncodedString(PyKey, "UTF-8", "strict");
            std::string key (PyBytes_AS_STRING(key_bytes));
            std::string val;
            SofaPythonTypes::getPy(val,PyValue);

            if (key=="template") arg.templateName = val;
            else arg.attributes[key] = val;
        }
    }

    ros2::flow::BaseObject::SPtr obj = flow::ObjectFactory::getInstance()->createObject(&arg);
    if (obj == NULL) return Ros2Python::error(std::string("ERROR the object ") + arg.className + std::string(" is not in the factory"));

    root->addObject(obj);

    return Ros2Python::createPyObject(obj.get());
})
.add<ros2::flow::Context>("delObject", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    ros2::flow::Context * root = Ros2Python::dynamic_py_cast<ros2::flow::Context>(self);
    if (root == NULL) return Ros2Python::error("Error the root context is not initialized");

    std::string object_path;
    if (! Ros2Python::getPy(object_path,args))
        return Ros2Python::error("the function needs one argument (string)");

    flow::BaseObject * object = root->findObject(object_path);
    if (object == NULL)
            return Ros2Python::error(std::string("cannof find object with path ") + object_path);

    root->delObject(object);

    return Ros2Python::returnNone();
})
;

}
