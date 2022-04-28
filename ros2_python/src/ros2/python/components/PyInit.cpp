#include <ros2/python/components/PyInit.h>
#include <ros2/python/Ros2Python.h>
#include <sofa/core/ObjectFactory.h>
#include <sofa/simulation/AnimateEndEvent.h>

namespace sofa::sofaterminal {

int PyInitClass = core::RegisterObject("PyInit")
.add<PyInit>();

}
