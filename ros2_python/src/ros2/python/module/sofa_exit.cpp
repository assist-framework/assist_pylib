#include <ros2/python/module/sofa_commands.h>

namespace sofa {

namespace sofaterminal {

PyObject* sofa_exit(PyObject */*self*/, PyObject */*args*/) {
    exit(0);
    return SofaPython::returnNone();
}

}

}
