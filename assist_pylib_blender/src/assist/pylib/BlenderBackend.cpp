#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/blender/BlenderObject.h>
#include <atomic>
#include <assist/pylib/BlenderModule.h>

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
            setWindow(*it,s_windows);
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



void BlenderBackend::stop() {
    if (m_thread) {
        assist::core::helper::Scheduler::stop();
        m_thread->join();
    }

    PyObject * bpy_app = PyObject_GetAttrString(m_bpy, "app");
    PyObject * bpy_app_timers = PyObject_GetAttrString(bpy_app, "timers");

    PyObject_CallMethod(bpy_app_timers, "unregister", "O", m_timer_handler);
    PyObject_CallMethod(bpy_app_timers, "unregister", "O", m_timer_blender);

    Py_XDECREF(bpy_app);
    Py_XDECREF(bpy_app_timers);

    Py_XDECREF(m_timer_handler);
    Py_XDECREF(m_timer_blender);

    m_timer_handler = NULL;
    m_timer_blender = NULL;

    for (unsigned i=0;i<m_handler.size();i++) {
        m_handler[i]->stop(m_bpy);
    }

    Py_XDECREF(m_bpy);
    m_bpy = NULL;

}

void BlenderBackend::init_blender(PyObject * bpy) {
    if (visual::MainWindow::getBackend()==NULL) {
        visual::MainWindow::setBackend(this);
    } else {
        std::cerr << "Error another backend is already activated " << std::endl;
        return;
    }

    m_bpy = bpy;
    Py_INCREF(m_bpy);

    PyObject * bpy_app = PyObject_GetAttrString(bpy, "app");
    PyObject * bpy_app_timers = PyObject_GetAttrString(bpy_app, "timers");

    for (unsigned i=0;i<m_handler.size();i++) {
        m_handler[i]->init(m_bpy);
    }

    PyObject * redraw_handler_func = PyObject_GetAttrString(python::PyModule_blender::getModule(), "redraw_handler");
    PyObject * redraw_blender_func = PyObject_GetAttrString(python::PyModule_blender::getModule(), "redraw_blender");

    m_timer_handler = PyObject_CallMethod(bpy_app_timers, "register", "O", redraw_handler_func);
    m_timer_blender = PyObject_CallMethod(bpy_app_timers, "register", "O", redraw_blender_func);

    Py_INCREF(m_timer_handler);
    Py_INCREF(m_timer_blender);

    Py_XDECREF(bpy_app);
    Py_XDECREF(bpy_app_timers);

    Py_XDECREF(redraw_handler_func);
    Py_XDECREF(redraw_blender_func);

    m_thread = new std::thread([=]() {
        assist::core::helper::Scheduler::start();
    });
}

double BlenderBackend::redraw_handlers() {
    getIO().capture_mouse = false;

    for (unsigned i=0;i<m_handler.size();i++) {
        m_handler[i]->update_handler(m_bpy);
    }
    return 1.0 / m_blender_io.frequency_handler_update;
}

