#include <assist/pylib/AssistPython.h>


namespace assist::pylib {

static void initPlugin(void);
static const bool initPluginOnLoad = []() {
    initPlugin();
    return true;
}();
static void initPlugin(void) {
    AssistPythonModule::initModule();
}

}
