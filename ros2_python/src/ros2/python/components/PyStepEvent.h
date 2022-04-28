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

class PyStepEvent : public sofa::core::objectmodel::BaseObject {
public:

    Data<DataScript> d_script;
    Data<bool> d_begin;
    Data<bool> d_end;

    SOFA_CLASS(PyStepEvent, sofa::core::objectmodel::BaseObject);

    PyStepEvent()
    : d_script(initData(&d_script,DataScript(std::bind(&PyStepEvent::runScript,this)),"script","The python script"))
    , d_begin(initData(&d_begin,true,"begin","Apply the script at begin event"))
    , d_end(initData(&d_end,true,"end","Apply the script at end event")) {
        d_script.setGroup("Script");
        this->f_listening.setValue(true);
    }

    void init() {
        SofaPython::initPythonContext(this->getContext());
    }

    void handleEvent(sofa::core::objectmodel::Event *event) override {
        if (d_begin.getValue() && dynamic_cast<sofa::simulation::AnimateBeginEvent*>(event)) runScript();
        if (d_end.getValue() && dynamic_cast<sofa::simulation::AnimateEndEvent*>(event)) runScript();
    }

    void runScript() {
        SofaPython::executeCommand(d_script.getValue().getScript());
    }
};

}

}
