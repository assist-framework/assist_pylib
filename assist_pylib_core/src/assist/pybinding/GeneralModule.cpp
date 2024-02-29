#include <assist/pybinding/GeneralModule.h>

namespace assist::pylib {


PyObject * PyModule_general::new_vec_d(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyNew<std::vector<double>>();
}


}
