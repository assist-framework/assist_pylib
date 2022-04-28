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
#include <QTimer>

namespace sofa {

namespace sofaterminal {

class PyFile : public sofa::core::objectmodel::BaseObject {
public:

    sofa::core::objectmodel::DataFileName d_filename;
    core::objectmodel::DataCallback m_callback;

    SOFA_CLASS(PyFile, sofa::core::objectmodel::BaseObject);

    PyFile()
    : d_filename(initData(&d_filename,"filename","Filename of the script")){
        this->f_listening.setValue(true);
    }

    void init() override {
        //Force initialization of python context
        SofaPython::initPythonContext(this->getContext());

        //This call is necessary to initialize python at the init step.
        //If it's not called it will not be able to call the onInit function in python script
        readFile();

        m_callback.addInputs({&d_filename});
        m_callback.addCallback(std::bind(&PyFile::readFile,this));

        //The script will be updated every 100 ms if (an only if) the file has been modified
        QObject::connect(&m_timer, &QTimer::timeout,
                         [=](){ readFile(); });

        m_timer.start(100);
    }

    virtual void readFile() {
        const char * filename = d_filename.getFullPath().c_str();

        struct stat attr;
        stat(filename, &attr);

        //If the file has not been modified ==> return;
        if (attr.st_mtime == m_attr.st_mtime) return;

        if (SofaPython::executePyFile(filename)) m_attr = attr;
    }


protected:
    struct stat m_attr;
    QTimer m_timer;

};

}

}
