#pragma once

#include <assist/pylib/AssistPython.h>

namespace assist::blender {

struct BlenderMenuFunction {
    BlenderMenuFunction(const std::string & t,const std::string & f)
    : menu_text(t)
    , menu_function(f) {}

    std::string menu_text;
    std::string menu_function;
};

class BlenderHandler {
public:

    typedef std::shared_ptr<BlenderHandler> SPtr;

    virtual void update_handler(PyObject * bpy) = 0;

    virtual void get_menu_functions(std::vector<BlenderMenuFunction> & menu) = 0;

    virtual void init(PyObject * bpy) = 0;

    virtual void stop(PyObject * bpy) = 0;

};

}
