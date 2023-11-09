#pragma once

#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/vector.h>
#include <assist/pylib/AssistPython.h>
#include <assist/pylib/BlenderBackend.h>
#include <assist/blender/BlenderHandler.h>

namespace assist::blender {

#define BLENDER_AREA_Y 25

class BlenderImguiHandler : public BlenderHandler {
public:

    BlenderImguiHandler()
    : m_area(NULL)
    , m_handler_blender(NULL)
    , m_handler_param(NULL)
    , m_window(NULL)
    , m_sync(0)
    {}


    virtual void update_handler(PyObject * bpy) override {
        BlenderIO & m_blender_io = BlenderBackend::getBlenderBackend()->getIO();
        m_blender_io.capture_mouse = m_blender_io.MousePos[0]>0 &&
                                     m_blender_io.MousePos[0]<m_blender_io.AreaPos[0]+m_blender_io.AreaSize[0] &&
                                     m_blender_io.MousePos[1]>0 &&
                                     m_blender_io.MousePos[1]<m_blender_io.AreaSize[1];

        PyObject * context = PyObject_GetAttrString(bpy, "context");
        PyObject * screen = PyObject_GetAttrString(context, "screen");
        PyObject * areas = PyObject_GetAttrString(screen, "areas");

        PyObject * iter = PyObject_GetIter(areas);

        Py_XDECREF(context);
        Py_XDECREF(screen);
        Py_XDECREF(areas);

        while (PyObject * area = PyIter_Next(iter)) {
            if (area == NULL) continue;

            PyObject * pytype = PyObject_GetAttrString(area, "type");

            std::string type;
            python::AssistPythonType::getPy<std::string>(type,pytype);
            Py_XDECREF(pytype);

            if (type == std::string("CONSOLE")) {
                m_area = area;

                PyObject * res = PyObject_CallMethod(area, "tag_redraw", NULL);
                Py_XDECREF(res);

                Py_XDECREF(iter);
                return;
            }

            Py_XDECREF(area);
        }

    //    std::cout << "CONSOLE NOT VISIBLE" << std::endl;

        //No area console visible
        Py_XDECREF(iter);
        if (m_area) Py_XDECREF(m_area);
        m_area = NULL;
    }

    void get_menu_functions(std::vector<BlenderMenuFunction> & ) override {}

    void init(PyObject * bpy) override {
        m_window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("Blender", 25);
        if (m_window==NULL) std::cerr << "Cannot create blender window" << std::endl;

        BlenderBackend::getBlenderBackend()->setMenu<assist::visual::MainMenuBar>();

        python::AssistPython::RegisterCommand()
        .add<BlenderImguiHandler>("redraw_assist", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            BlenderImguiHandler * handler_imgui = python::AssistPython::reinterpret_self<BlenderImguiHandler>(self);
            handler_imgui->redraw_assist();
            return python::AssistPython::returnNone();
        });

        PyObject * bpy_context = PyObject_GetAttrString(bpy, "context");
        PyObject * bpy_context_scene = PyObject_GetAttrString(bpy_context, "scene");
        PyObject * bpy_context_scene_collection = PyObject_GetAttrString(bpy_context_scene, "collection");

        PyObject * bpy_types = PyObject_GetAttrString(bpy, "types");
        PyObject * bpy_types_SpaceConsole = PyObject_GetAttrString(bpy_types, "SpaceConsole");

        PyObject * stored_in_blender = PyObject_CallMethod(bpy_context_scene_collection, "get", "s", "Assist_scene");
        if (stored_in_blender != Py_None) {
            PyObject * bpy_data = PyObject_GetAttrString(bpy, "data");
            PyObject * bpy_data_filepath = PyObject_GetAttrString(bpy_data, "filepath");

            std::string file_scene_path;
            python::AssistPythonType::getPy<std::string>(file_scene_path,stored_in_blender);

            std::string file_blender_path;
            python::AssistPythonType::getPy<std::string>(file_blender_path,bpy_data_filepath);
            file_blender_path = core::helper::FileRepository::getParentDirectory(file_blender_path);

            if (file_blender_path.empty()) load_scene(file_scene_path);
            else load_scene(file_blender_path+"/"+file_scene_path);


            Py_XDECREF(stored_in_blender);
            Py_XDECREF(bpy_data);
            Py_XDECREF(bpy_data_filepath);
        }

