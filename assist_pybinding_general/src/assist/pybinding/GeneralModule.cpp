#include <assist/pybinding/GeneralModule.h>

namespace assist::python {


PyObject * Pybinding_general::new_vec_d(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyNew<std::vector<double>>();
}


}
