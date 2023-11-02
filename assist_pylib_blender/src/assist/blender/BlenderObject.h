#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/vector.h>
#include <assist/pylib/AssistPython.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::blender {

class BaseBlenderObject : public core::TaskNode {
public:

    enum BLENDER_FLAG_INFO {
        NONE = 0,
        RENAMED = 1<<2,
        POSITION_CHANGED = 1<<4,
        TOPOLOGY_CHANGED = 1<<5,
    };

    BaseBlenderObject()
    : m_flags(0)
    , m_blender_object(NULL) {
        BlenderBackend::getBlenderBackend()->create_blender_object(this);
    }

    virtual ~BaseBlenderObject() {
        BlenderBackend::getBlenderBackend()->delete_blender_object(this);
    }

    typedef std::shared_ptr<BaseBlenderObject> SPtr;

    virtual PyObject * getPositionAsPyObject() = 0;

    virtual PyObject * getTopologyAsPyObject() = 0;

    unsigned getFlags() { return m_flags; }

    void clearFlags() { m_flags = 0; }

    void setBlenderObject(PyObject * obj) {
        Py_INCREF(obj);
        m_blender_object = obj;
    }

    PyObject * getBlenderObject() { return m_blender_object; }

protected:
    unsigned m_flags;

    void addFlag(BLENDER_FLAG_INFO flag) { m_flags |= flag; }

    PyObject * m_blender_object;
};

template<class POS>
class PositionToBlender {
public:

    static inline PyObject * getAsPyObject(const POS & /*vec*/) { return NULL; }

};

template<class POS>
class TopolotgyToBlender {
public:

    static inline PyObject * getAsPyObject(const POS & /*vec*/) { return NULL; }

};

template<class POS, class TOPO>
class BlenderObject : public BaseBlenderObject {
public:

    typedef std::shared_ptr<BlenderObject<POS,TOPO> > SPtr;

    DataLinkIn<POS> d_pos;
    DataLinkIn<TOPO> d_topolotgy;

    BlenderObject()
    : d_pos(initLink(&d_pos,  "pos", "Position"))
    , d_topolotgy(initLink(&d_topolotgy,  "topology", "Triangles")) {
        d_name.addCallback([this] { addFlag(RENAMED); });

        installTask("PositionToBlender", [this](core::TaskEvent*) { addFlag(POSITION_CHANGED); })
        .addRequirements(core::TaskRequirement_Connected::create({&d_pos}))
        .addInputs(core::TaskInput_OnModification::create({&d_pos}))
        .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("TopoologyToBlender", [this](core::TaskEvent*) { addFlag(TOPOLOGY_CHANGED); })
        .addRequirements(core::TaskRequirement_Connected::create({&d_topolotgy}))
        .addInputs(core::TaskInput_OnModification::create({&d_topolotgy}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    PyObject * getPositionAsPyObject() override {
        if (!d_pos.isConnected()) return NULL;
        return PositionToBlender<POS>::getAsPyObject(d_pos.getValue());
    }

    PyObject * getTopologyAsPyObject() override {
        if (!d_topolotgy.isConnected()) return NULL;
        return TopolotgyToBlender<TOPO>::getAsPyObject(d_topolotgy.getValue());
    }
};


}
