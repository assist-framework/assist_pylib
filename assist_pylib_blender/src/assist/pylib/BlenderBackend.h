#pragma once

#include <assist/pylib/AssistPython.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>

namespace assist::python {

class BlenderBackend : public visual::WindowBackend {
public:

    BlenderBackend()
    : m_create_object_func(NULL)
    , m_delete_object_func(NULL)
    , m_rename_object_func(NULL)
    , m_pos_to_blender_func(NULL) {
        core::Context::getRootContext()->internalData().get_or_create<visual::CustomGuiContext>(this);

        MousePos[0] = 0;
        MousePos[1] = 0;
        MouseDown[0] = false;
        MouseDown[1] = false;
        MouseDown[2] = false;
        MouseWheel = 0;
        FontGlobalScale = 1.0;
        DisplaySize[0] = 800;
        DisplaySize[1] = 600;
        frequency = 0.1;
        for (unsigned i=0;i<ImGuiKey_COUNT;i++) keys[i] = 0;
    }

    std::pair<int,int> getWindowPos(visual::MainWindow * ) override { return std::pair<int,int>(0,0); }

    std::pair<int,int> getWindowSize(visual::MainWindow * ) override { return std::pair<int,int>(DisplaySize[0],DisplaySize[1]); }

    std::string getWindowName(visual::MainWindow * ) override { return std::string("Blender"); }

    double getFrequency(visual::MainWindow * ) override { return frequency; }

    void setWindowPos(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowSize(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowName(visual::MainWindow * , const std::string & ) override {}

    void setFrequency(visual::MainWindow * , double f) override { frequency = f; }

    bool createWindow(visual::MainWindow * mw,double f) override;

    void closeApplication() override {}

    void getMainWindows(std::vector<visual::MainWindow *> & mw);

    void init();

    void update();

    PyObject * create_blender_object(const std::string & name);

    PyObject * delete_blender_object(PyObject * obj);

    PyObject * rename_blender_object(PyObject * obj,const std::string & name);

    PyObject * pos_to_blender(PyObject * obj,const std::vector<Vec3d> & pos);

    void set_create_object_func(PyObject * f) { m_create_object_func = f; }

    void set_delete_object_func(PyObject * f) { m_delete_object_func = f; }

    void set_rename_object_func(PyObject * f) { m_rename_object_func = f; }

    void set_pos_to_blender_func(PyObject * f) { m_pos_to_blender_func = f; }

    static BlenderBackend * getBlenderBackend();

    int MouseWheel;
    bool MouseDown[3];
    int MousePos[2];
    float FontGlobalScale;
//    float DisplayFramebufferScale[2];
    int DisplaySize[2];
    int keys[ImGuiKey_COUNT];
    float frequency;
private:
    void pollEvents();

    PyObject * m_create_object_func;
    PyObject * m_delete_object_func;
    PyObject * m_rename_object_func;
    PyObject * m_pos_to_blender_func;
};

}
