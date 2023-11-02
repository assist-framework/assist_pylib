#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/vector.h>
#include <assist/pylib/AssistPython.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::blender {

class BlenderObject : public core::TaskNode {
public:

    typedef std::shared_ptr<BlenderObject> SPtr;

    DataLinkIn<std::vector<Vec3d> > d_pos;
    DataLinkIn<std::vector<Vec3u> > d_triangles;

    BlenderObject()
    : d_pos(initLink(&d_pos,  "pos", "Position"))
    , d_triangles(initLink(&d_triangles,  "triangles", "Triangles"))
//    , m_blender_object(NULL)
    {

//        d_name.addCallback([this] {
//             if (m_blender_object==NULL) {
//                m_blender_object = BlenderBackend::getBlenderBackend()->create_blender_object(d_name.getValue());
//                Py_XDECREF
//             } else
//                BlenderBackend::getBlenderBackend()->rename_blender_object(m_blender_object,d_name.getValue());
//        });


//        installTask("PositionToBlender", std::bind(&BlenderObject::pos_to_blender,this,std::placeholders::_1))
//        .addRequirements(core::TaskRequirement_Connected::create({&d_pos}))
//        .addInputs(core::TaskInput_OnModification::create({&d_pos}))
//        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

//    void update_to_blender() {
//        if (!d_pos.isConnected()) return;

//        BlenderBackend::getBlenderBackend()->pos_to_blender(m_blender_object,d_pos.getValue());
//    }

//    virtual ~BlenderObject() {
//        BlenderBackend::getBlenderBackend()->delete_blender_object(m_blender_object);
//    }

//private:
//    PyObject * m_blender_object;
};


}
