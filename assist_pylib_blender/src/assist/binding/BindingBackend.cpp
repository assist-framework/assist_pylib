#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/core/helper/FileRepository.h>
#include <thread>

namespace assist::python {

using namespace blender;

int bind_backend = AssistPython::RegisterCommand()
.add<BlenderBackend>("display_size", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error the root context is not initialized");

    int width = io->DisplaySize[0];
    int height = io->DisplaySize[1];

    return Py_BuildValue("II",width,height);
})
.add<BlenderBackend>("set_display_size", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int,int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * width = pargs->template get<0>();
    int * height = pargs->template get<1>();

    io->DisplaySize[0] = *width;
    io->DisplaySize[1] = *height;

    return AssistPython::returnNone();
})
//.add<BlenderBackend>("display_fb_scale", "Get an object from the graph",
//[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
//    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
//    if (io == NULL) return AssistPython::returnError("Error the root context is not initialized");

//    int width = io->DisplayFramebufferScale[0];
//    int height = io->DisplayFramebufferScale[1];

//    return Py_BuildValue("II",width,height);
//})
.add<BlenderBackend>("set_font_global_scale", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<float>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    float * scale = pargs->template get<0>();

    io->FontGlobalScale = *scale;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_mouse_pos", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int,int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * x = pargs->template get<0>();
    int * y = pargs->template get<1>();

    io->MousePos[0] = *x;
    io->MousePos[1] = *y;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("mouse_left", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    bool * pressed = pargs->template get<0>();

    io->MouseDown[0] = *pressed;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("mouse_right", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    bool * pressed = pargs->template get<0>();

    io->MouseDown[1] = *pressed;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("mouse_middle", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    bool * pressed = pargs->template get<0>();

    io->MouseDown[2] = *pressed;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("mouse_wheel", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * wheel = pargs->template get<0>();

    io->MouseWheel = *wheel;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("setInputKey", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<int,bool>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    int * key = pargs->template get<0>();
    bool * pressed = pargs->template get<1>();

    io->keys[*key] = *pressed;

    return AssistPython::returnNone();
})
.add<BlenderBackend>("init", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * io = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (io == NULL) return AssistPython::returnError("Error io is not initialized");

    io->init();

    return AssistPython::returnNone();
})
.add<BlenderBackend>("draw_imgui", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * baskend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (baskend == NULL) return AssistPython::returnError("Error io is not initialized");

    baskend->update();

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_create_object_func", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    PyObject * func;
    if (!PyArg_ParseTuple(args, "O", &func)) return AssistPython::returnError("Cannot parse array");

    backend->set_create_object_func(func);

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_get_object_func", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    PyObject * func;
    if (!PyArg_ParseTuple(args, "O", &func)) return AssistPython::returnError("Cannot parse array");

    backend->set_get_object_func(func);

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_delete_object_func", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    PyObject * func;
    if (!PyArg_ParseTuple(args, "O", &func)) return AssistPython::returnError("Cannot parse array");

    backend->set_delete_object_func(func);

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_rename_object_func", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    PyObject * func;
    if (!PyArg_ParseTuple(args, "O", &func)) return AssistPython::returnError("Cannot parse array");

    backend->set_rename_object_func(func);

    return AssistPython::returnNone();
})
.add<BlenderBackend>("set_pos_to_blender_func", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    PyObject * func;
    if (!PyArg_ParseTuple(args, "O", &func)) return AssistPython::returnError("Cannot parse array");

    backend->set_pos_to_blender_func(func);

    return AssistPython::returnNone();
})
.add<BlenderBackend>("get_scene_path", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    return AssistPython::makePy<std::string>(core::helper::FileRepository::getScenePath());
})
.add<BlenderBackend>("load_scene", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    std::string * filename = pargs->template get<0>();

    if(filename->empty()) return AssistPython::returnNone();

    std::cout << "LOADING " << *filename << std::endl;
    if (assist::core::Context::getRootContext()->loadXML(*filename,false))
    {
        if (std::filesystem::exists(*filename + std::string(".view")))
        {
            if(! assist::core::Context::getRootContext()->loadView(*filename + std::string(".view")))
            {
                std::cerr << "View file not loaded" << std::endl;
            }
        }
        else
            std::cerr << "View file does not exist" << std::endl;
    } else {
        return AssistPython::returnError("FILE NOT LOADED");
    }

    return AssistPython::returnNone();
})
.add<BlenderBackend>("update_mesh", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    backend->update_mesh();

    return AssistPython::returnNone();
})

.add<BlenderBackend>("imgui_frequency", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    return AssistPython::makePy<float>(1.0 / backend->getFrequency(NULL));
})

.add<BlenderBackend>("blender_frequency", "Get an object from the graph",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    BlenderBackend * backend = AssistPython::reinterpret_self<BlenderBackend>(self);
    if (backend == NULL) return AssistPython::returnError("Error io is not initialized");

    return AssistPython::makePy<float>(0.05);
})
;

}
