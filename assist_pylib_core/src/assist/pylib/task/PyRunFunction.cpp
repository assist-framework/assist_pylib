#include <assist/pylib/task/PyRunFunction.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyRunFunctionClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add_task<PyRunFunction>();

}
