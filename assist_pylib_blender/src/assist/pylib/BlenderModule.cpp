#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include <assist/pylib/BlenderModule.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::python {

PyObject * PyModule_blender::blender_modal(PyObject */*self*/, PyObject * args) {
    PyObject * ev = NULL;
    if (! PyArg_ParseTuple(args,"O",&ev)) return AssistPython::returnError("Module bpy is not initialized");
    if (ev == NULL) return AssistPython::returnError("Module bpy is not initialized");

    bool res = blender::BlenderBackend::getBlenderBackend()->blender_modal(args);

    Py_XDECREF(ev);

//    std::cout << "RES:" << res << std::endl;

    return python::AssistPython::makePy<bool>(res);
}

PyObject * PyModule_blender::init_blender(PyObject */*self*/, PyObject * args) {
    PyObject * bpy = NULL;

    if (! PyArg_ParseTuple(args,"O",&bpy)) return AssistPython::returnError("Module bpy is not initialized");
    if (bpy == NULL) return AssistPython::returnError("Module bpy is not initialized");

//    PyObject * bpy_types = PyObject_GetAttrString(bpy, "types");
//    PyObject * bpy_types_Operator = PyObject_GetAttrString(bpy_types, "Operator");
//    PyObject * bpy_utils = PyObject_GetAttrString(bpy, "utils");

    /*




//    typedef struct {
//        PyObject_HEAD
//        const char *      bl_idname;
//        const char *      bl_label;
//    } MyClassObject;

//    PyMethodDef  MyClass_methods[] = {
//        { "invoke", (PyCFunction) &invoke, METH_VARARGS | METH_KEYWORDS, PyDoc_STR("Return an incrmented integer") },
//        {NULL, NULL}
//    };

//    PyTypeObject*  superType = ((PyTypeObject *)bpy_types_Operator->ob_type);
//    PyTypeObject*  superType = ((PyTypeObject *)bpy_types_Operator->ob_type)->tp_getattr;


*/

    PyRun_SimpleString("def initBlenderAssist(BPY,ASSIST):\n"
                       "    if '_AssistDriver_' in BPY.app.driver_namespace: return False\n"

                       "    class AssistMenuOperator(BPY.types.Operator):\n"
                       "        bl_idname = 'assist.menu'\n"
                       "        bl_label = 'assist menu'\n"
                       "        function_call: BPY.props.StringProperty(name = 'function_call')\n"
                       "        def execute(self, context):\n"
                       "            ASSIST.execute_menu(self.function_call)\n"
                       "            return {'FINISHED'}\n"

                       "    class AssistMouseKeyOperator(BPY.types.Operator):\n"
                       "        bl_idname = 'assist.mouskey'\n"
                       "        bl_label = 'Catch Mouse/Key for imgui'\n"
                       "        def __del__(self):\n"
                       "            ASSIST.stop()\n"
                       "        def modal(self, context, event):\n"
                       "            if ASSIST.blender_modal(event) : return {'RUNNING_MODAL'}\n"
                       "            else : return {'PASS_THROUGH'}\n"
                       "        def invoke(self, context, event):\n"
                       "            context.window_manager.modal_handler_add(self)\n"
                       "            return {'RUNNING_MODAL'}\n"

                       "    class VIEW3D_MT_menu(BPY.types.Menu):\n"
                       "        bl_label = 'Assist'\n"
                       "        def draw(self, context):\n"
                       "            ASSIST.draw_menu(self)\n"
                       "        def addmenu_callback(self, context):\n"
                       "            self.layout.menu('VIEW3D_MT_menu')\n"

                       "    BPY.utils.register_class(AssistMouseKeyOperator)\n"
                       "    BPY.ops.assist.mouskey('INVOKE_DEFAULT')\n"

                       "    BPY.utils.register_class(AssistMenuOperator)\n"
                       "    BPY.utils.register_class(VIEW3D_MT_menu)\n"
                       "    BPY.types.VIEW3D_MT_editor_menus.append(VIEW3D_MT_menu.addmenu_callback)\n"

                       "    BPY.app.driver_namespace['_AssistDriver_'] = True\n"
                       "    return True\n"
                       );


    PyObject *pModuleTest = PyImport_ImportModule("__main__"); // new reference
    PyObject * initBlenderAssist = PyObject_GetAttrString(pModuleTest, "initBlenderAssist");
    Py_DECREF(pModuleTest);

    PyObject *keywords = PyDict_New();
    PyObject * tuple_args = PyTuple_New(2);
    PyTuple_SetItem(tuple_args,0,bpy);
    PyTuple_SetItem(tuple_args,1,PyModule_blender::getModule());
    PyObject * res = PyObject_Call(initBlenderAssist, tuple_args, keywords);

    if (res == Py_False) {
        std::cout << "Cannot reload script" << std::endl;
        return AssistPython::returnNone();
    }
//    if (res == Py_False) std::cout << "FALSE" << std::endl;

/*
    PyObject *pModuleTest = PyImport_ImportModule("__main__"); // new reference
    PyObject * AssistMenuOperator_execute = PyObject_GetAttrString(pModuleTest, "AssistMenuOperator_execute");
    Py_DECREF(pModuleTest);

    PyType_Slot my_slots[] = { { 0, 0 } };
    PyType_Spec spec_AssistMenuOperator = {"AssistMenuOperator", bpy_types_Operator->ob_type->tp_basicsize, 0,Py_TPFLAGS_DEFAULT, my_slots };
    PyObject * constructor_AssistMenuOperator = PyType_FromSpecWithBases(&spec_AssistMenuOperator,bpy_types_Operator);


    PyObject * bpy_props = PyObject_GetAttrString(bpy, "props");

    PyObject *keywords = PyDict_New();
    PyObject * bpy_types_StringProperty = PyObject_GetAttrString(bpy_props, "StringProperty");

    PyDict_SetItemString(keywords, "name", python::AssistPython::makePy<std::string>("function_call"));
    PyObject * tuple_args = PyTuple_New(0);
    PyObject * function_call = PyObject_Call(bpy_types_StringProperty, tuple_args, keywords);

//    std::cout << "TYPE = " << function_call->ob_type->tp_name << std::endl;
//    PyObject * function_call = PyObject_CallMethod(bpy_types_StringProperty, "__new__",NULL);
//    PyType_Spec spec_bpy_types_StringProperty = {"spec_bpy_types_StringProperty", bpy_types_StringProperty->ob_type->tp_basicsize, 0,Py_TPFLAGS_DEFAULT, my_slots };
//    PyObject * function_call = PyType_FromSpecWithBases(&spec_bpy_types_StringProperty,bpy_types_StringProperty);
//    std::cout << "F=" << function_call << std::endl;
//    PyObject_SetAttrString( function_call, "name",  );
//    PyObject_SetAttrString( function_call, "default", python::AssistPython::makePy<std::string>("no_value") );


    PyObject_SetAttrString( constructor_AssistMenuOperator, "__module__", python::AssistPython::makePy<std::string>("Assist") );
    PyObject_SetAttrString( constructor_AssistMenuOperator, "bl_idname", python::AssistPython::makePy<std::string>("assist.menu") );
    PyObject_SetAttrString( constructor_AssistMenuOperator, "bl_label", python::AssistPython::makePy<std::string>("assist menu") );
    PyObject_SetAttrString( constructor_AssistMenuOperator, "function_call", function_call);
    PyObject_SetAttrString( constructor_AssistMenuOperator, "execute", AssistMenuOperator_execute);

    PyObject *const dir_list = PyObject_Dir(constructor_AssistMenuOperator); // borrowed
    for (unsigned i = 0; i < PyList_GET_SIZE(dir_list); ++i) {
        PyObject * name_obj = PyList_GET_ITEM(dir_list, i);
        std::string str(PyUnicode_AsUTF8(name_obj));
        std::cout << "FUNCITON=" << str << std::endl;
        Py_XDECREF(name_obj);
    }

    PyObject * tuple_args_AssistMenuOperator = PyTuple_New(1);
    PyTuple_SetItem(tuple_args_AssistMenuOperator,0,constructor_AssistMenuOperator);
    PyObject_CallMethod(bpy_utils, "register_class", "O", tuple_args_AssistMenuOperator);
*/

//    PyType_Spec spec_FunctionCall = {"FunctionCall", bpy_types_StringProperty->ob_type->tp_basicsize, 0,Py_TPFLAGS_DEFAULT, my_slots };
/*

//    PyObject * constructor = PyObject_CallMethod(bpy_types_Operator, "__new__", NULL);

//    PyObject * constructor = PyObject_CallObject(type_const, NULL);
//    PyObject* constructor = PyObject_CallObject(bpy_types_Operator, NULL);

    if (constructor == NULL) {
        std::cerr << "CONSTRUCTOR NULL" << std::endl;
        return AssistPython::returnNone();
    }


//    PyCodeObject *c = (PyCodeObject *) Py_CompileString("None", "fn", Py_eval_input);
//    c->co_name = PyUnicode_FromString("<c-lambda>"); // function name
//    c->co_flags |= CO_VARARGS; // accept *args
//    c->co_nlocals = 1; // needed in Python 3
//    PyObject * l = PyFunction_New((PyObject *) c, PyEval_GetGlobals());

//    PyMethodDef foomethd = {"invoke",(PyCFunction) &invoke, METH_VARARGS | METH_KEYWORDS,"A new function"};
//    PyObject* pyfoo = PyCFunction_New(&foomethd,NULL);
////    std::cout << "PYFOO = " << pyfoo->ob_type->tp_name << std::endl;
//    PyObject *pydict = PyDict_New();
////    PyObject * cfunc = PyFunction_New(pyfoo,pydict);


//    PyObject * cfunc = PyObject_GetAttrString(PyModule_blender::getModule(), "modal_key_invoke");





     PyObject *pModuleTest = PyImport_ImportModule("__main__"); // new reference
//     PyObject *const pDict = PyModule_GetDict(pModuleTest); // borrowed
    PyObject * cfunc = PyObject_GetAttrString(pModuleTest, "pipi");

//     PyObject * cfunc;

//     PyObject *pKey = nullptr, *pValue = nullptr;
//     std::vector<ModuleCommand> res;
//     for (Py_ssize_t i = 0; PyDict_Next(pDict, &i, &pKey, &pValue);) {
//         std::string fname(PyUnicode_AsUTF8(pKey));
//         std::cout << fname << std::endl;
//     }
//         if (PyFunction_Check(pValue)) {
//
//             if (fname == std::string("pipi")) {
//                 cfunc = pValue;
//             }
//         }
//     }
//     Py_DECREF(pModuleTest);

//     std::cout << "FUNC=" << cfunc->ob_type->tp_name << std::endl;

//    std::cout << "TYPE = " << constructor->ob_type->tp_name << std::endl;

//    auto cfunc = PyCFunction_New((PyCFunction) &invoke, NULL);

//    std::cout << cfunc->ob_type->tp_name << std::endl;

    PyObject_SetAttrString( constructor, "bl_idname", python::AssistPython::makePy<std::string>("assist.mymodal") );
    PyObject_SetAttrString( constructor, "bl_label", python::AssistPython::makePy<std::string>("Catch Mouse/Key for imgui") );
    PyObject_SetAttrString( constructor, "__module__", python::AssistPython::makePy<std::string>("Assist") );
    PyObject_SetAttrString( constructor, "invoke", cfunc);


//    PyObject * modal = PyObject_CallObject(constructor, NULL);
//    PyObject_CallMethod(modal, "modal", "O", tuple_args);

//    modal
    PyObject * tuple_args = PyTuple_New(1);
    PyTuple_SetItem(tuple_args,0,constructor);
    PyObject_CallMethod(bpy_utils, "register_class", "O", constructor);

//    PyObject * modal = PyObject_CallObject(constructor, NULL);


//////    bpy.ops.assist.mouskey('INVOKE_DEFAULT');
    PyObject * bpy_ops = PyObject_GetAttrString(bpy, "ops");
    PyObject * bpy_ops_assist = PyObject_GetAttrString(bpy_ops, "assist");

    PyObject * tuple_args_invoke = PyTuple_New(1);
    PyTuple_SetItem(tuple_args_invoke,0,python::AssistPython::makePy<std::string>("INVOKE_DEFAULT"));
    PyObject * modal = PyObject_CallMethod(bpy_ops_assist, "mymodal", "O", tuple_args_invoke);


//    python::AssistPython::RegisterCommand()
//    .add<blender::BlenderBackend>("dkfjghdkjh", "Menu called in blender",&invoke);
//    PyObject * test = assist::python::AssistPython::makePyPtr(blender::BlenderBackend::getBlenderBackend());

//    std::cout << "TYPE = " << modal->ob_type->tp_name << std::endl;


//    PyObject *const dir_list = PyObject_Dir(constructor); // borrowed
//    for (unsigned i = 0; i < PyList_GET_SIZE(dir_list); ++i) {
//        PyObject * name_obj = PyList_GET_ITEM(dir_list, i);
//        std::string str(PyUnicode_AsUTF8(name_obj));
//        std::cout << "FUNCITON=" << str << std::endl;
//        Py_XDECREF(name_obj);
//    }
*/







    blender::BlenderBackend::getBlenderBackend()->init_blender(bpy);
    Py_XDECREF(bpy);

    return AssistPython::returnNone();
}