double BlenderBackend::redraw_blender() {
    update_mesh();

    PyObject * context = PyObject_GetAttrString(m_bpy, "context");
    PyObject * screen = PyObject_GetAttrString(context, "screen");
    PyObject * areas = PyObject_GetAttrString(screen, "areas");

    PyObject * iter = PyObject_GetIter(areas);

    Py_XDECREF(context);
    Py_XDECREF(screen);
    Py_XDECREF(areas);

    while (PyObject * area = PyIter_Next(iter)) {
        if (area == NULL) continue;

        PyObject * pytype = PyObject_GetAttrString(area, "type");
        std::string type;
        python::AssistPythonType::getPy<std::string>(type,pytype);
        Py_XDECREF(pytype);

        if (type == std::string("VIEW_3D")) {
            PyObject * res = PyObject_CallMethod(area, "tag_redraw", NULL);
            Py_XDECREF(res);
        }

        Py_XDECREF(area);
    }

    Py_XDECREF(iter);

    return 1.0 / m_blender_io.frequency_blender_update;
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

void BlenderBackend::internal_create_objects(BaseBlenderObject * blender_obj) {
    PyObject * bpy_context = PyObject_GetAttrString(m_bpy, "context");
    PyObject * bpy_context_scene = PyObject_GetAttrString(bpy_context, "scene");
    PyObject * bpy_context_scene_objects = PyObject_GetAttrString(bpy_context_scene, "objects");

    PyObject * iter = PyObject_GetIter(bpy_context_scene_objects);
    while (PyObject * obj = PyIter_Next(iter)) {
        if (obj == NULL) continue;

        PyObject * pyname = PyObject_GetAttrString(obj, "name");
        std::string name;
        python::AssistPythonType::getPy<std::string>(name,pyname);

        if (blender_obj->getName() == name) {
            blender_obj->setBlenderObject(obj);

            Py_XDECREF(bpy_context);
            Py_XDECREF(bpy_context_scene);
            Py_XDECREF(bpy_context_scene_objects);
            Py_XDECREF(iter);

            return;
        }

        Py_XDECREF(obj);
    }

    Py_XDECREF(iter);


    PyObject * bpy_data = PyObject_GetAttrString(m_bpy, "data");
    PyObject * bpy_data_meshes = PyObject_GetAttrString(bpy_data, "meshes");

    PyObject * mesh_data = PyObject_CallMethod(bpy_data_meshes, "new", "s", blender_obj->getName().c_str());
    PyObject * res_data = PyObject_CallMethod(mesh_data, "update", NULL);
    Py_XDECREF(res_data);

    PyObject * bpy_data_objects = PyObject_GetAttrString(bpy_data, "objects");
    PyObject * obj = PyObject_CallMethod(bpy_data_objects, "new", "sO", blender_obj->getName().c_str(), mesh_data);


    PyObject * bpy_context_collection = PyObject_GetAttrString(bpy_context, "collection");
    PyObject * bpy_context_collection_objects = PyObject_GetAttrString(bpy_context_collection, "objects");

    PyObject * res_link  = PyObject_CallMethod(bpy_context_collection_objects, "link", "O", obj);
    blender_obj->setBlenderObject(obj);

    Py_XDECREF(res_link);
    Py_XDECREF(bpy_data);
    Py_XDECREF(bpy_data_meshes);
    Py_XDECREF(bpy_data_objects);

    Py_XDECREF(mesh_data);
//    Py_XDECREF(obj);

    Py_XDECREF(bpy_context);
    Py_XDECREF(bpy_context_collection);
    Py_XDECREF(bpy_context_collection_objects);
}

void BlenderBackend::internal_delete_objects(PyObject * blender_obj) {
    PyObject * bpy_context = PyObject_GetAttrString(m_bpy, "context");
    PyObject * bpy_context_collection = PyObject_GetAttrString(bpy_context, "collection");
    PyObject * bpy_context_collection_objects = PyObject_GetAttrString(bpy_context_collection, "objects");

    PyObject * res = PyObject_CallMethod(bpy_context_collection_objects, "unlink", "O", blender_obj);

    Py_XDECREF(res);
    Py_XDECREF(bpy_context);
    Py_XDECREF(bpy_context_collection);
    Py_XDECREF(bpy_context_collection_objects);
}

void BlenderBackend::update_mesh() {
    for (auto it=m_to_create_blender.cbegin();it!=m_to_create_blender.cend();it++) {
        BaseBlenderObject * blender_obj = *it;
        internal_create_objects(blender_obj);
        m_blender_listening.insert(blender_obj);
    }
    m_to_create_blender.clear();

    for (auto it=m_to_delete_blender.cbegin();it!=m_to_delete_blender.cend();it++) {
        internal_delete_objects(*it);
    }
    m_to_delete_blender.clear();

    for (auto it = m_blender_listening.cbegin();it!=m_blender_listening.cend();it++) {
        (*it)->updateBlenderObject();
    }
}

void BlenderBackend::draw_menu(PyObject * menu) {
    PyObject * menu_layout = PyObject_GetAttrString(menu, "layout");
    PyObject * menu_layout_operator = PyObject_GetAttrString(menu_layout, "operator");

    PyObject * assist_operator = python::AssistPython::makePy<std::string>("assist.menu");
    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,assist_operator);

    std::vector<BlenderMenuFunction> menu_functions;
    for (unsigned i=0;i<m_handler.size();i++) {
        m_handler[i]->get_menu_functions(menu_functions);
    }

    for (unsigned m=0;m<menu_functions.size();m++) {
        PyObject *menu_text = python::AssistPython::makePy<std::string>(menu_functions[m].menu_text);

        PyObject *keywords = PyDict_New();
        PyObject * assist_function = python::AssistPython::makePy<std::string>(menu_functions[m].menu_function);
        PyDict_SetItemString(keywords, "text", menu_text);

        PyObject * res = PyObject_Call(menu_layout_operator, tuple_args, keywords);
        PyObject_SetAttrString(res,"function_call",assist_function);

        Py_XDECREF(res);
        Py_XDECREF(keywords);
        Py_XDECREF(menu_text);
    }

    Py_XDECREF(tuple_args);
    Py_XDECREF(menu_layout);
    Py_DECREF(menu_layout_operator);
}

