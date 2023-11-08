#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderBackend.h>
#include <assist/blender/BlenderObject.h>
#include <atomic>
#include <assist/pylib/BlenderModule.h>

#define BLENDER_AREA_Y 25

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

//    io.MouseDown[0] = MouseDown[0];
//    io.MouseDown[1] = MouseDown[1];
//    io.MouseDown[2] = MouseDown[2];

    io.AddMouseButtonEvent(0,MouseDown[0]);
    io.AddMouseButtonEvent(1,MouseDown[1]);
    io.AddMouseButtonEvent(2,MouseDown[2]);

//    std::cout << MouseDown[0] << " " << MouseDown[1] << std::endl;

    io.MousePos[0] = MousePos[0];
    io.MousePos[1] = MousePos[1];

    io.FontGlobalScale = FontGlobalScale;

    io.DisplaySize[0] = AreaSize[0];
    io.DisplaySize[1] = AreaSize[1];

    for (unsigned i=0;i<ImGuiKey_Tab;i++) {
        if (keys[i]) io.AddInputCharacter(i);
        keys[i] = 0;
    }

    for (unsigned i=ImGuiKey_Tab;i<ImGuiKey_COUNT;i++) {
        if (ImGui::IsAliasKey((ImGuiKey) i)) continue;
        io.AddKeyEvent((ImGuiKey) i, keys[i]);
    }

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

void BlenderBackend::load_scene(const std::string & filename) {
    std::cout << "LOADING " << filename << std::endl;
    if (assist::core::Context::getRootContext()->loadXML(filename,false))
    {
        if (std::filesystem::exists(filename + std::string(".view")))
        {
            if(! assist::core::Context::getRootContext()->loadView(filename + std::string(".view")))
            {
                std::cerr << "View file not loaded" << std::endl;
            }
        }
        else
            std::cerr << "View file does not exist" << std::endl;
    } else {
        std::cerr << "FILE " << filename << " NOT LOADED" << std::endl;
    }
}

void BlenderBackend::stop() {
    if (m_thread) {
        assist::core::helper::Scheduler::stop();
        m_thread->join();
    }

    PyObject * bpy_app = PyObject_GetAttrString(m_bpy, "app");
    PyObject * bpy_app_timers = PyObject_GetAttrString(bpy_app, "timers");

    PyObject * bpy_types = PyObject_GetAttrString(m_bpy, "types");
    PyObject * bpy_types_SpaceConsole = PyObject_GetAttrString(bpy_types, "SpaceConsole");

    PyObject_CallMethod(bpy_app_timers, "unregister", "O", m_timer_imgui);
    PyObject_CallMethod(bpy_app_timers, "unregister", "O", m_timer_blender);

    PyObject_CallMethod(bpy_types_SpaceConsole, "draw_handler_remove", "Os", m_handler_blender,"WINDOW");

    Py_XDECREF(bpy_app);
    Py_XDECREF(bpy_app_timers);
    Py_XDECREF(bpy_types);
    Py_XDECREF(bpy_types_SpaceConsole);

    Py_XDECREF(m_timer_imgui);
    Py_XDECREF(m_timer_blender);
    Py_XDECREF(m_handler_blender);

    m_timer_imgui = NULL;
    m_timer_blender = NULL;
    m_handler_blender = NULL;

    if (m_area) {
        Py_XDECREF(m_area);
        m_area = NULL;
    }

    Py_XDECREF(m_bpy);
    m_bpy = NULL;

}

