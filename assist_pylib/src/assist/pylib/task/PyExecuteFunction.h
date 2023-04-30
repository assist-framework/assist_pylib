#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/data/DataPyFunction.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::python {

class PyExecuteFunction : public assist::core::TaskNode {
public:

    Signal d_signal;
    DataLinkIn<DataPyFunction> d_function;

    PyExecuteFunction()
    : d_signal(initLink(&d_signal,"signal","Filename of the script"))
    , d_function(initLink(&d_function,"function","Link to funciton")) {
        installTask({ &d_signal }, std::bind(&PyExecuteFunction::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_function});
    }

    void execute ()	{
        d_function->getValue().getFunction().execute();
    }
};

}
