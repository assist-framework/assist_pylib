#pragma once

#include <ros2/python/Ros2Python.h>
#include <ros2/python/components/DataScript.h>
#include <ros2/flow/BaseObject.h>
#include <ros2/flow/data/DataCallback.h>

namespace ros2::python {

class PyScript : public ros2::flow::BaseObject {
public:

    Data<unsigned> d_scheduler;
    Data<DataScript> d_script;
    DataCallback c_callback;

    PyScript()
    : d_scheduler(initData(&d_scheduler,"scheduler","Scheduler data"))
    , d_script(initData(&d_script,"script","Script data")) {
        c_callback.addInput(&d_scheduler);
        c_callback.addCallback([=](){
            d_script.getValue().execute();
        });
    }
};

}



