#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/vector.h>
#include <assist/pylib/AssistPython.h>
#include <assist/pylib/BlenderBackend.h>

namespace assist::blender {

class BaseBlenderObject : public core::TaskNode {
public:

    BaseBlenderObject()
    : m_blender_object(NULL) {
        auto backend = BlenderBackend::getBlenderBackend();
        if (backend) backend->create_blender_object(this);
    }

    virtual ~BaseBlenderObject() {
        auto backend = BlenderBackend::getBlenderBackend();
        if (backend) backend->delete_blender_object(this);
    }

    typedef std::shared_ptr<BaseBlenderObject> SPtr;

    virtual void updateBlenderObject() = 0;

    void setBlenderObject(PyObject * obj) {
        m_blender_object = obj;
//        PyArg_ParseTuple(obj,"O",&m_blender_object);

        Py_INCREF(m_blender_object);
    }

    PyObject * getBlenderObject() { return m_blender_object; }

protected:
    PyObject * m_blender_object;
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
//        installTask("PositionToBlender", [this](core::TaskEvent*) { addFlag(POSITION_CHANGED); })
//        .addRequirements(core::TaskRequirement_Connected::create({&d_pos}))
//        .addInputs(core::TaskInput_OnModification::create({&d_pos}))
//        .addInputs(core::TaskInput_OnTaskValidation::create());

//        installTask("TopoologyToBlender", [this](core::TaskEvent*) { addFlag(TOPOLOGY_CHANGED); })
//        .addRequirements(core::TaskRequirement_Connected::create({&d_topolotgy}))
//        .addInputs(core::TaskInput_OnModification::create({&d_topolotgy}))
//        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    //Must be same size
    void updateBlenderObject() override {
        if (m_blender_object==NULL) return;

//        PyObject * pyname = PyObject_GetAttrString(m_blender_object, "name");
//        std::string name;
//        python::AssistPythonType::getPy<std::string>(name,pyname);
//        std::cout << "NAME = " << name << std::endl;

        //set name all the time
        PyObject * name_args = python::AssistPython::makePy<std::string>(getName());
        PyObject_SetAttrString(m_blender_object, "name", name_args);
        Py_XDECREF(name_args);

        if (! d_pos.isConnected()) return;
        unsigned nb_poly = d_topolotgy.isConnected() ? d_topolotgy.getValue().size() : 0;

        PyObject * data = PyObject_GetAttrString(m_blender_object, "data");
        if (data == NULL) return;

        PyObject * vertices = PyObject_GetAttrString(data, "vertices");
        if (vertices==NULL) return;

        PyObject * polygons = PyObject_GetAttrString(data, "polygons");
        if (polygons == NULL) return;

        unsigned blender_verices = PyObject_Length(vertices);
        unsigned blender_poly  = PyObject_Length(polygons);

        if (blender_verices == d_pos.getValue().size() && blender_poly == nb_poly) {
            fast_update_position(vertices);
        } else {
            update_topology_blender(data,d_pos.getValue().size(),nb_poly);
        }

        Py_DECREF(data);
        Py_DECREF(vertices);
        Py_DECREF(polygons);
    }

private:
    void fast_update_position(PyObject * vertices) {
        PyObject * iter = PyObject_GetIter(vertices);
        for (unsigned i=0;i<d_pos.getValue().size();i++) {
            PyObject * vertex = PyIter_Next(iter);
            if (vertex == NULL) continue;

            PyObject * co = PyObject_GetAttrString(vertex, "co");
            if (co == NULL) continue;

            PyObject * x = PyFloat_FromDouble(d_pos.getValue()[i][0]);
            PyObject * y = PyFloat_FromDouble(d_pos.getValue()[i][1]);
            PyObject * z = PyFloat_FromDouble(d_pos.getValue()[i][2]);

            PySequence_SetItem(co,0,x);
            PySequence_SetItem(co,1,y);
            PySequence_SetItem(co,2,z);

            Py_DECREF(x);
            Py_DECREF(y);
            Py_DECREF(z);

            Py_DECREF(co);
            Py_DECREF(vertex);
        }
        Py_DECREF(iter);
    }

    void update_topology_blender(PyObject * data,unsigned nb_pos, unsigned nb_poly) {
        if (! PyObject_CallMethod(data, "clear_geometry", NULL)) return;
        if (nb_pos == 0 || nb_poly == 0) return;

        PyObject * positions = PyList_New(nb_pos);
        PyObject * edges = PyList_New(0);
        PyObject * faces = PyList_New(nb_poly);

        for (unsigned i=0;i<nb_pos;i++) {
            PyObject * vertex = PyList_New(3);

            PyList_SetItem(vertex,0,PyFloat_FromDouble(d_pos.getValue()[i][0]));
            PyList_SetItem(vertex,1,PyFloat_FromDouble(d_pos.getValue()[i][1]));
            PyList_SetItem(vertex,2,PyFloat_FromDouble(d_pos.getValue()[i][2]));

            PyList_SetItem(positions,i,vertex);

//            Py_DECREF(vertex);
        }

        for (unsigned i=0;i<nb_poly;i++) {
            unsigned f_size = d_topolotgy.getValue()[i].size();
            PyObject * face = PyList_New(f_size);

            for (unsigned j=0;j<f_size;j++) {
                PyList_SetItem(face,j,PyLong_FromSize_t(d_topolotgy.getValue()[i][j]));
            }

            PyList_SetItem(faces,i,face);
        }


        PyObject_CallMethod(data, "from_pydata", "(OOO)",positions,edges,faces);
        PyObject_CallMethod(data, "validate", NULL);
        PyObject_CallMethod(data, "update", NULL);

        Py_DECREF(positions);
        Py_DECREF(edges);
        Py_DECREF(faces);
    }

};


}
