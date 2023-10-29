#include <assist/pylib/imgui/PythonTerminal.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::pylib {

int PythonTerminakClass = visual::CustomGUIFactory::RegisterClass()
.add<PythonTerminal>("PyhtonTerminal");

}
