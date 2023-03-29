#pragma once

#include <assist/pylib/data/DataScript.h>
#include <assist/core/ObjectFactory.h>

namespace assist::python {

	int DataScriptClass = core::RegisterObject("DataScript")
			.add<core::DataNode<DataScript> >();


}

