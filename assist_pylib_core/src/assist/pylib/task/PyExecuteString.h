#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::pylib {

class PyExecuteString : public assist::core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_signal;
    Params<std::string> d_string;

    PyExecuteString()
    : d_signal(initSignal(&d_signal,"signal","Signal To trigger"))
    , d_string(initParams(&d_string,"script","Script data"))
	{
        installTask("Output update",std::bind(&PyExecuteString::execute,this,std::placeholders::_1))
        .addInputs(core::TaskInput_OnSignal::create({&d_signal}))
        ;
    }

    void execute(core::TaskEvent*) {
        assist::pylib::AssistPython::executeCommand(d_string.getValue());
	}

};

}



