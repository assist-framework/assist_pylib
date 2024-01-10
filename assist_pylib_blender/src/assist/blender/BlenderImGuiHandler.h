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
#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::blender {

#define BLENDER_AREA_Y 25

class BlenderImguiHandler : public visual::WindowBackend, public BlenderHandler {
public:

    BlenderImguiHandler()
    : m_handler_blender(NULL)
    , m_handler_param(NULL)
    , m_sync(0)
    , m_window(NULL) {
        AreaSize[0] = 800;
        AreaSize[1] = 600;
        AreaPos[0] = 0;
        AreaPos[1] = 0;
        FontGlobalScale = 1.0;
        m_on_imgui = false;
//        m_area_assist_id = 0;
    }


    void for_each_area_console(PyObject * bpy,std::function<void (PyObject *, PyObject*)> f) {
        PyObject * bpy_context = PyObject_GetAttrString(bpy, "context");
        PyObject * bpy_context_screen = PyObject_GetAttrString(bpy_context, "screen");
        PyObject * bpy_context_screen_areas = PyObject_GetAttrString(bpy_context_screen, "areas");

        PyObject * iter = PyObject_GetIter(bpy_context_screen_areas);

        Py_XDECREF(bpy_context);
        Py_XDECREF(bpy_context_screen);
        Py_XDECREF(bpy_context_screen_areas);

        while (PyObject * area = PyIter_Next(iter)) {
            if (area == NULL) continue;

            PyObject * pytype = PyObject_GetAttrString(area, "type");

            std::string type;
            python::AssistPythonType::getPy<std::string>(type,pytype);
            Py_XDECREF(pytype);

            if (type == std::string("CONSOLE")) {
                f(bpy,area);
//                if (! ) { // if the function returns true we stop
//                    Py_XDECREF(area);
//                    Py_XDECREF(iter);
//                    return;
//                }
            }

            Py_XDECREF(area);
        }

        //No area console visible
        Py_XDECREF(iter);
    }



    virtual void update_handler(PyObject * bpy) override {
        for_each_area_console(bpy,[this](PyObject * bpy,PyObject * area) {
            PyObject * context = PyObject_GetAttrString(bpy, "context");
            PyObject * preferences = PyObject_GetAttrString(context, "preferences");

            PyObject * width = PyObject_GetAttrString(area, "width");
            PyObject * height = PyObject_GetAttrString(area, "height");
            PyObject * area_x = PyObject_GetAttrString(area, "x");
            PyObject * area_y = PyObject_GetAttrString(area, "y");

            python::AssistPythonType::getPy<int>(AreaSize[0],width);
            python::AssistPythonType::getPy<int>(AreaSize[1],height);
            python::AssistPythonType::getPy<int>(AreaPos[0],area_x);
            python::AssistPythonType::getPy<int>(AreaPos[1],area_y);

            Py_XDECREF(context);
            Py_XDECREF(preferences);

            Py_XDECREF(width);
            Py_XDECREF(height);
            Py_XDECREF(area_x);
            Py_XDECREF(area_y);

            AreaSize[1]-=BLENDER_AREA_Y;

            BlenderIO & m_blender_io = BlenderBackend::getBlenderBackend()->getIO();
            int x = m_blender_io.MousePos[0] - AreaPos[0];
            int y = AreaSize[1] - (m_blender_io.MousePos[1] - AreaPos[1]);
            m_on_imgui = (x>0) && (x<AreaPos[0]+AreaSize[0] )&& (y>0) && (y<AreaSize[1]);

            if (m_on_imgui) m_blender_io.capture_mouse = "DEFAULT";

            PyObject * res = PyObject_CallMethod(area, "tag_redraw", NULL);
            Py_XDECREF(res);

//            PyObject * id = PyObject_CallMethod(area, "as_pointer", NULL);
//            python::AssistPythonType::getPy(m_area_assist_id,id);
//            std::cout << "FIND ID = " << m_area_assist_id << std::endl;
//            Py_XDECREF(id);

//            return true;
        });
    }

    void init(PyObject * bpy) override {
        if (visual::MainWindow::getBackend()==NULL) {
            visual::MainWindow::setBackend(this);
        } else {
            std::cerr << "Error another backend is already activated " << std::endl;
            return;
        }

        m_window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("Blender", 25);
        if (m_window==NULL) std::cerr << "Cannot create blender window" << std::endl;

//        setMenu<assist::visual::MainMenuBar>();

        python::AssistPython::RegisterCommand()
        .add<BlenderImguiHandler>("redraw_assist", "Get an object from the graph",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            BlenderImguiHandler * handler_imgui = python::AssistPython::reinterpret_self<BlenderImguiHandler>(self);
            handler_imgui->redraw_assist();
            return python::AssistPython::returnNone();
        });

