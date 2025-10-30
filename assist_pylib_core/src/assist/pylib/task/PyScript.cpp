#include <assist/pylib/task/PyScript.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyScriptClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add_task<PyScript>();

}
