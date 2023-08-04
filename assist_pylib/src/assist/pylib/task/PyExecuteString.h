#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::python {

class PyExecuteString : public assist::core::TaskNode {
public:

    core::Signal d_signal;
    core::DataLinkIn<std::string> d_string;

    PyExecuteString()
    : d_signal(initLink(&d_signal,"signal","Signal To trigger"))
    , d_string(initLink(&d_string,"script","Script data"))
	{
        installTask("Output update",std::bind(&PyExecuteString::execute,this,std::placeholders::_1))
        .addRequirements<core::TaskRequirement_Connected>({&d_string})
        .addInputs<core::TaskInput_OnModification>({&d_signal})
        .addInputs<core::TaskInput_OnTaskValidation >();
    }

    void execute(core::TaskEvent*) {
        assist::python::AssistPython::executeCommand(d_string.getValue());
	}

};

}



