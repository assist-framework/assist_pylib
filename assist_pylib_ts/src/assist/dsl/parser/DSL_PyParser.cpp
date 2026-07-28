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

        pylib::AssistPython::executeCommand(section->getSourceText());
        return true;
    }

};

int regPythonGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("python");
int regPyGrammar = assist::dsl::GrammarParserRegistry::registerGrammarParser<PyParser>("py");

}