void BlenderBackend::init_blender(PyObject * bpy) {
    m_thread = new std::thread([=]() {
        assist::core::helper::Scheduler::start();
    });

    m_bpy = bpy;
    Py_INCREF(m_bpy);

    auto window = assist::visual::MainWindow::create<assist::visual::ImguiWindow>("Blender", 25);
    if (window==NULL) std::cerr << "Cannot create blender window" << std::endl;

    setMenu<assist::visual::MainMenuBar>();

    PyObject * bpy_context = PyObject_GetAttrString(bpy, "context");
    PyObject * bpy_context_scene = PyObject_GetAttrString(bpy_context, "scene");
    PyObject * bpy_context_scene_collection = PyObject_GetAttrString(bpy_context_scene, "collection");

    PyObject * bpy_app = PyObject_GetAttrString(bpy, "app");
    PyObject * bpy_app_timers = PyObject_GetAttrString(bpy_app, "timers");
    PyObject * bpy_types = PyObject_GetAttrString(bpy, "types");
    PyObject * bpy_types_SpaceConsole = PyObject_GetAttrString(bpy_types, "SpaceConsole");


    PyObject * stored_in_blender = PyObject_CallMethod(bpy_context_scene_collection, "get", "s", "Assist_scene");
    if (stored_in_blender != Py_None) {
        PyObject * bpy_data = PyObject_GetAttrString(m_bpy, "data");
        PyObject * bpy_data_filepath = PyObject_GetAttrString(bpy_data, "filepath");

        std::string file_scene_path;
        python::AssistPythonType::getPy<std::string>(file_scene_path,stored_in_blender);

        std::string file_blender_path;
        python::AssistPythonType::getPy<std::string>(file_blender_path,bpy_data_filepath);
        file_blender_path = core::helper::FileRepository::getParentDirectory(file_blender_path);

        if (file_blender_path.empty()) load_scene(file_scene_path);
        else load_scene(file_blender_path+"/"+file_scene_path);


        Py_XDECREF(stored_in_blender);
        Py_XDECREF(bpy_data);
        Py_XDECREF(bpy_data_filepath);
    }

    PyObject * redraw_console_func = PyObject_GetAttrString(python::PyModule_blender::getModule(), "redraw_console");
    PyObject * redraw_blender_func = PyObject_GetAttrString(python::PyModule_blender::getModule(), "redraw_blender");
    PyObject * redraw_assist_func = PyObject_GetAttrString(python::PyModule_blender::getModule(), "redraw_assist");

    m_timer_imgui = PyObject_CallMethod(bpy_app_timers, "register", "O", redraw_console_func);
    m_timer_blender = PyObject_CallMethod(bpy_app_timers, "register", "O", redraw_blender_func);

    m_handler_param = PyTuple_New(0);
    m_handler_blender = PyObject_CallMethod(bpy_types_SpaceConsole, "draw_handler_add", "OOss", redraw_assist_func, m_handler_param, "WINDOW", "POST_PIXEL");

    Py_INCREF(m_timer_imgui);
    Py_INCREF(m_timer_blender);
    Py_INCREF(m_handler_blender);
    Py_INCREF(m_handler_param);

    Py_XDECREF(bpy_context);
    Py_XDECREF(bpy_context_scene);
    Py_XDECREF(bpy_context_scene_collection);
    Py_XDECREF(bpy_app);
    Py_XDECREF(bpy_app_timers);
    Py_XDECREF(bpy_types);
    Py_XDECREF(bpy_types_SpaceConsole);

    Py_XDECREF(redraw_console_func);
    Py_XDECREF(redraw_blender_func);
    Py_XDECREF(redraw_assist_func);
}

double BlenderBackend::redraw_console() {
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

        if (type == std::string("CONSOLE")) {
            m_area = area;

            PyObject * res = PyObject_CallMethod(area, "tag_redraw", NULL);
            Py_XDECREF(res);

            Py_XDECREF(iter);
            return 1.0 / frequency_update;
        }

        Py_XDECREF(area);
    }

//    std::cout << "CONSOLE NOT VISIBLE" << std::endl;

    //No area console visible
    Py_XDECREF(iter);
    if (m_area) Py_XDECREF(m_area);
    m_area = NULL;
    return 1.0 / frequency_update;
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

    return 0.05;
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



void BlenderBackend::update_assist_view() {
    double clear_color[4] = {0, 0, 0, 1.00f};
    glClearColor(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
    glClear(GL_COLOR_BUFFER_BIT);

    s_windows->setContext();

    pollEvents();

    m_sync = 1;

    if (core::helper::Scheduler::isRunning()) {
        core::helper::Scheduler::executeLater([this](){
            m_sync = 2;
            while (m_sync) ;
        });
        while (m_sync==1) ;
    }

    s_windows->draw(getMenu());

    m_sync = 0;
}

void BlenderBackend::add_menu(const std::string & name,python::PyWrapper::Function f) {
    m_function_menu.push_back(name);

    python::AssistPython::RegisterCommand()
    .add<blender::BlenderBackend>(name.c_str(), "Get an object from the graph",f);
}

void BlenderBackend::draw_menu(PyObject * menu) {
    PyObject * menu_layout = PyObject_GetAttrString(menu, "layout");
    PyObject * menu_layout_operator = PyObject_GetAttrString(menu_layout, "operator");

    PyObject * assist_operator = python::AssistPython::makePy<std::string>("assist.menu");
    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,assist_operator);

    for (unsigned i=0;i<m_function_menu.size();i++) {
        PyObject *keywords = PyDict_New();
        PyObject * assist_function = python::AssistPython::makePy<std::string>(m_function_menu[i]);
        PyDict_SetItemString(keywords, "text", assist_function);

        PyObject * res = PyObject_Call(menu_layout_operator, tuple_args, keywords);
        PyObject_SetAttrString(res,"function_call",assist_function);

        Py_XDECREF(res);
        Py_XDECREF(keywords);
    }

    Py_XDECREF(tuple_args);
    Py_XDECREF(menu_layout);
    Py_DECREF(menu_layout_operator);
}

