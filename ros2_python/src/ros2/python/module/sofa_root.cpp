#include <ros2/python/module/sofa_commands.h>

namespace sofa {

namespace sofaterminal {

PyObject * sofa_root(PyObject */*self*/, PyObject */*args*/) {
    if (sofa::simulation::Node::SPtr rootNode = SofaPython::getRootContext()) {
        return SofaPython::createPyObject(rootNode);
    }

    PyErr_SetString(PyExc_RuntimeError, "Error python is not initialized pleas call initPythonContext first");
    return NULL;
}

}

}
