#include <ros2/python/Ros2Python.h>
//#include <ncurses.h>
//#include <stdio.h>

#include <ros2/flow/helper/Scheduler.h>
#include <ros2/flow/helper/PluginRepository.h>

namespace ros2::python {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    ros2::flow::helper::PluginRepository::registerPlugin("ros2_python");

    if (! Py_IsInitialized())
        Ros2PythonModule::initModule();

    if (PyErr_Occurred()) {
        PyErr_PrintEx(0);
        PyErr_Clear(); // this will reset the error indicator so you can run Python code again
    }

}

}
