#include <assist/pylib/imgui/ImguiModule.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>

namespace assist::python {

PyObject * PyModule_imgui::get_io(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(&ImGui::GetIO());
}

PyObject * PyModule_imgui::get_draw_data(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(ImGui::GetDrawData());
}

PyObject * PyModule_imgui::INDEX_SIZE(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePy<unsigned>(sizeof(ImDrawIdx));
}

PyObject * PyModule_imgui::VERTEX_SIZE(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePy<unsigned>(sizeof(ImDrawVert));
}

}
