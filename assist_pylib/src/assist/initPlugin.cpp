#include <assist/pylib/AssistPython.h>
//#include <ncurses.h>
//#include <stdio.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <dlfcn.h>

namespace assist::python {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    //solve the unlinked to dynamic lib of python
    dlopen("libpython3.10.so.1.0", RTLD_GLOBAL | RTLD_NOW );

	if (! Py_IsInitialized())
        AssistPythonModule::initModule();

	if (PyErr_Occurred()) {
		PyErr_PrintEx(0);
		PyErr_Clear(); // this will reset the error indicator so you can run Python code again
	}
}
}
