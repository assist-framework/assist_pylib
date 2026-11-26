#include <assist/pylib/AssistPython.h>

#include <assist/core/helper/Scheduler.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/model/Context.h>
#include <assist/ast/AstParser.h>
#include <assist/ast/AstFactory.h>
#include <assist/core/helper/FileRepository.h>
#include <fstream>
#include <stdexcept>

namespace assist::pylib {

PyObject * assist_load_tree(PyObject */*self*/, PyObject * args) {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());
    std::string & filename = *pargs->template get<0>();

    try {
        std::ifstream file(filename);
        if (!file) throw std::runtime_error("Cannot open scene: " + filename);
        auto parser = ast::AstParserRegistry::getParserByFilename(filename);
        if (!parser) throw std::runtime_error("No scene parser for: " + filename);
        auto tree = ast::AstRootElement::create();
        if (!parser->read(file, tree.get())) throw std::runtime_error("Cannot parse scene: " + filename);
        auto *context = core::RootContext::getRootContext();
        if (!context) throw std::runtime_error("Root context is not initialized");
        context->clear();
        core::helper::FileRepository::setScenePath(filename);
        if (!ast::AstLoadFactory::invoke(context, tree.get()))
            throw std::runtime_error("Scene construction failed; inspect diagnostics: " + filename);
    } catch (const std::exception &error) {
        return AssistPython::returnError(error.what());
    }

    return AssistPython::returnNone();
}

static PyModuleDef * getModule() {
    static PyMethodDef module_commands[] = {
        {"load_scene", assist_load_tree, METH_VARARGS, "load_scene(path): parse a scene and replace the root graph. Raises on failure; a construction failure may leave a partial graph."},
        {"load_xml", assist_load_tree, METH_VARARGS, "Compatibility alias for load_scene(path); supports all registered AST formats."},
//        {"new_vec_d",  new_vec_d, METH_VARARGS, "Get the root context."},
        {NULL, NULL, 0, NULL}        /* Sentinel */
    };

    static struct PyModuleDef libassist_pylib_core_Module = {
        PyModuleDef_HEAD_INIT,
        "pylib_ast",   /* name of module */
        "Load ASSIST scenes without a GUI through the AST parser registry.",
        -1,       /* size of per-interpreter state of the module,
                     or -1 if the module keeps state in global variables. */
        module_commands,
        NULL,
        NULL,
        NULL,
        NULL
    };

    return &libassist_pylib_core_Module;
}


PyMODINIT_FUNC PyInit_libassist_pylib_ast(void) {
    static PyObject* m_assistObject = NULL;
    if (m_assistObject == NULL) m_assistObject = PyModule_Create(getModule());
    return m_assistObject;
}


static void initPlugin(void);
static const bool initPluginOnLoad = []() {
    initPlugin();
    return true;
}();
static void initPlugin(void) {
    AssistPythonModule::make_module_available(PyInit_libassist_pylib_ast());
}

}
