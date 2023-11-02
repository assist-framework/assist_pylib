#include <assist/core/ObjectFactory.h>
#include <assist/blender/BlenderObject.h>

namespace assist::blender {

int BlenderClass = core::RegisterObject("Blender")
.add_task<BlenderObject<std::vector<Vec3d>,std::vector<Vec3u> > >();

}