        m_this_handler = python::AssistPython::makePyPtr(this);
        PyObject * redraw_assist_func = PyObject_GetAttrString(m_this_handler, "redraw_assist");
        Py_INCREF(m_this_handler);

        m_handler_param = PyTuple_New(0);
        Py_INCREF(m_handler_param);

        m_handler_blender = PyObject_CallMethod(bpy_types_SpaceConsole, "draw_handler_add", "OOss", redraw_assist_func, m_handler_param, "WINDOW", "POST_PIXEL");
        Py_INCREF(m_handler_blender);

        Py_XDECREF(bpy_context);
        Py_XDECREF(bpy_context_scene);
        Py_XDECREF(bpy_context_scene_collection);

        Py_XDECREF(bpy_types);
        Py_XDECREF(bpy_types_SpaceConsole);

        Py_XDECREF(redraw_assist_func);
    }

    void stop(PyObject * bpy) override {
        PyObject * bpy_types = PyObject_GetAttrString(bpy, "types");
        PyObject * bpy_types_SpaceConsole = PyObject_GetAttrString(bpy_types, "SpaceConsole");

        PyObject_CallMethod(bpy_types_SpaceConsole, "draw_handler_remove", "Os", m_handler_blender,"WINDOW");

        Py_XDECREF(bpy_types);
        Py_XDECREF(bpy_types_SpaceConsole);

        Py_XDECREF(m_handler_blender);
        m_handler_blender = NULL;

        Py_XDECREF(m_this_handler);
        m_this_handler = NULL;

        if (m_area) {
            Py_XDECREF(m_area);
            m_area = NULL;
        }
    }

    void redraw_assist() {
        if (m_area == NULL) return;

        PyObject * context = PyObject_GetAttrString(BlenderBackend::getBlenderBackend()->getBpy(), "context");
        PyObject * preferences = PyObject_GetAttrString(context, "preferences");
        PyObject * view = PyObject_GetAttrString(preferences, "view");

        PyObject * ui_scale = PyObject_GetAttrString(view, "ui_scale");
        PyObject * width = PyObject_GetAttrString(m_area, "width");
        PyObject * height = PyObject_GetAttrString(m_area, "height");
        PyObject * area_x = PyObject_GetAttrString(m_area, "x");
        PyObject * area_y = PyObject_GetAttrString(m_area, "y");

        python::AssistPythonType::getPy<int>(BlenderBackend::getBlenderBackend()->getIO().AreaSize[0],width);
        python::AssistPythonType::getPy<int>(BlenderBackend::getBlenderBackend()->getIO().AreaSize[1],height);
        python::AssistPythonType::getPy<int>(BlenderBackend::getBlenderBackend()->getIO().AreaPos[0],area_x);
        python::AssistPythonType::getPy<int>(BlenderBackend::getBlenderBackend()->getIO().AreaPos[1],area_y);
        python::AssistPythonType::getPy<float>(BlenderBackend::getBlenderBackend()->getIO().FontGlobalScale,ui_scale);

        BlenderBackend::getBlenderBackend()->getIO().AreaSize[1]-=BLENDER_AREA_Y;

        update_assist_view();

        if (! core::helper::FileRepository::getScenePath().empty()) {

            PyObject * bpy_data = PyObject_GetAttrString(BlenderBackend::getBlenderBackend()->getBpy(), "data");
            PyObject * bpy_data_filepath = PyObject_GetAttrString(bpy_data, "filepath");

            PyObject * bpy_context_scene = PyObject_GetAttrString(context, "scene");
            PyObject * bpy_context_scene_collection = PyObject_GetAttrString(bpy_context_scene, "collection");

            std::string blender_filename;
            python::AssistPythonType::getPy<std::string>(blender_filename,bpy_data_filepath);
            blender_filename = core::helper::FileRepository::getParentDirectory(blender_filename);
            std::string relative_path_filename = core::helper::FileRepository::getRelativePath(core::helper::FileRepository::getScenePath(),blender_filename);

            PyObject * pyscene;
            if (relative_path_filename.empty()) pyscene=python::AssistPython::makePy<std::string>(core::helper::FileRepository::getScenePath());
            else pyscene=python::AssistPython::makePy<std::string>(relative_path_filename);

            PyObject * pykey = python::AssistPython::makePy<std::string>("Assist_scene");

            PyObject_SetItem(bpy_context_scene_collection,pykey,pyscene);

            Py_XDECREF(bpy_data);
            Py_XDECREF(bpy_data_filepath);
            Py_XDECREF(pykey);
            Py_XDECREF(pyscene);
            Py_XDECREF(bpy_context_scene);
            Py_XDECREF(bpy_context_scene_collection);
        }


        Py_XDECREF(context);
        Py_XDECREF(preferences);
        Py_XDECREF(view);

        Py_XDECREF(ui_scale);
        Py_XDECREF(width);
        Py_XDECREF(height);
        Py_XDECREF(area_x);
        Py_XDECREF(area_y);


    //    bpy.context.scene.collection["Assist_scene"] = backend.get_scene_path()
    }

