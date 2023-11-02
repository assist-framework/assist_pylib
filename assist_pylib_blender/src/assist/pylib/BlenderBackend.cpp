#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/blender/BlenderObject.h>
#include <atomic>

namespace assist::blender {

static visual::MainWindow* s_windows = NULL;
static BlenderBackend  * s_backend = NULL;
static std::set<visual::BaseCustomGUI*> s_custom_in_window;

bool BlenderBackend::createWindow(const char * /*name*/, visual::MainWindow * mw,double ) {
    mw->setContext();

    if (! mw->init()) {
        std::cerr << "CANNOT INIT WINDOW" << std::endl;
        return false;
    }

    s_windows = mw;

    return true;
}

void BlenderBackend::getMainWindows(std::vector<visual::MainWindow *> & mw) {
    mw.push_back(s_windows);
}

void BlenderBackend::pollEvents() {

//    ImGui::SetWindowFocus();
//    ImGui::SetWindowSize(ImVec2(DisplaySize[0],DisplaySize[1]));

    ImGuiIO& io = ImGui::GetIO();

    io.MouseWheel = MouseWheel;
    MouseWheel = 0;

    io.MouseDown[0] = MouseDown[0];
    io.MouseDown[1] = MouseDown[1];
    io.MouseDown[2] = MouseDown[2];

    io.MousePos[0] = MousePos[0];
    io.MousePos[1] = MousePos[1];

    io.FontGlobalScale = FontGlobalScale;

    io.DisplaySize[0] = DisplaySize[0];
    io.DisplaySize[1] = DisplaySize[1];

    for (unsigned i=0;i<ImGuiKey_Tab;i++) {
        if (keys[i]) io.AddInputCharacter(i);
        keys[i] = 0;
    }

    for (unsigned i=ImGuiKey_Tab;i<ImGuiKey_COUNT;i++) {
        if (ImGui::IsAliasKey((ImGuiKey) i)) continue;
        io.AddKeyEvent((ImGuiKey) i, keys[i]);
    }

}

static std::atomic<int> s_sync;

void BlenderBackend::update() {
    double clear_color[4] = {0, 0, 0, 1.00f};
    glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
    glClear(GL_COLOR_BUFFER_BIT);

    s_windows->setContext();

    pollEvents();

    s_sync = 1;

    if (core::helper::Scheduler::isRunning()) {
        core::helper::Scheduler::executeLater([](){
            s_sync = 2;
            while (s_sync) ;
        });
        while (s_sync==1) ;
    }

    s_windows->draw(getBlenderBackend()->getMenu());

    s_sync = 0;
}

visual::MainWindow * BlenderBackend::getWindow(visual::BaseCustomGUI * mw) {
    auto it = s_custom_in_window.find(mw);
    if (it == s_custom_in_window.cend()) return NULL;
    else return s_windows;
}

void BlenderBackend::del_custom_gui_from_windows(visual::BaseCustomGUI * gui) {
    s_custom_in_window.erase(gui);
    gui->p_window.setValue("");
}

void BlenderBackend::setWindow(visual::BaseCustomGUI * gui, visual::MainWindow * mw) {
    if (mw==NULL) s_custom_in_window.erase(gui);
    else {
        s_custom_in_window.insert(gui);
        gui->p_window.setValue("Blender");
    }
}

void BlenderBackend::setWindow(visual::BaseCustomGUI * gui, const std::string & name) {
    if (name.empty()) s_custom_in_window.erase(gui);
    else {
        s_custom_in_window.insert(gui);
        gui->p_window.setValue("Blender");
    }
}

void BlenderBackend::loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) {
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

    visual::CustomGuiContext * gui_ctx = core::Context::getRootContext()->internalData().get<visual::CustomGuiContext>();
    if (gui_ctx == NULL) return;

    for (auto it=gui_ctx->getCustomGui().cbegin();it!=gui_ctx->getCustomGui().cend();it++) {
        if ((*it)->p_window.getValue() == "Blender") {
            getBlenderBackend()->setWindow(*it,s_windows);
        }
    }
}

void BlenderBackend::saveToXml(core::helper::TreeElement::SPtr currXmlElem) {
    core::helper::TreeElement::SPtr component = core::helper::TreeElement::create("ExternalWindow");
    component->setAttribute("name", "Blender");
    component->setAttribute("frequency", s_windows->getFrequency());

    currXmlElem->insertEndChild(component);
}

const std::set<visual::BaseCustomGUI*> & BlenderBackend::getCustomGui(visual::MainWindow * ) {
    return s_custom_in_window;
}

void BlenderBackend::init() {
    getBlenderBackend()->setMenu<assist::visual::MainMenuBar>();

    auto window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("Blender", 25);
    if (window==NULL) std::cerr << "Cannot create blender window" << std::endl;
}

BlenderBackend * BlenderBackend::getBlenderBackend() {
    if (s_backend == NULL) s_backend = new BlenderBackend();
    return s_backend;
}

