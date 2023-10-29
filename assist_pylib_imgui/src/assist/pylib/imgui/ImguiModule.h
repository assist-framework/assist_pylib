#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class PyModule_imgui {
public:

//    static PyObject * open_gui(PyObject */*self*/, PyObject */*args*/);

    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
//            {"open_gui",  open_gui, METH_NOARGS, "Open a gui"},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pylib_imgui_Module = {
            PyModuleDef_HEAD_INIT,
            "pylib_imgui",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pylib_imgui_Module;
    }

};

}