    void load_scene(const std::string & filename) {
        std::cout << "LOADING " << filename << std::endl;
        if (assist::core::Context::getRootContext()->loadXML(filename,false))
        {
            if (std::filesystem::exists(filename + std::string(".view")))
            {
                if(! assist::core::Context::getRootContext()->loadView(filename + std::string(".view")))
                {
                    std::cerr << "View file not loaded" << std::endl;
                }
            }
            else
                std::cerr << "View file does not exist" << std::endl;
        } else {
            std::cerr << "FILE " << filename << " NOT LOADED" << std::endl;
        }
    }

    void update_assist_view() {
        double clear_color[4] = {0, 0, 0, 1.00f};
        glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
        glClear(GL_COLOR_BUFFER_BIT);

        m_window->setContext();

        pollEvents();

        m_sync = 1;

        if (core::helper::Scheduler::isRunning()) {
            core::helper::Scheduler::executeLater([this](){
                m_sync = 2;
                while (m_sync) ;
            });
            while (m_sync==1) ;
        }

        m_window->draw(BlenderBackend::getBlenderBackend()->getMenu());

        m_sync = 0;
    }

    void pollEvents() {

    //    ImGui::SetWindowFocus();
    //    ImGui::SetWindowSize(ImVec2(DisplaySize[0],DisplaySize[1]));

        ImGuiIO& io = ImGui::GetIO();
        BlenderIO & m_blender_io = BlenderBackend::getBlenderBackend()->getIO();

        io.MouseWheel = m_blender_io.MouseWheel;
        m_blender_io.MouseWheel = 0;

    //    io.MouseDown[0] = MouseDown[0];
    //    io.MouseDown[1] = MouseDown[1];
    //    io.MouseDown[2] = MouseDown[2];

        io.AddMouseButtonEvent(0,m_blender_io.MouseDown[0]);
        io.AddMouseButtonEvent(1,m_blender_io.MouseDown[1]);
        io.AddMouseButtonEvent(2,m_blender_io.MouseDown[2]);

    //    std::cout << MouseDown[0] << " " << MouseDown[1] << std::endl;

        io.MousePos[0] = m_blender_io.MousePos[0];
        io.MousePos[1] = m_blender_io.MousePos[1];

        io.FontGlobalScale = m_blender_io.FontGlobalScale;

        io.DisplaySize[0] = m_blender_io.AreaSize[0];
        io.DisplaySize[1] = m_blender_io.AreaSize[1];

        for (unsigned i=0;i<ImGuiKey_Tab;i++) {
            if (m_blender_io.keys[i]) io.AddInputCharacter(i);
            m_blender_io.keys[i] = 0;
        }

        for (unsigned i=ImGuiKey_Tab;i<ImGuiKey_COUNT;i++) {
            if (ImGui::IsAliasKey((ImGuiKey) i)) continue;
            io.AddKeyEvent((ImGuiKey) i, m_blender_io.keys[i]);
        }

    }


private:
    PyObject * m_area;

    PyObject * m_handler_blender;
    PyObject * m_handler_param;
    PyObject * m_this_handler;
    visual::MainWindow* m_window;

    std::atomic<int> m_sync;
};

}
