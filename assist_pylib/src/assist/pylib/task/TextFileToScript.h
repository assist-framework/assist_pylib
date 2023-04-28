#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/data/DataScript.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
//#include <assist/core/data/DataCallback.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/TextFile.h>

namespace assist::python {

class TextFileToScript : public assist::core::TaskNode {
public:

    core::DataLinkIn<core::TextFile> d_texfile;
    core::DataLinkOut<DataScript> d_script;

    TextFileToScript()
    : d_texfile(initLink(&d_texfile,"texfile","Signal To trigger"))
    , d_script(initLink(&d_script,"script","Script data")) {
        installTask({&d_texfile }, std::bind(&TextFileToScript::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_script, &d_texfile});
    }

    virtual void execute() {
        std::cout << "UPDATE SCRIP¨T" << std::endl;
        std::cout << d_texfile.getValue().getText() << std::endl;
        DataScript & script = d_script->beginEdit();
        script.setScript(d_texfile.getValue().getText());
        d_script->endEdit();
	}

};

}



