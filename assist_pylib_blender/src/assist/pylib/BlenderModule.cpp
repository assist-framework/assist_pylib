#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderModule.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::python {

PyObject * PyModule_blender::get_backend(PyObject */*self*/, PyObject * /*args*/) {
    return AssistPython::makePyPtr(BlenderBackend::getBlenderBackend());
}

}
