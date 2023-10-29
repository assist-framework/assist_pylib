#include <assist/pylib/BlenderModule.h>
#include <assist/visual/ImguiWindow.h>
#include <GL/gl.h>

namespace assist::python {


//class BlenderBackend : public visual::WindowBackend {
//public:


//    void setWindowPos(visual::MainWindow * mw, int x,int y) {

//    }

//    void setWindowSize(visual::MainWindow * mw, int w,int h) {

//    }

//    void setWindowName(visual::MainWindow * mw, const std::string & name) {

//    }

//    double getFrequency(visual::MainWindow * mw) {

//    }

//    void setFrequency(visual::MainWindow * mw, double f) {

//    }

//    static void update_window(visual::MainWindow * mw) {
//        mw->setContext();

//        double clear_color[4] = {0.125f, 0.125f, 0.125f, 1.00f};
//        glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);

//        glClear(GL_COLOR_BUFFER_BIT);

//        mw->draw();
//    }

//    bool createWindow(visual::MainWindow * mw,double f) {
//        mw->setContext();

//        if (! mw->init()) return false;

//        assist::core::helper::Scheduler::addScheduler(mw,mw->getName().c_str(),std::bind(&update_window,mw),f);

//        return true;
//    }

//    void closeApplication() {

//    }

//    void getMainWindows(std::vector<visual::MainWindow *> & mw) {

//    }

//    static visual::WindowBackend * getBackend() {
//        static BlenderBackend s_backend;
//        return &s_backend;
//    }

//private:

//};

PyObject * PyModule_blender::openg_gui(PyObject */*self*/, PyObject * /*args*/) {

//    assist::core::helper::Scheduler::executeLater([](){
//        auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(BlenderBackend::getBackend(),
//                                                                                           "Assist blueprint", true, 25);
//        if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;
//    });

    return AssistPython::returnNone();
}


}
