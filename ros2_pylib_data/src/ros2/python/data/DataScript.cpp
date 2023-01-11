#pragma once

#include <ros2/python/data/DataScript.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python {

	int DataScriptClass = flow::RegisterObject("DataScript")
			.add<flow::DataNode<DataScript> >();


}

