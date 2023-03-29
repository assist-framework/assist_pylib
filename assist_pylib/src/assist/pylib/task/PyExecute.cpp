#include <assist/pylib/task/PyExecute.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyExecuteClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add<PyExecute>();

}
