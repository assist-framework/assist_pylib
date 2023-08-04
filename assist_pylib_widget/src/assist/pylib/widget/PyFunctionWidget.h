#pragma once

#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/model/DataNode.h>
#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/core/model/links/Params.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

namespace assist::python {



class PyFunctionWidget : public assist::visual::TWidgetData<DataPyFunction> {
public:

    typedef TWidgetData<DataPyFunction> Inherit;
    typedef Inherit::DATA DATA;

    PyFunctionWidget(typename DATA::WPtr p)
    : Inherit(p) {
        m_buf.resize(500);
    }

    void internal_draw(DATA * data, float /*width*/, float /*height*/) override {
        strncpy(m_buf.data(),data->getValue().getModule().c_str(),m_buf.size());
        if (ImGui::InputText("Module", m_buf.data(), m_buf.size(), ImGuiInputTextFlags_EnterReturnsTrue)) {
            data->beginEdit().setModule(m_buf.data());
            data->endEdit();
        }

        if (data->getValue().getModule().empty()) return;

        if (ImGui::BeginCombo("Function", data->getValue().getFunctionName().c_str())) {
            std::vector<assist::python::ModuleCommand> functions = assist::python::AssistPython::listPyCommands(data->getValue().getModule().c_str());
            for (unsigned n = 0; n < functions.size(); n++) {
                if (ImGui::Selectable(functions[n].toString(), functions[n].toString() == data->getValue().getFunctionName())) {
                    data->beginEdit().setFunction(functions[n].toString());
                    data->endEdit();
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

//        std::vector<assist::python::ModuleCommand> functions = assist::python::AssistPython::listPyCommands(d_module.getValue().c_str());
    }

private:
    unsigned m_item_current_idx_resolution;
    std::vector<char> m_buf;

};



class PyArgumentWidget : public assist::visual::TWidgetData<PyFunctionArgument> {
public:

    typedef TWidgetData<PyFunctionArgument> Inherit;
    typedef Inherit::DATA DATA;

    PyArgumentWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data,float /*width*/, float /*height*/) override {
        if (ImGui::BeginCombo("Add Input", " ")) {
            const core::factory::LinkFactory::EntryMap & map = core::factory::LinkFactory::getEntries();
            for (auto it=map.cbegin();it!=map.cend();it++) {
                for (auto it_template=it->second.cbegin();it_template!=it->second.cend();it_template++) {
                    std::string name = it_template->second._classname;
                    if (it_template->second._templateName.size())
                        name+=std::string("<") + it_template->second._templateName + std::string(">");

                    if (ImGui::Selectable(name.c_str(), false)) {
                        data->beginEdit().addType(name.c_str());
                        data->endEdit();
                    }
                }
            }

            ImGui::EndCombo();
        }


        for (unsigned n = 0; n < data->getValue().getTypes().size(); n++) {
            const std::string & type_i = data->getValue().getTypes()[n];
            if (ImGui::Button(type_i.c_str())) {
                data->beginEdit().delIndex(n);
                data->endEdit();
            }
        }
    }

};



}

