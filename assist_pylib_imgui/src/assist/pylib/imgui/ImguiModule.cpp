#include <assist/pylib/imgui/ImguiModule.h>
#include <assist/visual/MainWindow.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>

namespace assist::python {

PyObject * PyModule_imgui::open_gui(PyObject */*self*/, PyObject * /*args*/) {
    auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImGuiMainWindow>("Assist blueprint", false, 25);
    if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

    assist::core::Context::getRootContext()->internalData().get_or_create<assist::visual::CustomGuiContext>()->setWindow(window_glfw);

    std::cout << "OPEN GUI..." << std::endl;
    return AssistPython::returnNone();
}


}
