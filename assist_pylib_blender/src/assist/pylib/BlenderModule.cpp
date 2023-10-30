#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderModule.h>
#include <assist/visual/imgui.h>
#include <assist/visual/ImguiWindow.h>
#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>

namespace assist::python {

static std::set<visual::MainWindow*> s_callback_windows;

class BlenderBackend : public visual::WindowBackend {
public:

    BlenderBackend() {
        core::Context::getRootContext()->internalData().get_or_create<visual::CustomGuiContext>(this);
    }

    std::pair<int,int> getWindowPos(visual::MainWindow * mw) { return std::pair<int,int>(); }

    std::pair<int,int> getWindowSize(visual::MainWindow * mw) { return std::pair<int,int>(800,600); }

    std::string getWindowName(visual::MainWindow * mw) { return std::string(); }

    double getFrequency(visual::MainWindow * mw) { return 0.0; }

    void setWindowPos(visual::MainWindow * mw, std::pair<int,int> pos) {}

    void setWindowSize(visual::MainWindow * mw, std::pair<int,int> size) {}

    void setWindowName(visual::MainWindow * mw, const std::string & name) {}

    void setFrequency(visual::MainWindow * mw, double f) {}

    void update_window(visual::MainWindow * mw) {

    }

    bool createWindow(visual::MainWindow * mw,double f) {
        mw->setContext();

        if (! mw->init()) {
            std::cerr << "CANNOT INIT WINDOW" << std::endl;
            return false;
        }

//        assist::core::helper::Scheduler::addScheduler(mw,mw->getName().c_str(),std::bind(&update_window,mw),f);

        s_callback_windows.insert(mw);

        return true;
    }

    void closeApplication() {

    }

    void getMainWindows(std::vector<visual::MainWindow *> & mw) {

    }

    static void createMenu() {
        auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(BlenderBackend::getBackend(),
                                                                                           "Assist blueprint", true, 25);
        if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

        window_glfw->setMenu<assist::visual::MainMenuBar>();

        window_glfw->setContext();
    }

    void update() {
        if (s_callback_windows.empty()) createMenu();

        double clear_color[4] = {0, 0.125f, 0., 1.00f};
        glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
        glClear(GL_COLOR_BUFFER_BIT);
        for (auto it=s_callback_windows.cbegin();it!=s_callback_windows.cend();it++) {
            (*it)->setContext();
            (*it)->draw();
        }
    }

    static visual::WindowBackend * getBackend() { return getBlenderBackend(); }

    static BlenderBackend * getBlenderBackend() {
        static BlenderBackend  * s_backend = NULL;

        if (s_backend == NULL) {
            s_backend = new BlenderBackend();
        }

        return s_backend;
    }
};

PyObject * PyModule_blender::create_window(PyObject */*self*/, PyObject * /*args*/) {
    BlenderBackend::getBlenderBackend()->createMenu();
    return AssistPython::returnNone();
}

PyObject * PyModule_blender::update_imgui(PyObject */*self*/, PyObject * /*args*/) {
    BlenderBackend::getBlenderBackend()->update();
    return AssistPython::returnNone();
}

PyObject * PyModule_blender::get_draw_data(PyObject */*self*/, PyObject */*args*/) {
    return AssistPython::makePyPtr(ImGui::GetDrawData());
}

}