        PyObject * bpy_types = PyObject_GetAttrString(bpy, "types");
        PyObject * bpy_types_SpaceConsole = PyObject_GetAttrString(bpy_types, "SpaceConsole");

        m_this_handler = python::AssistPython::makePyPtr(this);
        PyObject * redraw_assist_func = PyObject_GetAttrString(m_this_handler, "redraw_assist");
        Py_INCREF(m_this_handler);

        m_handler_param = PyTuple_New(0);
        Py_INCREF(m_handler_param);

        m_handler_blender = PyObject_CallMethod(bpy_types_SpaceConsole, "draw_handler_add", "OOss", redraw_assist_func, m_handler_param, "WINDOW", "POST_PIXEL");
        Py_INCREF(m_handler_blender);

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
    }

    void redraw_assist() {
        for_each_area_console(BlenderBackend::getBlenderBackend()->getBpy(),[this](PyObject * bpy,PyObject * area) {
            PyObject * context = PyObject_GetAttrString(bpy, "context");
            PyObject * preferences = PyObject_GetAttrString(context, "preferences");
            PyObject * view = PyObject_GetAttrString(preferences, "view");

            PyObject * ui_scale = PyObject_GetAttrString(view, "ui_scale");
            PyObject * width = PyObject_GetAttrString(area, "width");
            PyObject * height = PyObject_GetAttrString(area, "height");
            PyObject * area_x = PyObject_GetAttrString(area, "x");
            PyObject * area_y = PyObject_GetAttrString(area, "y");

            python::AssistPythonType::getPy<int>(AreaSize[0],width);
            python::AssistPythonType::getPy<int>(AreaSize[1],height);
            python::AssistPythonType::getPy<int>(AreaPos[0],area_x);
            python::AssistPythonType::getPy<int>(AreaPos[1],area_y);
            python::AssistPythonType::getPy<float>(FontGlobalScale,ui_scale);

            AreaSize[1]-=BLENDER_AREA_Y;

            update_assist_view();

            Py_XDECREF(context);
            Py_XDECREF(preferences);
            Py_XDECREF(view);

            Py_XDECREF(ui_scale);
            Py_XDECREF(width);
            Py_XDECREF(height);
            Py_XDECREF(area_x);
            Py_XDECREF(area_y);

//            return true;
        });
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

        m_window->draw_begin();
            visual::MainMenuBar::getMenuBar()->draw_menu(m_window);
            m_window->draw_content();
        m_window->draw_end();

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

//        if (m_blender_io.MouseDown[0]) std::cout << "MOUSE PRESSED" << std::endl;

        if (m_on_imgui) {
            io.AddMouseButtonEvent(0,m_blender_io.MouseDown[0]);
            io.AddMouseButtonEvent(1,m_blender_io.MouseDown[1]);
            io.AddMouseButtonEvent(2,m_blender_io.MouseDown[2]);
        } else {
            if (m_blender_io.MouseDown[0]) io.AddMouseButtonEvent(0,m_blender_io.MouseDown[0]);
            if (m_blender_io.MouseDown[1]) io.AddMouseButtonEvent(1,m_blender_io.MouseDown[1]);
            if (m_blender_io.MouseDown[2]) io.AddMouseButtonEvent(2,m_blender_io.MouseDown[2]);
        }



    //    std::cout << MouseDown[0] << " " << MouseDown[1] << std::endl;

        io.MousePos[0] = m_blender_io.MousePos[0] - AreaPos[0];
        io.MousePos[1] = AreaSize[1] - (m_blender_io.MousePos[1] - AreaPos[1]);

//        m_blender_io.MousePos[0] = x - m_blender_io.AreaPos[0];
//        m_blender_io.MousePos[1] = m_blender_io.AreaSize[1] - (y - m_blender_io.AreaPos[1]);

        io.FontGlobalScale = FontGlobalScale;

        io.DisplaySize[0] = AreaSize[0];
        io.DisplaySize[1] = AreaSize[1];

        for (unsigned i=0;i<ImGuiKey_Tab;i++) {
            if (m_blender_io.keys[i]) io.AddInputCharacter(i);
            m_blender_io.keys[i] = 0;
        }

        for (unsigned i=ImGuiKey_Tab;i<ImGuiKey_COUNT;i++) {
            if (ImGui::IsAliasKey((ImGuiKey) i)) continue;
            io.AddKeyEvent((ImGuiKey) i, m_blender_io.keys[i]);
        }

    }

    std::pair<int,int> getWindowPos(visual::MainWindow * ) override { return std::pair<int,int>(0,0); }

    std::pair<int,int> getWindowSize(visual::MainWindow * ) override { return std::pair<int,int>(AreaSize[0],AreaSize[1]); }

    std::string getWindowName(visual::MainWindow * ) override { return std::string("Blender"); }

    double getFrequency(visual::MainWindow * ) override { return BlenderBackend::getBlenderBackend()->getIO().frequency_handler_update; }

    void setWindowPos(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowSize(visual::MainWindow * , std::pair<int,int> ) override {}

    void setWindowName(visual::MainWindow * , const std::string & ) override {}

    void setFrequency(visual::MainWindow * , double f) override { BlenderBackend::getBlenderBackend()->getIO().frequency_handler_update = f; }

    bool createWindow(const char * /*name*/, visual::MainWindow * mw,double ) override {
        mw->setContext();

        if (glewInit()) {
            std::cerr << "cannot init_glew" << std::endl;
            return false;
        }

        if (! mw->init()) {
            std::cerr << "CANNOT INIT WINDOW" << std::endl;
            return false;
        }

        m_window = mw;

        return true;
    }

    void getMainWindows(std::vector<visual::MainWindow *> & mw) {
        mw.push_back(m_window);
    }

    visual::MainWindow * getWindow(const std::string & ) {
        return m_window;
    }

    visual::MainWindow * getWindow(visual::BaseCustomGUI * mw) {
        auto it = m_custom_in_window.find(mw);
        if (it == m_custom_in_window.cend()) return NULL;
        else return m_window;
    }

    void del_custom_gui_from_windows(visual::BaseCustomGUI * gui) {
        m_custom_in_window.erase(gui);
        gui->p_window.setValue("");
    }

    void setWindow(visual::BaseCustomGUI * gui, visual::MainWindow * mw) {
        if (mw==NULL) m_custom_in_window.erase(gui);
        else {
            m_custom_in_window.insert(gui);
            gui->p_window.setValue("Blender");
        }
    }

    void setWindow(visual::BaseCustomGUI * gui, const std::string & name) {
        if (name.empty()) m_custom_in_window.erase(gui);
        else {
            m_custom_in_window.insert(gui);
            gui->p_window.setValue("Blender");
        }
    }

    void loadWindowsFromXml(core::helper::TreeElement::SPtr loadedInternalData) {
        for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            if (e->Value() != std::string("ExternalWindow")) continue; // e have already processed that

            if (! e->Attribute("name")) continue;
            if (std::string(e->Attribute("name")) != std::string("Blender")) continue;

            double freq = 25;
            if (e->Attribute("frequency")) {
                std::istringstream buffer(e->Attribute("frequency"));
                buffer >> freq;
            }

            break;
        }
    }

    void saveWindowsToXml(core::helper::TreeElement::SPtr currXmlElem) {
        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create("ExternalWindow");
        component->setAttribute("name", "Blender");
        component->setAttribute("frequency", m_window->getFrequency());

        currXmlElem->insertEndChild(component);
    }

    const std::set<visual::BaseCustomGUI*> & getCustomGui(visual::MainWindow * ) {
        return m_custom_in_window;
    }

    void loadBackendFromXml(core::helper::TreeElement::SPtr loadedInternalData) {
        clearCustomGui();

        //CREATE CUSTOM GUI
        for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            if (e->Value() == std::string("ExternalWindow")) continue; // e have already processed that

            visual::BaseCustomGUI * CGUI = visual::CustomGUIFactory::getFactory()->createCustomGUI(e->Value());
            if (CGUI) {
                CGUI->loadFromXml(e);

                visual::MainWindow::getBackend()->add_custom_gui(CGUI);
            } else {
                std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
            }
        }
    }

    void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) override {
        for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() == std::string("BlenderBackend")) {
                loadBackendFromXml(e);
            }
        }
    }

    void saveBackendToXml(core::helper::TreeElement::SPtr currXmlElem) {
        for (auto it=m_custom_gui.cbegin();it!=m_custom_gui.cend();it++) {
            visual::BaseCustomGUI * object = (*it);
    //        if (object == this) continue; // the object params are stored in the parameters

            core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(object->getClassName());

            object->saveToXml(component);
            currXmlElem->insertEndChild(component);
        }
    }

    void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override {
        core::helper::TreeElement::SPtr glfw = core::helper::TreeElement::create("GlfwBackend");
        saveBackendToXml(glfw);
        currXmlElem->insertEndChild(glfw);
    }

private:
    int AreaSize[2];
    int AreaPos[2];
    float FontGlobalScale;
    bool m_on_imgui;

    PyObject * m_handler_blender;
    PyObject * m_handler_param;
    PyObject * m_this_handler;

    std::atomic<int> m_sync;

    visual::MainWindow* m_window;
    std::set<visual::BaseCustomGUI*> m_custom_in_window;

//    unsigned m_area_assist_id;

};

}
