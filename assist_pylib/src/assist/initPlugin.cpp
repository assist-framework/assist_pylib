#include <assist/pylib/Ros2Python.h>
//#include <ncurses.h>
//#include <stdio.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>

namespace assist::python {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
	if (! Py_IsInitialized())
		Ros2PythonModule::initModule();

	if (PyErr_Occurred()) {
		PyErr_PrintEx(0);
		PyErr_Clear(); // this will reset the error indicator so you can run Python code again
	}
}
}
