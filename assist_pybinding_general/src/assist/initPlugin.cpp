#include <assist/pylib/AssistPython.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/pybinding/GeneralModule.h>

namespace assist::python {

PyMODINIT_FUNC PyInit_libassist_pybinding_general(void) {
    static PyObject* m_assistObject = NULL;
    if (m_assistObject == NULL) m_assistObject = PyModule_Create(Pybinding_general::getModule());
    return m_assistObject;
}


static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
//	PyRun_SimpleString("import libassist_pybinding_general as pybinding_general");

//    _import_array();
}

}