void BlenderBackend::redraw_assist() {
    if (m_area == NULL) return;

    PyObject * context = PyObject_GetAttrString(m_bpy, "context");
    PyObject * preferences = PyObject_GetAttrString(context, "preferences");
    PyObject * view = PyObject_GetAttrString(preferences, "view");

    PyObject * ui_scale = PyObject_GetAttrString(view, "ui_scale");
    PyObject * width = PyObject_GetAttrString(m_area, "width");
    PyObject * height = PyObject_GetAttrString(m_area, "height");
    PyObject * area_x = PyObject_GetAttrString(m_area, "x");
    PyObject * area_y = PyObject_GetAttrString(m_area, "y");

    python::AssistPythonType::getPy<int>(AreaSize[0],width);
    python::AssistPythonType::getPy<int>(AreaSize[1],height);
    python::AssistPythonType::getPy<int>(AreaPos[0],area_x);
    python::AssistPythonType::getPy<int>(AreaPos[1],area_y);
    python::AssistPythonType::getPy<float>(FontGlobalScale,ui_scale);

    AreaSize[1]-=BLENDER_AREA_Y;

    update_assist_view();

    if (! core::helper::FileRepository::getScenePath().empty()) {

        PyObject * bpy_data = PyObject_GetAttrString(m_bpy, "data");
        PyObject * bpy_data_filepath = PyObject_GetAttrString(bpy_data, "filepath");

        PyObject * bpy_context_scene = PyObject_GetAttrString(context, "scene");
        PyObject * bpy_context_scene_collection = PyObject_GetAttrString(bpy_context_scene, "collection");

        std::string blender_filename;
        python::AssistPythonType::getPy<std::string>(blender_filename,bpy_data_filepath);
        blender_filename = core::helper::FileRepository::getParentDirectory(blender_filename);
        std::string relative_path_filename = core::helper::FileRepository::getRelativePath(core::helper::FileRepository::getScenePath(),blender_filename);

        PyObject * pyscene;
        if (relative_path_filename.empty()) pyscene=python::AssistPython::makePy<std::string>(core::helper::FileRepository::getScenePath());
        else pyscene=python::AssistPython::makePy<std::string>(relative_path_filename);

        PyObject * pykey = python::AssistPython::makePy<std::string>("Assist_scene");

        PyObject_SetItem(bpy_context_scene_collection,pykey,pyscene);

        Py_XDECREF(bpy_data);
        Py_XDECREF(bpy_data_filepath);
        Py_XDECREF(pykey);
        Py_XDECREF(pyscene);
        Py_XDECREF(bpy_context_scene);
        Py_XDECREF(bpy_context_scene_collection);
    }


    Py_XDECREF(context);
    Py_XDECREF(preferences);
    Py_XDECREF(view);

    Py_XDECREF(ui_scale);
    Py_XDECREF(width);
    Py_XDECREF(height);
    Py_XDECREF(area_x);
    Py_XDECREF(area_y);

//    bpy.context.scene.collection["Assist_scene"] = backend.get_scene_path()
}

