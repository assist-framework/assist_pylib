#include <assist/pylib/task/PyFile.h>
#include <assist/pylib/Ros2Python.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

int PyFileClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add<PyFile>();

}
