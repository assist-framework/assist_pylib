#include <assist/pylib/task/PyScript.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyScriptClass = core::ObjectFactory::RegisterObject()
.add<PyScript>();

}
