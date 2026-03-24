#include <assist/pylib/task/PyExecuteFunction.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyExecuteFunctionClass = core::RegisterObject()
.add_task<PyExecuteFunction>();

}
