#include <assist/pylib/AssistPython.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/Context.h>

namespace assist::pylib {

//PyObject * new_vec_d(PyObject */*self*/, PyObject * /*args*/) {
//    return AssistPython::makePyNew<std::vector<double>>();
//}


PyObject * assist_get_context(PyObject */*self*/, PyObject */*args*/) {
    assist::core::Context * root = assist::core::Context::getRootContext();
    if (root == NULL) return AssistPython::returnError("Error the context is not initialized");

    return AssistPython::makePyPtr(root);
}

static PyModuleDef * getModule() {
    static PyMethodDef module_commands[] = {
        {"get_context",  assist_get_context, METH_NOARGS, "Get the root context."},
//        {"new_vec_d",  new_vec_d, METH_VARARGS, "Get the root context."},
        {NULL, NULL, 0, NULL}        /* Sentinel */
    };

    static struct PyModuleDef libassist_pylib_core_Module = {
        PyModuleDef_HEAD_INIT,
        "pylib_core",   /* name of module */
        NULL, /* module documentation, may be NULL */
        -1,       /* size of per-interpreter state of the module,
                     or -1 if the module keeps state in global variables. */
        module_commands,
        NULL,
        NULL,
        NULL,
        NULL
    };

    return &libassist_pylib_core_Module;
}


PyMODINIT_FUNC PyInit_libassist_pylib_core(void) {
    static PyObject* m_assistObject = NULL;
    if (m_assistObject == NULL) m_assistObject = PyModule_Create(getModule());
    return m_assistObject;
}


static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
//	PyRun_SimpleString("import libassist_pybinding_general as pybinding_general");
//    _import_array();
    // AssistPythonModule::initModule();
    AssistPythonModule::make_module_available(PyInit_libassist_pylib_core());
}

}
