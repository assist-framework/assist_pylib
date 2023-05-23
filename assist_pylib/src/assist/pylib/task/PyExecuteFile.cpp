#include <assist/pylib/task/PyExecuteFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyExecuteFileClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add_task<PyExecuteFile>();

}