void BlenderBackend::create_blender_object(BaseBlenderObject * obj) {
    m_to_create_blender.insert(obj);
}

void BlenderBackend::delete_blender_object(BaseBlenderObject * obj) {
    m_blender_listening.erase(obj);
    m_to_delete_blender.insert(obj->getBlenderObject());
}

void BlenderBackend::renameObjectInBlender(BaseBlenderObject * obj) {
    if (m_rename_object_func==NULL) {
        std::cerr << "rename_blender_object not instantied!"<<std::endl;
        return;
    }

    std::cout << "RENAME IN BLENDER" << std::endl;

    PyObject * tuple_args = PyTuple_New(2);
    PyObject * name_args = python::AssistPython::makePy<std::string>(obj->getName());

    Py_INCREF(obj->getBlenderObject());

    PyTuple_SetItem(tuple_args,0,obj->getBlenderObject());
    PyTuple_SetItem(tuple_args,1,name_args);

    PyObject * res = PyObject_CallObject(m_rename_object_func,tuple_args);

    Py_XDECREF(tuple_args);
    Py_XDECREF(res);
}

void BlenderBackend::updateTopologyInBlender(BaseBlenderObject * obj) {

}

void BlenderBackend::updatePosInBlender(BaseBlenderObject * obj) {
    std::cout << "UPDATE POS" << std::endl;
    if (m_pos_to_blender_func==NULL) {
        std::cerr << "rename_blender_object not instantied!" << std::endl;
        return;
    }



    PyObject * pos = obj->getPositionAsPyObject();
//    PyObject * topo = obj->getPositionAsPyObject();
    if (pos == NULL) return;


    PyObject * tuple_args = PyTuple_New(2);

    Py_INCREF(obj->getBlenderObject());

    PyTuple_SetItem(tuple_args,0,obj->getBlenderObject());
    PyTuple_SetItem(tuple_args,1,pos);

//    std::cout << "pos_to_blender :: Numpy creation HOHO" << std::endl;

    PyObject * res = PyObject_CallObject(m_pos_to_blender_func,tuple_args);

    Py_XDECREF(tuple_args);
    Py_XDECREF(res);
//    return NULL;
}

bool BlenderBackend::grabObjectInBlender(BaseBlenderObject * blender_obj, PyObject * tuple_args) {
    if (m_get_object_func==NULL) {
        std::cerr << "m_get_object_func not instantied!" << std::endl;
        return false;
    }

    PyObject * obj_in_blender = PyObject_CallObject(m_get_object_func,tuple_args);
    if (obj_in_blender == NULL || obj_in_blender == Py_None) {
        if (m_create_object_func==NULL) {
            std::cerr << "m_create_object_func not instantied!" << std::endl;
            return false;
        }

        obj_in_blender = PyObject_CallObject(m_create_object_func,tuple_args);
        if (obj_in_blender == NULL || obj_in_blender == Py_None) {
            std::cerr << "CANNOT CREATE OBJECT " << std::endl;
            return false;
        }

        blender_obj->setBlenderObject(obj_in_blender);
    } else {
        blender_obj->setBlenderObject(obj_in_blender);
    }

    return true;
}

void BlenderBackend::update_mesh() {
    for (auto it=m_to_create_blender.cbegin();it!=m_to_create_blender.cend();it++) {
        BaseBlenderObject * blender_obj = *it;

        PyObject * tuple_args = PyTuple_New(1);
        PyObject * args_name = python::AssistPython::makePy<std::string>(blender_obj->getName());
        PyTuple_SetItem(tuple_args,0,args_name);

        if (grabObjectInBlender(blender_obj,tuple_args)) m_blender_listening.insert(blender_obj);

//        Py_XDECREF(args_name);
        Py_XDECREF(tuple_args);
    }
    m_to_create_blender.clear();

    for (auto it=m_to_delete_blender.cbegin();it!=m_to_delete_blender.cend();it++) {
        if (m_delete_object_func==NULL) {
            std::cerr << "m_get_object_func not instantied!" << std::endl;
            return;
        }


        PyObject * tuple_args = PyTuple_New(1);

        //PyTuple_SetItem decrease a reference automativally
        //Therefore it will decrease the reference owned in BaseBlenderObject::setBlenderObject funciton
        PyTuple_SetItem(tuple_args,0,*it);
        PyObject_CallObject(m_delete_object_func,tuple_args);
        Py_XDECREF(tuple_args);
    }
    m_to_delete_blender.clear();

    for (auto it = m_blender_listening.cbegin();it!=m_blender_listening.cend();it++) {
        unsigned flags = (*it)->getFlags();

        if (flags & BaseBlenderObject::RENAMED) renameObjectInBlender(*it);

        if (flags & BaseBlenderObject::TOPOLOGY_CHANGED) updateTopologyInBlender(*it);
        else if (flags & BaseBlenderObject::POSITION_CHANGED) updatePosInBlender(*it);

        (*it)->clearFlags();
    }
}

}
