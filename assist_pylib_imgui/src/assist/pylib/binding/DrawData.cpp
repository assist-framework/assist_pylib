#include <assist/pylib/AssistPython.h>
#include <assist/visual/imgui.h>

namespace assist::python::imgui::binding {

int data_io = AssistPython::RegisterCommand()
.add<ImDrawData>("scale_clip_rects", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<float,float>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    ImDrawData * data = AssistPython::reinterpret_self<ImDrawData>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    float * width = pargs->template get<0>();
    float * height = pargs->template get<1>();

    data->ScaleClipRects(ImVec2(*width,*height));

    return AssistPython::returnNone();
})
.add<ImDrawData>("commands_lists", "Get an object from the graph",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    ImDrawData * data = AssistPython::reinterpret_self<ImDrawData>(self);
    if (data == NULL) return AssistPython::returnError("Error the root context is not initialized");

    _import_array();
    const int ND{ 1 };
    npy_intp npysize = data->CmdListsCount;
    NPY_TYPES type = NPY_OBJECT;
    PyObject * obj = PyArray_SimpleNew(ND,&npysize,type);
    PyObject ** pyData = (PyObject **) PyArray_DATA((PyArrayObject*) obj);

    for (unsigned i=0;i<data->CmdListsCount;i++) {
        pyData[i] = AssistPython::makePyPtr(data->CmdLists[i]);
    }

    return obj;
})
;

}