bool BlenderBackend::blender_modal(PyObject * args) {
    PyObject * context = PyObject_GetAttrString(m_bpy, "context");
    PyObject * window = PyObject_GetAttrString(context, "window");

    PyObject * res_cursor_modal_set = PyObject_CallMethod(window, "cursor_modal_set", "s", "DEFAULT");
    Py_XDECREF(res_cursor_modal_set);

    PyObject * event;
    PyArg_ParseTuple(args,"O",&event);

    PyObject * mouse_x = PyObject_GetAttrString(event, "mouse_x");
    PyObject * mouse_y = PyObject_GetAttrString(event, "mouse_y");

    Py_XDECREF(context);
    Py_XDECREF(window);
    Py_XDECREF(mouse_x);
    Py_XDECREF(mouse_y);

    int x,y;
    python::AssistPythonType::getPy<int>(x,mouse_x);
    python::AssistPythonType::getPy<int>(y,mouse_y);

    m_blender_io.MousePos[0] = x - m_blender_io.AreaPos[0];
    m_blender_io.MousePos[1] = m_blender_io.AreaSize[1] - (y - m_blender_io.AreaPos[1]);

    PyObject * event_type = PyObject_GetAttrString(event, "type");
    PyObject * event_value = PyObject_GetAttrString(event, "value");

    std::string type;
    std::string value;
    python::AssistPythonType::getPy<std::string>(type,event_type);
    python::AssistPythonType::getPy<std::string>(value,event_value);

    Py_XDECREF(event_type);
    Py_XDECREF(event_value);

    int pressed = value == std::string("PRESS");

    if (type==std::string("LEFTMOUSE")) {
        m_blender_io.MouseDown[0] = pressed;
        Py_XDECREF(event);
    } else if (type==std::string("RIGHTMOUSE")) {
        m_blender_io.MouseDown[1] = pressed;
        Py_XDECREF(event);
    } else if (type==std::string("MIDDLEMOUSE")) {
        m_blender_io.MouseDown[2] = pressed;
        Py_XDECREF(event);
    } else if (type== "WHEELUPMOUSE") {
        m_blender_io.MouseWheel = 1;
        Py_XDECREF(event);
    } else if (type== "WHEELDOWNMOUSE") {
        m_blender_io.MouseWheel = -1;
        Py_XDECREF(event);
    } else {
        std::string val;
        PyObject * unicode = PyObject_GetAttrString(event, "unicode");
        python::AssistPythonType::getPy<std::string>(val,unicode);
        Py_XDECREF(unicode);
        for (unsigned i=0;i<val.size();i++) m_blender_io.keys[(int) val[i]] = true;
        Py_XDECREF(event);

             if (type== "TAB") m_blender_io.keys[ImGuiKey_Tab] = pressed;
        else if (type== "LEFT_ARROW") m_blender_io.keys[ImGuiKey_LeftArrow] = pressed;
        else if (type== "RIGHT_ARROW") m_blender_io.keys[ImGuiKey_RightArrow] = pressed;
        else if (type== "UP_ARROW") m_blender_io.keys[515] = pressed;
        else if (type== "DOWN_ARROW") m_blender_io.keys[516] = pressed;

        else if (type== "PAGE_UP") m_blender_io.keys[517] = pressed;
        else if (type== "PAGE_DOWN") m_blender_io.keys[518] = pressed;
        else if (type== "HOME") m_blender_io.keys[519] = pressed;
        else if (type== "END") m_blender_io.keys[520] = pressed;

        else if (type== "INSERT") m_blender_io.keys[521] = pressed;
        else if (type== "DEL") m_blender_io.keys[522] = pressed;

        else if (type== "BACK_SPACE") m_blender_io.keys[523] = pressed;
        else if (type== "SPACE") m_blender_io.keys[524] = pressed;
        else if (type== "RET") m_blender_io.keys[525] = pressed;
        else if (type== "ESC") m_blender_io.keys[526] = pressed;

        else if (type== "LEFT_CTRL") m_blender_io.keys[527] = pressed;
        else if (type== "LEFT_SHIFT") m_blender_io.keys[528] = pressed;
        else if (type== "LEFT_ALT") m_blender_io.keys[529] = pressed;

        else if (type== "RIGHT_CTRL") m_blender_io.keys[531] = pressed;
        else if (type== "RIGHT_SHIFT") m_blender_io.keys[532] = pressed;
        else if (type== "RIGHT_ALT") m_blender_io.keys[533] = pressed;
        else if (type== "OSKEY") m_blender_io.keys[535] = pressed;

        else if (type== "ZERO") m_blender_io.keys[536] = pressed;
        else if (type== "ONE") m_blender_io.keys[537] = pressed;
        else if (type== "TWO") m_blender_io.keys[538] = pressed;
        else if (type== "THREE") m_blender_io.keys[539] = pressed;
        else if (type== "FOUR") m_blender_io.keys[540] = pressed;
        else if (type== "FIVE") m_blender_io.keys[541] = pressed;
        else if (type== "SIX") m_blender_io.keys[542] = pressed;
        else if (type== "SEVEN") m_blender_io.keys[543] = pressed;
        else if (type== "EIGHT") m_blender_io.keys[544] = pressed;
        else if (type== "NINE") m_blender_io.keys[545] = pressed;

        else if (type== "A") m_blender_io.keys[546] = pressed;
        else if (type== "B") m_blender_io.keys[547] = pressed;
        else if (type== "C") m_blender_io.keys[548] = pressed;
        else if (type== "D") m_blender_io.keys[549] = pressed;
        else if (type== "E") m_blender_io.keys[550] = pressed;
        else if (type== "F") m_blender_io.keys[551] = pressed;
        else if (type== "G") m_blender_io.keys[552] = pressed;
        else if (type== "H") m_blender_io.keys[553] = pressed;
        else if (type== "I") m_blender_io.keys[554] = pressed;
        else if (type== "J") m_blender_io.keys[555] = pressed;
        else if (type== "K") m_blender_io.keys[556] = pressed;
        else if (type== "L") m_blender_io.keys[557] = pressed;
        else if (type== "M") m_blender_io.keys[558] = pressed;
        else if (type== "N") m_blender_io.keys[559] = pressed;
        else if (type== "O") m_blender_io.keys[560] = pressed;
        else if (type== "P") m_blender_io.keys[561] = pressed;
        else if (type== "Q") m_blender_io.keys[562] = pressed;
        else if (type== "R") m_blender_io.keys[563] = pressed;
        else if (type== "S") m_blender_io.keys[564] = pressed;
        else if (type== "T") m_blender_io.keys[565] = pressed;
        else if (type== "U") m_blender_io.keys[566] = pressed;
        else if (type== "V") m_blender_io.keys[567] = pressed;
        else if (type== "W") m_blender_io.keys[568] = pressed;
        else if (type== "X") m_blender_io.keys[569] = pressed;
        else if (type== "Y") m_blender_io.keys[570] = pressed;
        else if (type== "Z") m_blender_io.keys[571] = pressed;

        else if (type== "NUMPAD_0") m_blender_io.keys[600] = pressed;
        else if (type== "NUMPAD_1") m_blender_io.keys[601] = pressed;
        else if (type== "NUMPAD_2") m_blender_io.keys[602] = pressed;
        else if (type== "NUMPAD_3") m_blender_io.keys[603] = pressed;
        else if (type== "NUMPAD_4") m_blender_io.keys[604] = pressed;
        else if (type== "NUMPAD_5") m_blender_io.keys[605] = pressed;
        else if (type== "NUMPAD_6") m_blender_io.keys[606] = pressed;
        else if (type== "NUMPAD_7") m_blender_io.keys[607] = pressed;
        else if (type== "NUMPAD_8") m_blender_io.keys[608] = pressed;
        else if (type== "NUMPAD_9") m_blender_io.keys[609] = pressed;
    }

    return m_blender_io.capture_mouse;
}

}
