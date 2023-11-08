#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>
#include <thread>

namespace assist::blender {

class BaseBlenderObject;

class BlenderBackend : public visual::WindowBackend {
public:

    BlenderBackend()
    : m_bpy(NULL)
    , m_area(NULL)
    , m_timer_imgui(NULL)
    , m_timer_blender(NULL)
    , m_sync(0)
    {
        if (visual::MainWindow::getBackend()==NULL) {
            visual::MainWindow::setBackend(this);
        } else {
            std::cerr << "Error another backend is already activated " << std::endl;
        }

        MousePos[0] = 0;
        MousePos[1] = 0;
        MouseDown[0] = false;
        MouseDown[1] = false;
        MouseDown[2] = false;
        MouseWheel = 0;
        FontGlobalScale = 1.0;
        AreaSize[0] = 800;
        AreaSize[1] = 600;
        AreaPos[0] = 0;
        AreaPos[1] = 0;
        frequency_update = 25;
        for (unsigned i=0;i<ImGuiKey_COUNT;i++) keys[i] = 0;
    }

    std::pair<int,int> getWindowPos(visual::MainWindow * ) override { return std::pair<int,int>(0,0); }

    std::pair<int,int> getWindowSize(visual::MainWindow * ) override { return std::pair<int,int>(AreaSize[0],AreaSize[1]); }

    std::string getWindowName(visual::MainWindow * ) override { return std::string("Blender"); }

    double getFrequency(visual::MainWindow * ) override { return frequency_update; }

    void setWindowPos(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowSize(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowName(visual::MainWindow * , const std::string & ) override {}

    void setFrequency(visual::MainWindow * , double f) override { frequency_update = f; }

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

    double redraw_console();

    double redraw_blender();

    void redraw_assist();

    void draw_menu(PyObject *menu);

    bool blender_modal(PyObject * args);

    void stop();

    void add_menu(const std::string & name,python::PyWrapper::Function f);

private:
    float frequency_update;

    void pollEvents();

    PyObject * m_bpy;
    PyObject * m_area;
    PyObject * m_timer_imgui;
    PyObject * m_timer_blender;
    PyObject * m_handler_blender;
    PyObject * m_handler_param;

    int MouseWheel;
    bool MouseDown[3];
    int MousePos[2];
    float FontGlobalScale;
    int AreaSize[2];
    int AreaPos[2];
    bool keys[ImGuiKey_COUNT];

    std::atomic<int> m_sync;

    std::set<BaseBlenderObject *> m_to_create_blender;
    std::set<PyObject *> m_to_delete_blender;
    std::set<BaseBlenderObject *> m_blender_listening;

    void load_scene(const std::string & filename);

    void update_assist_view();

    void internal_create_objects(BaseBlenderObject * blender_obj);

    void internal_delete_objects(PyObject * blender_obj);

    std::vector<std::string> m_function_menu;

    std::thread * m_thread;
};

}
