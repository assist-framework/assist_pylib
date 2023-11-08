#include <assist/pylib/AssistPython.h>
//#include <ncurses.h>
//#include <stdio.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>


namespace assist::python {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AssistPython::init();
}
}
