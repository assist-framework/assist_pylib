#pragma once

#include <ros2/python/Ros2Python.h>

namespace sofa {

namespace sofaterminal {

PyObject * sofa_open(PyObject */*self*/, PyObject *args);

PyObject * sofa_root(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_gui(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_exit(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_factory(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_step(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_clear(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_glut(PyObject */*self*/, PyObject */*args*/);

PyObject * sofa_load(PyObject */*self*/, PyObject * args);

PyObject * sofa_timer(PyObject */*self*/, PyObject */*args*/);

}

}
