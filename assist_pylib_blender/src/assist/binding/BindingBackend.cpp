#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/core/helper/FileRepository.h>
#include <thread>

namespace assist::python {

using namespace blender;

int bind_backend = AssistPython::RegisterCommand()
.add<BlenderBackend>("redraw_console", "Get an object from the graph",
[] (PyObject * /*self*/, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    double freq_to_redraw = BlenderBackend::getBlenderBackend()->redraw_console();
    return python::AssistPython::makePy<float>(freq_to_redraw);
})
.add<BlenderBackend>("redraw_blender", "Get an object from the graph",
[] (PyObject * /*self*/, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    double freq_to_redraw = BlenderBackend::getBlenderBackend()->redraw_blender();
    return python::AssistPython::makePy<float>(freq_to_redraw);
})
.add<BlenderBackend>("redraw_assist", "Get an object from the graph",
[] (PyObject * /*self*/, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend::getBlenderBackend()->redraw_assist();
    return python::AssistPython::returnNone();
})
;

}
