#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class PyModule_blender {
public:

    static PyObject * blender_modal(PyObject */*self*/, PyObject */*args*/);

    static PyObject * init_blender(PyObject */*self*/, PyObject */*args*/);

    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"blender_modal",  blender_modal, METH_VARARGS, "Get number of keyws in imgui."},
            {"init_blender",  init_blender, METH_VARARGS, "Initialize blender module."},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pylib_blender_Module = {
            PyModuleDef_HEAD_INIT,
            "pylib_blender",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pylib_blender_Module;
    }

};

}