bool BlenderBackend::blender_modal(PyObject * args) {
    if (m_area == NULL) return false;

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

    MousePos[0] = x - AreaPos[0];
    MousePos[1] = AreaSize[1] - (y - AreaPos[1]);

    bool MouseOnAssist = MousePos[0]>0 &&
                         MousePos[0]<AreaPos[0]+AreaSize[0] &&
                         MousePos[1]>0 &&
                         MousePos[1]<AreaSize[1];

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
        MouseDown[0] = pressed;
        return MouseOnAssist;
    } else if (type==std::string("RIGHTMOUSE")) {
        MouseDown[1] = pressed;
        return MouseOnAssist;
    } else if (type==std::string("MIDDLEMOUSE")) {
        MouseDown[2] = pressed;
        return MouseOnAssist;
    }

    //Test keys only if we are inside the window (the return true/false also block blender-clicks when mouse is on imgui
    if (MouseOnAssist) {
        std::string val;
        PyObject * unicode = PyObject_GetAttrString(event, "unicode");
        python::AssistPythonType::getPy<std::string>(val,unicode);
        Py_XDECREF(unicode);
        for (unsigned i=0;i<val.size();i++) keys[(int) val[i]] = true;

             if (type== "WHEELUPMOUSE") MouseWheel = 1;
        else if (type== "WHEELDOWNMOUSE") MouseWheel = -1;
        else if (type== "TAB") keys[ImGuiKey_Tab] = pressed;
        else if (type== "LEFT_ARROW") keys[ImGuiKey_LeftArrow] = pressed;
        else if (type== "RIGHT_ARROW") keys[ImGuiKey_RightArrow] = pressed;
        else if (type== "UP_ARROW") keys[515] = pressed;
        else if (type== "DOWN_ARROW") keys[516] = pressed;

        else if (type== "PAGE_UP") keys[517] = pressed;
        else if (type== "PAGE_DOWN") keys[518] = pressed;
        else if (type== "HOME") keys[519] = pressed;
        else if (type== "END") keys[520] = pressed;

        else if (type== "INSERT") keys[521] = pressed;
        else if (type== "DEL") keys[522] = pressed;

        else if (type== "BACK_SPACE") keys[523] = pressed;
        else if (type== "SPACE") keys[524] = pressed;
        else if (type== "RET") keys[525] = pressed;
        else if (type== "ESC") keys[526] = pressed;

        else if (type== "LEFT_CTRL") keys[527] = pressed;
        else if (type== "LEFT_SHIFT") keys[528] = pressed;
        else if (type== "LEFT_ALT") keys[529] = pressed;

        else if (type== "RIGHT_CTRL") keys[531] = pressed;
        else if (type== "RIGHT_SHIFT") keys[532] = pressed;
        else if (type== "RIGHT_ALT") keys[533] = pressed;
        else if (type== "OSKEY") keys[535] = pressed;

        else if (type== "ZERO") keys[536] = pressed;
        else if (type== "ONE") keys[537] = pressed;
        else if (type== "TWO") keys[538] = pressed;
        else if (type== "THREE") keys[539] = pressed;
        else if (type== "FOUR") keys[540] = pressed;
        else if (type== "FIVE") keys[541] = pressed;
        else if (type== "SIX") keys[542] = pressed;
        else if (type== "SEVEN") keys[543] = pressed;
        else if (type== "EIGHT") keys[544] = pressed;
        else if (type== "NINE") keys[545] = pressed;

        else if (type== "A") keys[546] = pressed;
        else if (type== "B") keys[547] = pressed;
        else if (type== "C") keys[548] = pressed;
        else if (type== "D") keys[549] = pressed;
        else if (type== "E") keys[550] = pressed;
        else if (type== "F") keys[551] = pressed;
        else if (type== "G") keys[552] = pressed;
        else if (type== "H") keys[553] = pressed;
        else if (type== "I") keys[554] = pressed;
        else if (type== "J") keys[555] = pressed;
        else if (type== "K") keys[556] = pressed;
        else if (type== "L") keys[557] = pressed;
        else if (type== "M") keys[558] = pressed;
        else if (type== "N") keys[559] = pressed;
        else if (type== "O") keys[560] = pressed;
        else if (type== "P") keys[561] = pressed;
        else if (type== "Q") keys[562] = pressed;
        else if (type== "R") keys[563] = pressed;
        else if (type== "S") keys[564] = pressed;
        else if (type== "T") keys[565] = pressed;
        else if (type== "U") keys[566] = pressed;
        else if (type== "V") keys[567] = pressed;
        else if (type== "W") keys[568] = pressed;
        else if (type== "X") keys[569] = pressed;
        else if (type== "Y") keys[570] = pressed;
        else if (type== "Z") keys[571] = pressed;

        else if (type== "NUMPAD_0") keys[600] = pressed;
        else if (type== "NUMPAD_1") keys[601] = pressed;
        else if (type== "NUMPAD_2") keys[602] = pressed;
        else if (type== "NUMPAD_3") keys[603] = pressed;
        else if (type== "NUMPAD_4") keys[604] = pressed;
        else if (type== "NUMPAD_5") keys[605] = pressed;
        else if (type== "NUMPAD_6") keys[606] = pressed;
        else if (type== "NUMPAD_7") keys[607] = pressed;
        else if (type== "NUMPAD_8") keys[608] = pressed;
        else if (type== "NUMPAD_9") keys[609] = pressed;
    }

    Py_XDECREF(event);

    return MouseOnAssist;
}

}
