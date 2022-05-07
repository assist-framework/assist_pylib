#include <ros2/python/module/ros2_commands.h>
#include <ros2/flow/Context.h>

namespace ros2::python {

PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/) {
    ros2::flow::BaseContext * root = ros2::flow::BaseContext::getRootContext();
    if (root == NULL) return Ros2Python::error("Error the context is not initialized");

    return Ros2Python::createPyObject(root);
}

}
