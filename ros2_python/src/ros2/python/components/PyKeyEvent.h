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

class PyKeyEvent : public sofa::core::objectmodel::BaseObject {
public:

    Data<DataScript> d_script;
    Data<std::string> d_keys;

    SOFA_CLASS(PyKeyEvent, sofa::core::objectmodel::BaseObject);

    PyKeyEvent()
    : d_script(initData(&d_script,DataScript(std::bind(&PyKeyEvent::runScript,this)),"script","The python script"))
    , d_keys(initData(&d_keys,"keys","List of keys to activate the script")) {
        d_script.setGroup("Script");
        this->f_listening.setValue(true);
    }

    void init() override {
        //Force initialization of python context
        SofaPython::initPythonContext(this->getContext());
    }

    void handleEvent(sofa::core::objectmodel::Event *event) override {
        if (sofa::core::objectmodel::KeypressedEvent* kev = dynamic_cast<sofa::core::objectmodel::KeypressedEvent*>(event)) {
            for (unsigned i=0;i<d_keys.getValue().size();i++) {
                if (kev->getKey() == d_keys.getValue()[i]) {
                    runScript();
                }
            }
        }
    }

    void runScript() {
        SofaPython::executeCommand(d_script.getValue().getScript());
    }
};

}

}
