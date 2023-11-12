#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>
#include <thread>
#include <assist/blender/BlenderHandler.h>

namespace assist::blender {

class BaseBlenderObject;

struct BlenderIO {
    int MouseWheel;
    bool MouseDown[3];
    int MousePos[2];
    bool keys[ImGuiKey_COUNT];

    std::string capture_mouse;
    float frequency_handler_update;
    float frequency_blender_update;
};

class BlenderBackend {
public:

    BlenderBackend()
    : m_bpy(NULL)
    , m_timer_blender(NULL)
    {
        m_blender_io.MousePos[0] = 0;
        m_blender_io.MousePos[1] = 0;
        m_blender_io.MouseDown[0] = false;
        m_blender_io.MouseDown[1] = false;
        m_blender_io.MouseDown[2] = false;
        m_blender_io.MouseWheel = 0;

        for (unsigned i=0;i<ImGuiKey_COUNT;i++) m_blender_io.keys[i] = 0;

        m_blender_io.frequency_handler_update = 25;
        m_blender_io.frequency_blender_update = 25;
    }

    void getMainWindows(std::vector<visual::MainWindow *> & mw);

    void update_mesh();

    const std::set<visual::BaseCustomGUI*> & getCustomGui(visual::MainWindow * );

    static BlenderBackend * getBlenderBackend();

    void init_blender(PyObject * obj);

    void create_blender_object(BaseBlenderObject * ); // this function will be processed whennblender is active

    void delete_blender_object(BaseBlenderObject * ); // this function will be processed whennblender is active

    double redraw_handlers();

    double redraw_blender();

    void draw_menu(PyObject *menu);

    bool blender_modal(PyObject * args);

    void stop();

    BlenderIO & getIO() { return m_blender_io; }

    template<class H>
    static inline int register_handler() {
        BlenderHandler::SPtr handler(new H());
        handler->init(getBlenderBackend()->m_bpy);
        getBlenderBackend()->m_handler.push_back(handler);
        return getBlenderBackend()->m_handler.size();
    }

    PyObject * getBpy() { return m_bpy; }

    class AssistBlenderMenu {};

    static inline void add_menu(const char * command, python::PyWrapper::Function f) {
        python::AssistPython::RegisterCommand()
        .add<AssistBlenderMenu>(command, "Menu called in blender",f);
    }

    void load_scene(const std::string & filename);

private:

    PyObject * m_bpy;
    PyObject * m_timer_handler;
    PyObject * m_timer_blender;

    std::set<BaseBlenderObject *> m_to_create_blender;
    std::set<PyObject *> m_to_delete_blender;
    std::set<BaseBlenderObject *> m_blender_listening;

    void internal_create_objects(BaseBlenderObject * blender_obj);

    void internal_delete_objects(PyObject * blender_obj);

    BlenderIO m_blender_io;
    std::vector<BlenderHandler::SPtr> m_handler;

    std::thread * m_thread;
};

}
