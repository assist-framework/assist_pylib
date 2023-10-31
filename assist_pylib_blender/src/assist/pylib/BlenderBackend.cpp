#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>

namespace assist::python {

static std::set<visual::MainWindow*> s_callback_windows;
static BlenderBackend  * s_backend = NULL;

bool BlenderBackend::createWindow(visual::MainWindow * mw,double ) {
    mw->setContext();

    if (! mw->init()) {
        std::cerr << "CANNOT INIT WINDOW" << std::endl;
        return false;
    }

    s_callback_windows.insert(mw);

    return true;
}

void BlenderBackend::getMainWindows(std::vector<visual::MainWindow *> & mw) {
    for (auto it = s_callback_windows.cbegin();it!=s_callback_windows.cend();it++) {
        mw.push_back(*it);
    }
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
    if (s_callback_windows.empty()) return;

    double clear_color[4] = {0, 0, 0, 1.00f};
    glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
    glClear(GL_COLOR_BUFFER_BIT);

    for (auto it=s_callback_windows.cbegin();it!=s_callback_windows.cend();it++) {
        (*it)->setContext();

        pollEvents();

        (*it)->draw();
    }
}

void BlenderBackend::init() {
    auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImguiWindow>(BlenderBackend::getBlenderBackend(),
                                                                                       "Blender", false, 25);
    if (window_glfw==NULL) std::cerr << "Cannot create glfw window" << std::endl;

    window_glfw->setMenu<assist::visual::MainMenuBar>();
}

BlenderBackend * BlenderBackend::getBlenderBackend() {
    if (s_backend == NULL) s_backend = new BlenderBackend();
    return s_backend;
}

PyObject * BlenderBackend::create_blender_object(const std::string & name) {
    if (m_create_object_func==NULL) return AssistPython::returnError("create_blender_object not instantied!");

    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,python::AssistPython::makePy<std::string>(name));

    PyObject * obj = PyObject_CallObject(m_create_object_func,tuple_args);

    Py_DecRef(tuple_args);

    return obj;
}

PyObject * BlenderBackend::delete_blender_object(PyObject * obj) {
    if (m_delete_object_func==NULL) return AssistPython::returnError("delete_blender_object not instantied!");
    return PyObject_CallObject(m_delete_object_func,obj);
}

PyObject * BlenderBackend::rename_blender_object(PyObject * obj,const std::string & name) {
    if (m_rename_object_func==NULL) return AssistPython::returnError("rename_blender_object not instantied!");

    PyObject * tuple_args = PyTuple_New(2);
    PyTuple_SetItem(tuple_args,0,obj);
    PyTuple_SetItem(tuple_args,1,python::AssistPython::makePy<std::string>(name));

    PyObject * res = PyObject_CallObject(m_rename_object_func,tuple_args);
    Py_DecRef(tuple_args);
    return res;
}

PyObject * BlenderBackend::pos_to_blender(PyObject * obj,const std::vector<Vec3d> & pos) {
    if (m_pos_to_blender_func==NULL) return AssistPython::returnError("rename_blender_object not instantied!");

    _import_array();

    const int ND{ 1 };
    npy_intp npysize = pos.size()*3;
    PyObject * vec = PyArray_SimpleNewFromData(ND,&npysize,NPY_DOUBLE,(void*) pos.data());



    PyObject * tuple_args = PyTuple_New(2);
    PyTuple_SetItem(tuple_args,0,obj);
    PyTuple_SetItem(tuple_args,1,vec);

    PyObject * res = PyObject_CallObject(m_pos_to_blender_func,tuple_args);
    Py_DecRef(tuple_args);
    return res;
}


}
