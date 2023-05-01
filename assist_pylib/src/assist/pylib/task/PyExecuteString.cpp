#include <assist/pylib/task/PyExecuteString.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyExecuteStringClass = assist::core::RegisterObject("Simple component embedding a DataTerminal. All commands are redirected to python interpretor")
.add_task<PyExecuteString>();

}
