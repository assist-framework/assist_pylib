#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::blender {

class BlenderHandler {
public:

    typedef std::shared_ptr<BlenderHandler> SPtr;

    virtual void update_handler(PyObject * bpy) = 0;

    virtual void init(PyObject * bpy) = 0;

    virtual void stop(PyObject * bpy) = 0;

};

}
