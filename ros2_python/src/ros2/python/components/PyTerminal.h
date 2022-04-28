#pragma once

#include <ros2/python/Ros2Python.h>
#include <ros2/python/widget/DataTerminal.h>
#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/core/objectmodel/BaseNode.h>
#include <SofaSimulationGraph/DAGNode.h>
#include <sofa/core/objectmodel/DataCallback.h>

namespace sofa {

namespace sofaterminal {

class PyTerminal : public sofa::core::objectmodel::BaseObject {
public:

    Data<DataTerminal> d_terminal;

    SOFA_CLASS(PyTerminal, sofa::core::objectmodel::BaseObject);

    PyTerminal()
    : d_terminal(initData(&d_terminal,"terminal","Terminal")) {
        d_terminal.setGroup("Terminal");
    }
};

}

}



