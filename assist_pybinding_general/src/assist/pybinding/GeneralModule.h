#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {

class Pybinding_general {
public:

    static PyObject * new_vec_d(PyObject */*self*/, PyObject */*args*/);


    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"new_vec_d",  new_vec_d, METH_VARARGS, "Get the root context."},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pybinding_general_Module = {
            PyModuleDef_HEAD_INIT,
            "pybinding_general",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pybinding_general_Module;
    }

};

}
