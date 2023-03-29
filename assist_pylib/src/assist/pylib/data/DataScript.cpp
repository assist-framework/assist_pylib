#pragma once

#include <assist/pylib/data/DataScript.h>
#include <assist/core/ObjectFactory.h>

namespace assist::pylib {

	int DataScriptClass = core::RegisterObject("DataScript")
			.add<core::DataNode<DataScript> >();


}

