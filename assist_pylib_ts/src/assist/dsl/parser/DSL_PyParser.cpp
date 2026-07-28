#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/pylib/AssistPython.h>

namespace assist::dsl {

class PyParser : public BaseDSLParser {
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

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL XML] No source text provided" << std::endl;
            return false;
        }

        pylib::AssistPython::executeCommand(dedent(section->getSourceText()));
        return true;
    }

    std::string dedent(const std::string& text)
    {
        std::istringstream iss(text);

        std::vector<std::string> lines;
        std::string line;

        while (std::getline(iss, line))
            lines.push_back(line);

        size_t min_indent = std::string::npos;

        for (const auto& l : lines)
        {
            if (l.empty())
                continue;

            size_t indent = 0;
            while (indent < l.size() &&
                   (l[indent] == ' ' || l[indent] == '\t'))
            {
                indent++;
            }

            min_indent = std::min(min_indent, indent);
        }

        if (min_indent == std::string::npos)
            return text;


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

        return oss.str();
    }

};

int regPythonGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("python");
int regPyGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("py");

}
