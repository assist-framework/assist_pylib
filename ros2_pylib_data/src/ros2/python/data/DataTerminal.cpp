#pragma once

#include <ros2/python/data/DataTerminal.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::python {

	int DataTerminalClass = flow::RegisterObject("DataTerminal")
			.add<flow::DataNode<DataTerminal> >();


}

