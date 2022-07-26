#pragma once

#include <ros2/python/Ros2Python.h>

namespace ros2::python {

PyObject * ros2_root(PyObject */*self*/, PyObject */*args*/);

PyObject * ros2_load_plugin(PyObject */*self*/, PyObject */*args*/);

PyObject * ros2_load_gl(PyObject */*self*/, PyObject */*args*/);

PyObject * ros2_load_qt(PyObject */*self*/, PyObject */*args*/);

PyObject * ros2_list_plugins(PyObject */*self*/, PyObject */*args*/);

PyObject * ros2_start(PyObject */*self*/, PyObject */*args*/);

}
