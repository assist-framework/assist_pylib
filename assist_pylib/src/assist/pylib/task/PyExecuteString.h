#pragma once

#include <assist/pylib/Ros2Python.h>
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
    , d_string(initLink(&d_string,"script","Script data")) {
        installTask({&d_signal }, std::bind(&PyExecuteString::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_string});
    }

    void execute() {
        assist::python::Ros2Python::executeCommand(d_string.getValue());
	}

};

}



