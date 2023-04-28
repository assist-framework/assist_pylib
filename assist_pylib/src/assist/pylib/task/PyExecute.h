#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/data/DataScript.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>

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

        m_task =  installTask({&d_scheduler }, std::bind(&PyExecute::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_script});

        if(d_executeOnScriptChange.getValue())
            m_task.registerInput(&d_script);

		d_executeOnScriptChange.addCallback([&]
        {
            if(d_executeOnScriptChange.getValue())
                m_task.registerInput(&d_script);
            else
                m_task.unregisterInput(&d_script);
        });

    }

    virtual void execute() {
        std::cout << "==============" << std::endl;
        assist::python::Ros2Python::executeCommand(d_script.getValue().getScript());
        assist::python::Ros2Python::listPyCommands();
	}

    core::TaskNode::LocalTask::SPtr m_task;

};

}