PyObject * PyModule_blender::stop(PyObject */*self*/, PyObject * /*args*/) {
    blender::BlenderBackend::getBlenderBackend()->stop();

    return AssistPython::returnNone();
}


PyObject * PyModule_blender::redraw_handler(PyObject */*self*/, PyObject * /*args*/) {
    float freq_to_redraw = blender::BlenderBackend::getBlenderBackend()->redraw_handlers();
    return python::AssistPython::makePy<float>(freq_to_redraw);
}

PyObject * PyModule_blender::redraw_blender(PyObject */*self*/, PyObject * /*args*/) {
    float freq_to_redraw = blender::BlenderBackend::getBlenderBackend()->redraw_blender();
    return python::AssistPython::makePy<float>(freq_to_redraw);
}

PyObject * PyModule_blender::draw_menu(PyObject */*self*/, PyObject * args) {
    PyObject * menu = NULL;
    if (! PyArg_ParseTuple(args,"O",&menu)) return AssistPython::returnError("Menu is not initialized");
    if (menu == NULL) return AssistPython::returnError("Module bpy is not initialized");

    blender::BlenderBackend::getBlenderBackend()->draw_menu(menu);

    Py_XDECREF(menu);

    return python::AssistPython::returnNone();
}

PyObject * PyModule_blender::execute_menu(PyObject */*self*/, PyObject * args) {
    PyObject * func_param = NULL;
    if (! PyArg_ParseTuple(args,"O",&func_param)) return AssistPython::returnError("Menu is not initialized");

    blender::BlenderBackend::AssistBlenderMenu menu_blender;
    PyObject * backend = AssistPython::makePyPtr(&menu_blender);
    PyObject * func_to_call = PyObject_GetAttr(backend, func_param);

//    Py_XDECREF(func_param);
    Py_XDECREF(backend);

    if (func_to_call == NULL) return AssistPython::returnError("Backend has not menu function associated");
    PyObject_CallNoArgs(func_to_call);

//    Py_XDECREF(func_to_call);

    return python::AssistPython::returnNone();
}


}
