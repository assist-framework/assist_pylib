#include <ros2/python/module/ros2_commands.h>

namespace ros2::python {

PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/) {
    if (sofa::simulation::Node::SPtr rootNode = Ros2Python::getRootContext()) {
        return SofaPython::createPyObject(rootNode);
    }

    PyErr_SetString(PyExc_RuntimeError, "Error python is not initialized pleas call initPythonContext first");
    return NULL;
}

}
