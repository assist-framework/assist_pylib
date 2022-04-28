#pragma once

#include <ros2/python/Ros2Python.h>
#include <ros2/python/widget/DataTerminal.h>
#include <sofa/core/objectmodel/BaseObject.h>
#include <sofa/core/objectmodel/DataFileName.h>
#include <sofa/core/objectmodel/BaseNode.h>
#include <SofaSimulationGraph/DAGNode.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <sys/stat.h>
#include <sofa/core/objectmodel/KeypressedEvent.h>
#include <ros2/python/widget/DataScript.h>

namespace sofa {

namespace sofaterminal {

class PyInit : public sofa::core::objectmodel::BaseObject {
public:

    Data<DataScript> d_script;

    SOFA_CLASS(PyInit, sofa::core::objectmodel::BaseObject);

    PyInit()
    : d_script(initData(&d_script,DataScript(std::bind(&PyInit::runScript,this)),"script","The python script")) {
        d_script.setGroup("Script");
    }

    void init() override {
        //Force initialization of python context
        SofaPython::initPythonContext(this->getContext());
        runScript();
    }

    void runScript() {
        SofaPython::executeCommand(d_script.getValue().getScript());
    }
};

}

}
