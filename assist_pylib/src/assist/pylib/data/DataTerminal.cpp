#pragma once

#include <assist/pylib/data/DataTerminal.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

	int DataTerminalClass = core::RegisterObject("DataTerminal")
			.add<core::DataNode<DataTerminal> >();


}

