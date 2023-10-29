#include <assist/pylib/imgui/ImguiModule.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>

namespace assist::python {

//PyObject * PyModule_imgui::open_gui(PyObject */*self*/, PyObject * /*args*/) {

//    assist::core::helper::Scheduler::executeLater([]() {
//        auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImGuiMainWindow>("Assist blueprint", false, 25);
//        if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

//        assist::core::Context::getRootContext()->internalData().get_or_create<assist::visual::CustomGuiContext>()->setWindow(window_glfw);

//        std::cout << "OPEN GUI..." << std::endl;
//    });

//    return AssistPython::returnNone();
//}


}
