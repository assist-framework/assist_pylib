#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::pylib {

class PyExecuteFile : public assist::core::TaskNode {
public:

//    core::Signal d_signal;
    core::DataLinkIn<core::TextFile> d_file;


    PyExecuteFile()
    :d_file(initLink(&d_file,"file","Python File"))
	{
        installTask("Output update", std::bind(&PyExecuteFile::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_file}))
        .addInputs(core::TaskInput_OnModification::create({&d_file}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;
    }

    void execute(core::TaskEvent* ) {
        assist::pylib::AssistPython::executeCommand(d_file.getValue().getText());
	}

};

}



