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
    : m_create_object_func(NULL)
    , m_get_object_func(NULL)
    , m_delete_object_func(NULL)
    , m_rename_object_func(NULL)
    , m_pos_to_blender_func(NULL)
    {
        if (visual::MainWindow::getBackend()==NULL) {
            visual::MainWindow::setBackend(this);

            new std::thread([=]() {
                assist::core::helper::Scheduler::start();
            });
        }

        MousePos[0] = 0;
        MousePos[1] = 0;
        MouseDown[0] = false;
        MouseDown[1] = false;
        MouseDown[2] = false;
        MouseWheel = 0;
        FontGlobalScale = 1.0;
        DisplaySize[0] = 800;
        DisplaySize[1] = 600;
        frequency_update = 25;
        for (unsigned i=0;i<ImGuiKey_COUNT;i++) keys[i] = 0;
    }

    std::pair<int,int> getWindowPos(visual::MainWindow * ) override { return std::pair<int,int>(0,0); }

    std::pair<int,int> getWindowSize(visual::MainWindow * ) override { return std::pair<int,int>(DisplaySize[0],DisplaySize[1]); }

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

    void init();

    void update();

    void set_create_object_func(PyObject * f) { m_create_object_func = f; }

    void set_get_object_func(PyObject * f) { m_get_object_func = f; }

    void set_delete_object_func(PyObject * f) { m_delete_object_func = f; }

    void set_rename_object_func(PyObject * f) { m_rename_object_func = f; }

    void set_pos_to_blender_func(PyObject * f) { m_pos_to_blender_func = f; }

    static BlenderBackend * getBlenderBackend();

    void create_blender_object(BaseBlenderObject * ); // this function will be processed whennblender is active

    void delete_blender_object(BaseBlenderObject * ); // this function will be processed whennblender is active

    int MouseWheel;
    bool MouseDown[3];
    int MousePos[2];
    float FontGlobalScale;
    int DisplaySize[2];
    bool keys[ImGuiKey_COUNT];

private:
    float frequency_update;

    void pollEvents();

    PyObject * m_create_object_func;
    PyObject * m_get_object_func;
    PyObject * m_delete_object_func;
    PyObject * m_rename_object_func;
    PyObject * m_pos_to_blender_func;

    bool grabObjectInBlender(BaseBlenderObject * blender_obj, PyObject * tuple_args);

    void renameObjectInBlender(BaseBlenderObject * obj);

    void updateTopologyInBlender(BaseBlenderObject * obj);

    void updatePosInBlender(BaseBlenderObject * obj);

    std::set<BaseBlenderObject *> m_to_create_blender;
    std::set<PyObject *> m_to_delete_blender;
    std::set<BaseBlenderObject *> m_blender_listening;
};

}
