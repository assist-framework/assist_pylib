#include <ros2/python/components/PyFile.h>
#include <ros2/python/Ros2Python.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/AnimateEndEvent.h>

namespace ros2::python {

int PyFileClass = core::RegisterObject("Component to load a python file in the python interpretor")
.add<PyFile>();

}
