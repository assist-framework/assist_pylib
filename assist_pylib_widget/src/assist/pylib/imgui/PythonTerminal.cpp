#include <assist/pylib/imgui/PythonTerminal.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>

namespace assist::pylib {

int PythonTerminakClass = visual::CustomGUIFactory::RegisterClass()
.add<PythonTerminal>("PyhtonTerminal");

}
