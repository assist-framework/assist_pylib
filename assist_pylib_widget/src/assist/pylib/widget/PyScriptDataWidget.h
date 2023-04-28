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

    void draw(float width, float height) override
    {
//		if( height > 0 )
//		{
//			float originalPosy = ImGui::GetCursorPosY();
//			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFontSize())/2 - 3);

//			ImGui::PushItemWidth(width);

//            ImGui::InputText(" ","Script visualization available only in the left pane",48,ImGuiInputTextFlags_ReadOnly);
//			ImGui::PopItemWidth();
//			ImGui::SetCursorPosY(originalPosy);

//			return;
//		}

//		core::DataNode<DataScript>* data = dynamic_cast<core::DataNode<DataScript> *>(m_data);
//		if(data == NULL) return;

        int inputSize = std::max(500,(int) m_data->getValue().getScript().size()*2);
		inputChar = new char[inputSize];
        strcpy(inputChar,m_data->getValue().getScript().c_str());

		if(ImGui::InputTextMultiline(" ",inputChar,inputSize, ImVec2(width,-1)))
            m_data->beginEdit().setScript(std::string(inputChar));
	}

private:
	char* inputChar;
    core::BaseTDataContainer<DataScript> * m_data;

};



}

