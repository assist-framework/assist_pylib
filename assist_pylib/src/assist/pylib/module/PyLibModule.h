#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::python {


class PyLibModule {
public:

    static PyObject * assist_root(PyObject */*self*/, PyObject */*args*/);

    static PyObject * assist_load_plugin(PyObject */*self*/, PyObject */*args*/);

//    static PyObject * assist_load_gl(PyObject */*self*/, PyObject */*args*/);
//
//    static PyObject * assist_load_qt(PyObject */*self*/, PyObject */*args*/);

    static PyObject * assist_list_plugins(PyObject */*self*/, PyObject */*args*/);

    static PyObject * assist_start(PyObject */*self*/, PyObject */*args*/);

    static PyModuleDef * getModule() {
        static PyMethodDef module_commands[] = {
            {"root",  assist_root, METH_NOARGS, "Get the root context."},
            {"load_plugin",  assist_load_plugin, METH_VARARGS, "Load a plugin."},
//            {"load_gl",  assist_load_gl, METH_VARARGS, "Activate/Desactivate gl loading."},
//            {"load_qt",  assist_load_qt, METH_VARARGS, "Activate/Desactivate qt loading."},
            {"list_plugins",  assist_list_plugins, METH_VARARGS, "List plugins."},
            {"start",  assist_start, METH_VARARGS, "Start scheduler."},
            {NULL, NULL, 0, NULL}        /* Sentinel */
        };

        static struct PyModuleDef libassist_pylibModule = {
            PyModuleDef_HEAD_INIT,
            "libassist_pylib",   /* name of module */
            NULL, /* module documentation, may be NULL */
            -1,       /* size of per-interpreter state of the module,
                         or -1 if the module keeps state in global variables. */
            module_commands,
            NULL,
            NULL,
            NULL,
            NULL
        };

        return &libassist_pylibModule;
    }
};



}
