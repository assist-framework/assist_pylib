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

class PyTimer : public sofa::core::objectmodel::BaseObject {
public:

    Data<DataScript> d_script;
    Data<int> d_step;

    int k=1;

    SOFA_CLASS(PyTimer, sofa::core::objectmodel::BaseObject);

    PyTimer()
    : d_script(initData(&d_script,DataScript(std::bind(&PyTimer::runScript,this)),"script","The python script"))
    , d_step(initData(&d_step, 10, "step", "Number of steps between each call")){
        d_script.setGroup("Script");
        this->f_listening.setValue(true);
    }

    void init() {
        SofaPython::initPythonContext(this->getContext());
    }

    void handleEvent(sofa::core::objectmodel::Event *event) override {
        if (dynamic_cast<sofa::simulation::AnimateEndEvent*>(event)) {
            int rest = fmod(k,d_step.getValue()); //rest of Euclidean division
            k++;
            if (! rest) runScript();
        }
    }

    void runScript() {
        SofaPython::executeCommand(d_script.getValue().getScript());
    }
};

}

}
