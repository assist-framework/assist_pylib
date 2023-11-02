#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/blender/BlenderObject.h>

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

    io.MouseDown[0] = MouseDown[0];
    io.MouseDown[1] = MouseDown[1];
    io.MouseDown[2] = MouseDown[2];

    io.MousePos[0] = MousePos[0];
    io.MousePos[1] = MousePos[1];

    io.FontGlobalScale = FontGlobalScale;

//    io.DisplayFramebufferScale[0] = DisplayFramebufferScale[0];
//    io.DisplayFramebufferScale[1] = DisplayFramebufferScale[1];

    io.DisplaySize[0] = DisplaySize[0];
    io.DisplaySize[1] = DisplaySize[1];

    io.WantCaptureMouse = true;
    io.WantCaptureKeyboard = true;
    io.WantTextInput = true;

    for (unsigned i=ImGuiKey_Tab;i<ImGuiKey_COUNT;i++) {
        if (ImGui::IsAliasKey((ImGuiKey) i)) continue;

        io.AddKeyEvent((ImGuiKey) i, keys[i]);

        if (! keys[i]) continue;
        if (io.KeysData[i].DownDuration>=0) continue;

        if (i>=ImGuiKey_A && i<=ImGuiKey_Z) {
            char cap = 'a';
            if (keys[ImGuiKey_LeftShift]) cap = 'A';

            io.AddInputCharacter(i-ImGuiKey_A+cap);
        } else if (i>=ImGuiKey_0 && i<=ImGuiKey_9) {
            io.AddInputCharacter(i-ImGuiKey_0+'0');
        } else if (i>=ImGuiKey_Keypad0 && i<=ImGuiKey_Keypad9) {
            io.AddInputCharacter(i-ImGuiKey_Keypad0+'0');
        }
    }

//    for (unsigned i=0;i<ImGuiKey_Tab;i++) {
//        if (io.KeysData[i].Down) {
//            std::cout << "KEY DATA DOWN" << std::endl;
//        }

//        if (io.KeysDown[i]) {
//            std::cout << "KEY DOWN DOWN" << std::endl;
//        }
//    }

//    io.AddKeyEvent(ImGuiKey_A, true);
//    io.AddKeyEvent(ImGuiKey_LeftCtrl, true);
//    io.AddKeyEvent(ImGuiKey_X, true);
//    io.KeysData[ImGuiKey_LeftCtrl].Down = true;
//    io.KeysData[ImGuiKey_X].Down = true;
}

void BlenderBackend::update() {
    double clear_color[4] = {0, 0, 0, 1.00f};
    glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
    glClear(GL_COLOR_BUFFER_BIT);

    s_windows->setContext();

    pollEvents();

    s_windows->draw(getBlenderBackend()->getMenu());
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

PyObject * BlenderBackend::create_blender_object(const std::string & name) {
    if (m_create_object_func==NULL) return python::AssistPython::returnError("create_blender_object not instantied!");

    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,python::AssistPython::makePy<std::string>(name));

    PyObject * obj = PyObject_CallObject(m_create_object_func,tuple_args);

    Py_XDECREF(tuple_args);

    return obj;
}

PyObject * BlenderBackend::get_blender_object(const std::string & name) {
    if (m_create_object_func==NULL) return python::AssistPython::returnError("create_blender_object not instantied!");

    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,python::AssistPython::makePy<std::string>(name));

    PyObject * obj = PyObject_CallObject(m_get_object_func,tuple_args);

    Py_XDECREF(tuple_args);

    return obj;
}

PyObject * BlenderBackend::delete_blender_object(PyObject * obj) {
    if (m_delete_object_func==NULL) return python::AssistPython::returnError("delete_blender_object not instantied!");
    return PyObject_CallObject(m_delete_object_func,obj);
}

PyObject * BlenderBackend::rename_blender_object(PyObject * obj,const std::string & name) {
    if (m_rename_object_func==NULL) return python::AssistPython::returnError("rename_blender_object not instantied!");

    PyObject * tuple_args = PyTuple_New(2);

    PyObject * name_args = python::AssistPython::makePy<std::string>(name);

    PyTuple_SetItem(tuple_args,0,obj);
    PyTuple_SetItem(tuple_args,1,name_args);

    PyObject * res = PyObject_CallObject(m_rename_object_func,tuple_args);

    Py_XDECREF(name_args);
    Py_XDECREF(tuple_args);
    return res;
}

PyObject * BlenderBackend::pos_to_blender(PyObject * obj,const std::vector<Vec3d> & pos) {
    if (m_pos_to_blender_func==NULL) return python::AssistPython::returnError("rename_blender_object not instantied!");

    std::cout << "HOHO" << std::endl;
    _import_array();

    const int ND{ 1 };
    npy_intp npysize = pos.size()*3;
    PyObject * vec = PyArray_SimpleNewFromData(ND,&npysize,NPY_DOUBLE,(void*) pos.data());


    std::cout << "Numpy creation" << std::endl;

    PyObject * tuple_args = PyTuple_New(2);
    PyTuple_SetItem(tuple_args,0,obj);
    PyTuple_SetItem(tuple_args,1,vec);

    std::cout << "Numpy creation HOHO" << std::endl;

    PyObject * res = PyObject_CallObject(m_pos_to_blender_func,tuple_args);
//    Py_XDECREF(vec);
//    Py_XDECREF(tuple_args);
//    Py_XDECREF(res);
    return NULL;
}

void BlenderBackend::update_mesh() {
    for (auto it = core::Context::getRootContext()->getTasks().cbegin();it!=core::Context::getRootContext()->getTasks().cend();it++) {
        if (BlenderObject::SPtr obj = std::dynamic_pointer_cast<BlenderObject>(*it)) {
            if (!obj->d_pos.isConnected()) continue;

            PyObject * blender_obj = get_blender_object(obj->getName());

            if (blender_obj == Py_None) {
                std::cout << "FIND NONE" << std::endl;
                continue;
            }

            pos_to_blender(blender_obj, obj->d_pos.getValue());


            Py_XDECREF(blender_obj);
        }
    }
}

}
