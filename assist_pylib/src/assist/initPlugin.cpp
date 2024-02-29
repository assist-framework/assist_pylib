#include <assist/pylib/AssistPython.h>


namespace assist::pylib {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    AssistPythonModule::initModule();
}

}
