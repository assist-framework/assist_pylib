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

    core::Signal d_signal;
	core::DataLinkIn<DataScript> d_script;

	PyExecute()
    : d_signal(initLink(&d_signal,"signal","Signal To trigger"))
    , d_script(initLink(&d_script,"script","Script data")) {
        installTask({&d_signal }, std::bind(&PyExecute::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_script});
    }

    virtual void execute() {
        std::cout << "==============" << std::endl;
        assist::python::Ros2Python::executeCommand(d_script.getValue().getScript());
        assist::python::Ros2Python::listPyCommands();
	}

};

}



