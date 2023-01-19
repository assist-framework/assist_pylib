#pragma once

#include <ros2/python/Ros2Python.h>
#include <ros2/python/data/DataScript.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/components/RTScheduler.h>
//#include <ros2/flow/data/DataCallback.h>

namespace ros2::python {

class PyExecute : public ros2::flow::TaskNode {
public:

    flow::DataLinkInOut<flow::DataRTScheduler> d_scheduler;
	flow::DataLinkIn<DataScript> d_script;
	flow::Params<bool> d_executeOnScriptChange;

	PyExecute()
    : d_scheduler(initLink(&d_scheduler,"scheduler","Script data"))
    , d_script(initLink(&d_script,"script","Script data"))
	, d_executeOnScriptChange(initParams(&d_executeOnScriptChange, true, "executeOnScriptChange","Execute when the script is changed"))
	{
        d_script.addOption(flow::LinkOption::REQUIRED);
        if(!d_executeOnScriptChange.getValue())
			d_script.addOption(flow::LinkOption::NO_CALLBACK);

		d_executeOnScriptChange.addCallback([=]{ d_script.setOption(flow::LinkOption::REQUIRED | (flow::LinkOption::NO_CALLBACK * !d_executeOnScriptChange.getValue()));});

    }

	virtual void execute()
	{
		d_script.getValue().execute();
	}
};

}



