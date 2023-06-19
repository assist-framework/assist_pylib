#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/TextFile.h>
namespace assist::python {

class PyExecuteFile : public assist::core::TaskNode {
public:

//    core::Signal d_signal;
    core::DataLinkIn<core::TextFile> d_file;


    PyExecuteFile()
    :d_file(initLink(&d_file,"file","Python File"))
	{
		installTask(std::bind(&PyExecuteFile::execute,this),"Output update")
				.addRequirements<core::TaskRequirement_Connected>({&d_file})
				.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_file})
				.addInputs<core::TaskInput_OnTaskInvalidation>();
    }

    void execute() {        
        assist::python::Ros2Python::executeCommand(d_file.getValue().getText());
	}

};

}



