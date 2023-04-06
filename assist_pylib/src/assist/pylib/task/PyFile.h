#pragma once

#include <assist/pylib/Ros2Python.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/helper/FileRepository.h>
#include <sys/stat.h>
#include <assist/pylib/Ros2Python.h>
#include <assist/pylib/data/DataScript.h>
#include <assist/core/type/FileName.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::python {

class PyFile : public assist::core::TaskNode {
public:

	core::DataLinkOut<DataScript> d_script;
	core::Params<core::Filename> d_filename;


    PyFile()
	: d_script(initLink(&d_script,"script","Filename of the script"))
	, d_filename(initParams(&d_filename,"filename","Filename of the script"))
	{

        m_task =  installTask({ }, std::bind(&PyFile::execute,this))
                .setPolicy<core::TaskPolicy_Required>(std::list<core::BaseDataLink*>{&d_script});

		d_filename.addCallback([&](){m_task.execute();});
	}

	virtual void init()
	{
		execute();
	}

	virtual void execute ()
	{
		std::ifstream fp(d_filename.getValue().c_str());

		if (! fp.is_open()) {
			std::cout << std::string("CANNOT OPEN ").append(d_filename.getValue().c_str()) << std::endl;
			return;
		}

		DataScript& script = d_script->beginEdit();
		fp >> script;

		d_script->endEdit();

	}




protected:
    struct stat m_attr;
    core::TaskNode::LocalTask::SPtr m_task;

//    QTimer m_timer;

};

}
