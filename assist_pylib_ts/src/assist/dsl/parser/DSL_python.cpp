#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/pylib/AssistPython.h>

namespace assist::dsl {

class DSL_python : public BaseDSLParser {
public:

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL XML] No source text provided" << std::endl;
            return false;
        }

        os << section->getSourceText() << std::endl;

        return false;
    }

    static void run_python(core::ContainerContext * ctx,const std::string & source) {
        // std::cout << "CALL ME : [" << source << "]" << std::endl;
        // PyErr_Clear();

        PyObject* args = PyTuple_New(1);
        PyTuple_SetItem(args, 0, pylib::AssistPython::makePyPtr(ctx));

        PyObject* globals = PyEval_GetGlobals();
        if (!globals) globals = PyDict_New();

        PyDict_SetItemString(globals, "__args__", args);
        Py_DECREF(args);

        // PyRun_SimpleString(source);
        PyRun_String(source.c_str(),Py_file_input,globals,globals);
        if (PyErr_Occurred()) PyErr_Print();

        PyRun_SimpleString("sys.stdout.flush()");
        PyRun_SimpleString("sys.stderr.flush()");
    }

    static bool is_blank (const std::string& s) {
        return std::all_of(s.begin(), s.end(),[](unsigned char c) { return c == ' ' || c == '\t'; });
    };

    static void deindent_script(core::ContainerContext * ctx,const std::string & source) {
        std::istringstream iss(source);

        std::vector<std::string> lines;
        std::string line;

        while (std::getline(iss, line))
            lines.push_back(line);

        size_t min_indent = std::string::npos;

        for (const auto& l : lines)
        {
            if (is_blank(l))
                continue;

            size_t indent = 0;
            while (indent < l.size() &&
                   (l[indent] == ' ' || l[indent] == '\t'))
            {
                ++indent;
            }

            min_indent = std::min(min_indent, indent);
        }

        if (min_indent == std::string::npos) {
            run_python(ctx,source);
            return;
        }


        std::ostringstream oss;

        for (size_t i = 0; i < lines.size(); ++i)
        {
            if (lines[i].size() >= min_indent)
                oss << lines[i].substr(min_indent);
            else
                oss << lines[i];

            if (i + 1 < lines.size())
                oss << '\n';
        }

        run_python(ctx,oss.str());
    }

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL XML] No source text provided" << std::endl;
            return false;
        }

        section->add_load_callback([](core::ContainerContext * ctx, ast::AstSectionElement * section){
            deindent_script(ctx,section->getSourceText());
        });

        return true;
    }

};

int regPythonGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<DSL_python>("python");
int regPyGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<DSL_python>("py");

}
