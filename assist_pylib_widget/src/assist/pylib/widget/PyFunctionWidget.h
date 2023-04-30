#pragma once

#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/model/DataNode.h>
#include <assist/pylib/data/DataPyFunction.h>
#include <assist/core/model/links/Params.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

namespace assist::python {



class PyFunctionWidget : public assist::visual::WidgetData {
public:

    PyFunctionWidget(core::BaseTDataContainer<DataPyFunction> * p)
    : m_data(p) {
        m_buf.resize(500);
    }

    void draw(float /*width*/, float /*height*/) override {
        strncpy(m_buf.data(),m_data->getValue().getModule().c_str(),m_buf.size());
        if (ImGui::InputText("Module", m_buf.data(), m_buf.size(), ImGuiInputTextFlags_EnterReturnsTrue)) {
            m_data->beginEdit().setModule(m_buf.data());
            m_data->endEdit();
        }

        if (ImGui::BeginCombo("Function", m_data->getValue().getFunctionName().c_str())) {
            std::vector<assist::python::ModuleCommand> functions = assist::python::Ros2Python::listPyCommands(m_data->getValue().getModule().c_str());
            for (unsigned n = 0; n < functions.size(); n++) {
                if (ImGui::Selectable(functions[n].toString(), functions[n].toString() == m_data->getValue().getFunctionName())) {
                    m_data->beginEdit().setFunction(functions[n]);
                    m_data->endEdit();
                }
            }

            ImGui::EndCombo();
        }




//        std::cout << "THERE IS " << functions.size() << " function found" << std::endl;
//        for (unsigned i=0;i<functions.size();i++) {

//            std::cout << "FUNCTION = " << functions[i].toString() << std::endl;
//            functions[i].execute();

//            PyRun_SimpleString("sys.stdout.flush()");
//            PyRun_SimpleString("sys.stderr.flush()");
//        }

//        std::vector<assist::python::ModuleCommand> functions = assist::python::Ros2Python::listPyCommands(d_module.getValue().c_str());
	}

private:
    core::BaseTDataContainer<DataPyFunction> * m_data;
    unsigned m_item_current_idx_resolution;
    std::vector<char> m_buf;

};



}

