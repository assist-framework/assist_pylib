#include <assist/pylib/task/PyExecuteFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyExecuteFileClass = assist::core::ObjectFactory::RegisterObject()
.add<PyExecuteFile>();

}
