#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/data/DataScript.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>

namespace assist::python {

class PyExecute : public assist::core::TaskNode {
public:

    core::DataLinkInOut<core::DataRTScheduler> d_scheduler;
	core::DataLinkIn<DataScript> d_script;
	core::Params<bool> d_executeOnScriptChange;

	PyExecute()
    : d_scheduler(initLink(&d_scheduler,"scheduler","Script data"))
    , d_script(initLink(&d_script,"script","Script data"))
	, d_executeOnScriptChange(initParams(&d_executeOnScriptChange, true, "executeOnScriptChange","Execute when the script is changed"))
	{
        d_script.addOption(core::LinkOption::REQUIRED);
        if(!d_executeOnScriptChange.getValue())
			d_script.addOption(core::LinkOption::NO_CALLBACK);

		d_executeOnScriptChange.addCallback([=]{ d_script.setOption(core::LinkOption::REQUIRED | (core::LinkOption::NO_CALLBACK * !d_executeOnScriptChange.getValue()));});

    }

	virtual void execute()
	{
		d_script.getValue().execute();
	}
};

}



