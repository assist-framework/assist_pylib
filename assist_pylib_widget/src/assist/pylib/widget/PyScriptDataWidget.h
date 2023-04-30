#pragma once

#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/model/DataNode.h>
#include <assist/pylib/data/DataScript.h>
#include <assist/core/model/links/Params.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

namespace assist::python {



class DataScriptWidget : public assist::visual::WidgetData {
public:

    DataScriptWidget(core::BaseTDataContainer<DataScript> * p)
    : m_data(p) {}

    void draw(float width, float height) override {
        if(ImGui::InputTextMultiline(" ",(char*) m_data->getValue().getScript().c_str(),m_data->getValue().getScript().size(), ImVec2(width,height), ImGuiInputTextFlags_ReadOnly))
            m_data->beginEdit().setScript(m_data->getValue().getScript().c_str());
	}

private:
    core::BaseTDataContainer<DataScript> * m_data;

};



}

