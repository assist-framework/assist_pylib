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
    float FontGlobalScale;
    int AreaSize[2];
    int AreaPos[2];
    bool keys[ImGuiKey_COUNT];

    bool capture_mouse;
    float frequency_handler_update;
    float frequency_blender_update;
};

class BlenderBackend : public visual::WindowBackend {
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
        m_blender_io.FontGlobalScale = 1.0;
        m_blender_io.AreaSize[0] = 800;
        m_blender_io.AreaSize[1] = 600;
        m_blender_io.AreaPos[0] = 0;
        m_blender_io.AreaPos[1] = 0;

        for (unsigned i=0;i<ImGuiKey_COUNT;i++) m_blender_io.keys[i] = 0;

        m_blender_io.frequency_handler_update = 25;
        m_blender_io.frequency_blender_update = 25;
    }

    std::pair<int,int> getWindowPos(visual::MainWindow * ) override { return std::pair<int,int>(0,0); }

    std::pair<int,int> getWindowSize(visual::MainWindow * ) override { return std::pair<int,int>(m_blender_io.AreaSize[0],m_blender_io.AreaSize[1]); }

    std::string getWindowName(visual::MainWindow * ) override { return std::string("Blender"); }

    double getFrequency(visual::MainWindow * ) override { return m_blender_io.frequency_handler_update; }

    void setWindowPos(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowSize(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowName(visual::MainWindow * , const std::string & ) override {}

    void setFrequency(visual::MainWindow * , double f) override { m_blender_io.frequency_handler_update = f; }

    bool createWindow(const char * name, visual::MainWindow * mw,double f) override;

    visual::MainWindow * getWindow(visual::BaseCustomGUI * mw) override;

    void del_custom_gui_from_windows(visual::BaseCustomGUI * mw) override;

    void setWindow(visual::BaseCustomGUI * gui, visual::MainWindow * mw) override;

    void setWindow(visual::BaseCustomGUI * gui, const std::string & name) override;

    void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) override;

    void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override;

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
        getBlenderBackend()->m_handler.push_back(BlenderHandler::SPtr(new H()));
        return getBlenderBackend()->m_handler.size();
    }

    PyObject * getBpy() { return m_bpy; }

private:


    void pollEvents();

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
