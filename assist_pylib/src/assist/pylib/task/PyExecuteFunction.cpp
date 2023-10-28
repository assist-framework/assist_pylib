#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyExecuteFunctionClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add_task<PyExecuteFunction>();

}
