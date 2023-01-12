#pragma once

#include <ros2/python/Ros2Python.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/helper/FileRepository.h>
#include <sys/stat.h>
#include <ros2/python/Ros2Python.h>
#include <ros2/python/data/DataScript.h>
#include <ros2/flow/type/FileName.h>

namespace ros2::python {

class PyFile : public ros2::flow::TaskNode {
public:

	flow::DataLinkOut<DataScript> d_script;
	flow::Params<flow::Filename> d_filename;


    PyFile()
	: d_script(initLink(&d_script,"script","Filename of the script"))
	, d_filename(initParams(&d_filename,"filename","Filename of the script"))
	{
		d_script.addOption(flow::LinkOption::REQUIRED);
		d_filename.addCallback(std::bind(&PyFile::execute,this));
	}

	virtual void init()
	{
		execute();
	}

	virtual void execute ()
	{
		if(!d_script.isSatisfied()) return;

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
//    QTimer m_timer;

};

}
