#pragma once

#include <ros2/flow/visual/WidgetData.h>
#include <ros2/flow/model/DataNode.h>
#include <ros2/python/data/DataScript.h>
#include <ros2/flow/model/Params.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

namespace ros2::python {



class DataScriptWidget : public ros2::flow::visual::WidgetData {
public:

	DataScriptWidget(flow::BaseDataContainer * p) : m_data(p) {}

    void draw(float width, float height) override
    {
		if( height > 0 )
		{
			float originalPosy = ImGui::GetCursorPosY();
			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFontSize())/2 - 3);

			ImGui::PushItemWidth(width);

			ImGui::InputText(" ","Script visualization available only in the left pane",48,ImGuiInputTextFlags_ReadOnly);
			ImGui::PopItemWidth();
			ImGui::SetCursorPosY(originalPosy);

			return;
		}

		flow::DataNode<DataScript>* data = dynamic_cast<flow::DataNode<DataScript> *>(m_data);
		if(data == NULL) return;

		int inputSize = std::max(500,(int) data->getValue().getScript().size()*2);
		inputChar = new char[inputSize];
		strcpy(inputChar,data->getValue().getScript().c_str());

		if(ImGui::InputTextMultiline(" ",inputChar,inputSize, ImVec2(width,-1)))
			data->beginEdit().setScript(std::string(inputChar));
	}

private:
	char* inputChar;
	flow::BaseDataContainer * m_data;

};



}

