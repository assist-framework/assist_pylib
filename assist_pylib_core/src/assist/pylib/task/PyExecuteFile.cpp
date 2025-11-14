#include <assist/pylib/task/PyExecuteFile.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

int PyExecuteFileClass = assist::core::RegisterObject()
.add_task<PyExecuteFile>("PyExecuteFile executes a Python script whenever the filename parameter is updated. "
                         "The node reads the specified file and runs its content using the embedded "
                         "AssistPython interpreter. This allows integrating external Python scripts directly "
                         "into an Assist workflow.");

}
