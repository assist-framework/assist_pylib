#if defined(__clang__)
#pragma clang diagnostic ignored "-Wkeyword-macro"
#endif

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/links/DataOut.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/BaseData.h>
#include <assist/pylib/AssistPython.h>

//////////////////////////////////////////////////////
/////Evil hack to access private members            //
/////Redefine all the private members as public !!! //
//////////////////////////////////////////////////////
#define private public
#define protected public

#include <assist/core/model/nodes/DataNode.h>

#undef protected
#undef private

namespace assist::pylib::binding {

int bind_data = AssistPython::RegisterPyBinding()
.add<assist::core::BaseDataSignal>("print", "Print the value to standard output",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::BaseDataSignal * data = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);

    std::cout << data->getValueString() << std::endl;

    return AssistPython::returnNone();
})

.add<assist::core::BaseDataSignal>("get_value_str", "Get the value as a string representation",
[] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
    assist::core::BaseDataSignal * data = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);

    return AssistPython::makePy<std::string>(data->getValueString());
})

.add<assist::core::BaseDataSignal>("set_value_str", "Set the value from a string representation",
[] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<std::string>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    assist::core::BaseDataSignal * data = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);
    std::string * val = pargs->template get<0>();
    data->setValueString(val->c_str());

    return AssistPython::returnNone();
})

.add<assist::core::BaseDataSignal>("connect", "Connect to a node",
[](PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<core::BaseConnectable>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    assist::core::BaseDataSignal * link = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);
    if (link==NULL) return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

    if(core::BaseDataSignal * data = dynamic_cast<core::BaseDataSignal*>(pargs->get<0>()))
        data->connect(link);
    else
        return AssistPython::returnError("Error the task doesn't exist");

    return AssistPython::returnNone();
})
.add<assist::core::BaseDataSignal>("disconnect", "Disconnect from a connectable object",
[](PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
    auto pargs = AssistPython::parseArguments<core::BaseConnectable>(args);
    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

    assist::core::BaseDataSignal * link = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);
    if (link==NULL) return AssistPython::returnError("Cannot cast self pointer to BaseDataLink");

    if(core::BaseDataLinkIn * data = dynamic_cast<core::BaseDataLinkIn*>(pargs->get<0>()))// first to handle correctly LinkInOut
        data->disconnect(link);
    else if(core::BaseDataLinkIn * data = dynamic_cast<core::BaseDataLinkIn*>(pargs->get<0>()))// first to handle correctly LinkInOut
        data->disconnect(link);
    else if(core::BaseDataLinkOut * data = dynamic_cast<core::BaseDataLinkOut*>(pargs->get<0>()))// first to handle correctly LinkInOut
        data->disconnect(link);
    else if(core::BaseDataListInput * data = dynamic_cast<core::BaseDataListInput*>(pargs->get<0>()))// first to handle correctly LinkInOut
        data->disconnect(link);
    else if(core::BaseDataListOutput * data = dynamic_cast<core::BaseDataListOutput*>(pargs->get<0>()))// first to handle correctly LinkInOut
        data->disconnect(link);
    else if(core::BaseDataSignal * data = dynamic_cast<core::BaseDataNode*>(pargs->get<0>())) {
        data->disconnect(link);
        // link->disconnect(data);
    }
    else 
        return AssistPython::returnError("Error the task doesn't exist");

    return AssistPython::returnNone();
})

// .add<assist::core::BaseDataSignal>("print_listeners", "Get an object from the graph",
// [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
// //    auto pargs = AssistPython::parseArguments<>(args);
// //    if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

//     assist::core::BaseDataSignal * data = AssistPython::reinterpret_self<assist::core::BaseDataSignal>(self);
//     for (auto it=data->m_listeners.cbegin();it!=data->m_listeners.cend();it++) {
//         std::cout << (*it) << std::endl;
//     }

//     return AssistPython::returnNone();
// })

;

struct RegisterDataCommand {


    template<class CONTAINER,class T>
    static PyObject * get_value(PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) {
        CONTAINER * data_base = AssistPython::reinterpret_self<CONTAINER>(self);
        return AssistPython::makePy(data_base->getValue());
    }

    template<class CONTAINER,class T>
    static PyObject * set_value(PyObject * self, PyObject * args,PyObject * /*kwds*/) {
        CONTAINER * data_base = AssistPython::reinterpret_self<CONTAINER>(self);
        auto pargs = AssistPython::parseArguments<T>(args);
        if (! pargs->isValid()) return AssistPython::returnError(pargs->error());

        T * val = pargs->template get<0>();

        data_base->setValue(*val);
        return AssistPython::returnNone();
    }


    template<typename TDATA>
    RegisterDataCommand & add() {
        //Params
        AssistPython::RegisterPyBinding()
        .add<core::Params<TDATA> >("get_value", "Get value of an object ",get_value<core::Params<TDATA>,TDATA>);

        AssistPython::RegisterPyBinding()
        .add<core::Params<TDATA> >("set_value", "Set value of an object ",set_value<core::Params<TDATA>,TDATA>);

        //DataNode
        AssistPython::RegisterPyBinding()
        .add<core::DataNode<TDATA> >("get_value", "Get value of an object ",get_value<core::DataNode<TDATA>,TDATA>);

        AssistPython::RegisterPyBinding()
        .add<core::DataNode<TDATA> >("set_value", "Set value of an object ",set_value<core::DataNode<TDATA>,TDATA>);

        return *this;
    }

    operator int() { return 0; }
};

int bind_dataTyped = RegisterDataCommand()
.add<bool>()
.add<int>()
.add<long>()
.add<float>()
.add<double>()
.add<unsigned>()
//.add<core::DataRTScheduler>()
.add<std::string>();


struct RegisterDataVecCommand {

    template<typename T>
    RegisterDataVecCommand & add() {
        AssistPython::RegisterPyBinding()
                .add<assist::core::DataNode<std::vector<T> > >("get_value", "Get the value as a numpy array",
                [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
                  _import_array();

                    assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

                    //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
                    assist::core::DataNode<std::vector<T> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<T> > *>(data_base);

                    if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                     core::helper::NameDecoder::decodeFullName(typeid(std::vector<T>)));
                    std::vector<T> vec = flowData->beginEdit();

                    const int ND{ 1 };
                    npy_intp npysize = vec.size();

                    PyObject * obj = PyArray_SimpleNew(ND,&npysize,AssistPythonType::getNpyType<T>());
                    void * pyData = PyArray_DATA((PyArrayObject*) obj);

                    memcpy(pyData,vec.data(),vec.size()*sizeof(T));

                    return obj;
                });

        AssistPython::RegisterPyBinding()
                .add<assist::core::DataNode<std::vector<T> > >("set_value", "Set the value from a numpy array",
                [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
                    _import_array();

                    auto pargs = AssistPython::parseArguments<PyArrayObject>(args);
                    if (!pargs->isValid()) return AssistPython::returnError(pargs->error());

                    PyArrayObject * array = pargs->get<0>();

                    NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
                    if (type != AssistPythonType::getNpyType<T>()) {
                        std::stringstream err;
                        err << "Type " << type << " is incompatible with std::vector<" << core::helper::NameDecoder::decodeFullName(typeid(T))<<">";
                        return AssistPython::returnError(err.str());
                    }

                    assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

                    //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
                    assist::core::DataNode<std::vector<T> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<T> >* >(data_base);
                    if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                     core::helper::NameDecoder::decodeFullName(typeid(assist::core::DataNode<std::vector<T> >)));

                    std::vector<T>& vec = flowData->beginEdit();

                    unsigned totalSize = PyArray_SIZE(array);
                    vec.resize(totalSize);

                    void * data = PyArray_DATA(array);

                    memcpy((char*) vec.data(),data,totalSize*sizeof(T));

                    flowData->endEdit();

                    return AssistPython::returnNone();
                });

        return *this;
    }

    operator int() { return 0; }
};
int vectorDataBinding = RegisterDataVecCommand()
//.add<bool>() //-> not possible because std::vector<bool> is specialized and the method data() is deleted (the space is optimized to use only one bit per bool, which is not transcriptable to the usual way)
.add<unsigned>()
.add<int>()
.add<float>()
.add<double>()
.add<std::string>()
;

struct RegisterDataVecVecCommand {

    template<typename T>
    RegisterDataVecVecCommand & add() {
        AssistPython::RegisterPyBinding()
                .add<assist::core::DataNode<std::vector<std::vector<T>> > >("get_value", "Get the value of a vector of vectors",
                [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
                  _import_array();

                    assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

                    //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
                    assist::core::DataNode<std::vector<std::vector<T>> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<std::vector<T>> > *>(data_base);

                    if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                     core::helper::NameDecoder::decodeFullName(typeid(std::vector<std::vector<T>>)));
                    std::vector<std::vector<T>> vec = flowData->beginEdit();

                    const int ND{ 2 };
                    npy_intp npysize1 = vec.size();



                    if (npysize1 <1) return NULL;
                    npy_intp npysize2 = vec[0].size();

                    // This loop guarantees that we do not return only if all the vectors have the same size
                    for (unsigned i=0; i<vec.size(); i++) {
                        if (vec[i].size() != vec[0].size()) return NULL;
                    }


                    npy_intp npysize[2] = {npysize1,npysize2};

                    PyObject * obj = PyArray_SimpleNew(ND,npysize,AssistPythonType::getNpyType<T>());
                    T * pyData = (T*) PyArray_DATA((PyArrayObject*) obj);

                    for (unsigned j=0; j<vec.size(); j++) {
                        memcpy((char*) pyData,vec[j].data(),vec[0].size()*sizeof(T));
                        pyData += vec[0].size();
                    }

                    return obj;
                });

        // set_value function Not working
//        AssistPython::RegisterPyBinding()
//                .add<assist::core::DataNode<std::vector<std::vector<T>> > >("set_value", "Set the value of a vector of vectors",
//                [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
//                    _import_array();

//                    auto pargs = AssistPython::parseArguments<PyArrayObject>(args);
//                    if (!pargs->isValid()) return AssistPython::returnError(pargs->error());

//                    PyArrayObject * array = pargs->get<0>();

//                    NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
//                    if (type != AssistPythonType::getNpyType<std::vector<T>>()) {
//                        std::stringstream err;
//                        err << "Type " << type << " is incompatible with std::vector<" << core::helper::NameDecoder::decodeFullName(typeid(std::vector<T>))<<">";
//                        return AssistPython::returnError(err.str());
//                    }

//                    assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

//                    //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
//                    assist::core::DataNode<std::vector<std::vector<T>> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<std::vector<T>> >* >(data_base);
//                    if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
//                                                                     core::helper::NameDecoder::decodeFullName(typeid(assist::core::DataNode<std::vector<std::vector<T>> >)));

//                    std::vector<std::vector<T>>& vec = flowData->beginEdit();

////                    unsigned totalSize = PyArray_SIZE(array);
////                    vec.resize(totalSize);

////                    void * data = PyArray_DATA(array);

////                    memcpy((char*) vec.data(),data,totalSize*sizeof(T));





//                    int nbDims =  PyArray_NDIM(array); // number of dimensions of the array
//                    npy_intp dims = *PyArray_DIMS(array); // Number of elements per dimension of the array (??)
//                    unsigned totalSizeTest = PyArray_SIZE(array);

//                    vec.resize(nbDims);
//                    for (int i=0; i<nbDims; i++) {
//                        vec[i].resize(dims);
//                        void * data = PyArray_DATA(array);

//                        dims++;
//                    }

//                    std::cout << "nbDims : " << nbDims << "   dims : " << dims << "   totalSizeTest : " << totalSizeTest << std::endl;
//                    int test =0;
//                    for (int id=0; id<nbDims; id++) {
//                        test += dims;
//                        dims += 1;
//                    }
//                    std::cout << "test : " << test << std::endl;





//                    flowData->endEdit();

//                    return AssistPython::returnNone();
//                });

        return *this;
    }

    operator int() { return 0; }
};
int vectorVectorDataBinding = RegisterDataVecVecCommand()
.add<unsigned>()
.add<int>()
.add<float>()
.add<double>()
.add<std::string>()
;


struct RegisterDataVecVecXxCommand {

    template<class T>
    RegisterDataVecVecXxCommand & add() {
        AssistPython::RegisterPyBinding()
        .add<assist::core::DataNode<std::vector<T> > >("get_value", "Get the value as a numpy array",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
            _import_array();

            assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

            //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
            assist::core::DataNode<std::vector<T> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<T> > *>(data_base);

            if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                 core::helper::NameDecoder::decodeFullName(typeid(std::vector<T>)));
            std::vector<T> vec = flowData->beginEdit();

            const int ND{ 2 };
            npy_intp npysize[2] = { (long) vec.size(), T::total_size };

            PyObject * obj = PyArray_SimpleNew(ND,npysize,AssistPythonType::getNpyType<typename T::Real>());
            void * pyData = PyArray_DATA((PyArrayObject*) obj);

            memcpy(pyData,vec.data(),vec.size()*T::total_size*sizeof(typename T::Real));

            return obj;
        });

        AssistPython::RegisterPyBinding()
        .add<assist::core::DataNode<std::vector<T> > >("set_value", "Set the value from a numpy array",
         [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {
             _import_array();

             auto pargs = AssistPython::parseArguments<PyArrayObject>(args);
             if (!pargs->isValid()) return AssistPython::returnError(pargs->error());

             PyArrayObject * array = pargs->get<0>();

             NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
             if (type != AssistPythonType::getNpyType<typename T::Real>()) {
                 std::stringstream err;
                 err << "Type " << type << " is incompatible with std::vector<" << core::helper::NameDecoder::decodeFullName(typeid(typename T::Real))<<">";
                 return AssistPython::returnError(err.str());
             }

             assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

             //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
             assist::core::DataNode<std::vector<T> > * flowData = dynamic_cast<assist::core::DataNode<std::vector<T> >* >(data_base);
             if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                  core::helper::NameDecoder::decodeFullName(typeid(assist::core::DataNode<std::vector<T> >)));

             std::vector<T>& vec = flowData->beginEdit();

             unsigned totalSize = PyArray_SIZE(array);
             if(totalSize%T::total_size) return AssistPython::returnError(std::string("The vector length is not a multiple of ") +
                                                               std::to_string(T::total_size) + std::string(" and thus cannot be devided in ") +
                                                               core::helper::NameDecoder::decodeFullName(typeid(T)));

             vec.resize(totalSize/T::total_size);

             void * data = PyArray_DATA(array);

             memcpy((char*) vec.data(),data,totalSize*sizeof(typename T::Real));

             flowData->endEdit();

             return AssistPython::returnNone();
         });

        AssistPython::RegisterPyBinding()
        .add<assist::core::DataNode<T> >("get_value", "Get the value as a numpy array",
        [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
             _import_array();

             assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

             //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
             assist::core::DataNode<T> * flowData = dynamic_cast<assist::core::DataNode<T > *>(data_base);

             if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                                  core::helper::NameDecoder::decodeFullName(typeid(T)));
             T & vec = flowData->beginEdit();

             const int ND{ 1 };
             npy_intp npysize[1] = {  T::total_size };

             PyObject * obj = PyArray_SimpleNew(ND,npysize,AssistPythonType::getNpyType<typename T::Real>());
             void * pyData = PyArray_DATA((PyArrayObject*) obj);

             memcpy(pyData,vec.data(),T::total_size*sizeof(typename T::Real));

             return obj;
         });

        AssistPython::RegisterPyBinding()
                .add<assist::core::DataNode<T> >("set_value", "Set the value from a numpy array",
        [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject *
        {
            _import_array();

            auto pargs = AssistPython::parseArguments<PyArrayObject>(args);
            if (!pargs->isValid()) return AssistPython::returnError(pargs->error());

            PyArrayObject * array = pargs->get<0>();

            NPY_TYPES type = (NPY_TYPES) PyArray_TYPE(array);
            if (type != AssistPythonType::getNpyType<typename T::Real>()) {
             std::stringstream err;
             err << "Type " << type << " is incompatible with " << core::helper::NameDecoder::decodeFullName(typeid(typename T::Real));
             return AssistPython::returnError(err.str());
            }

            assist::core::BaseDataNode * data_base = AssistPython::reinterpret_self<core::BaseDataNode>(self);

            //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
            assist::core::DataNode<T > * flowData = dynamic_cast<assist::core::DataNode<T>* >(data_base);
            if (flowData == NULL) return AssistPython::returnError(std::string("Cannot cast the data as ") +
                                                              core::helper::NameDecoder::decodeFullName(typeid(assist::core::DataNode<std::vector<T> >)));

            T& vec = flowData->beginEdit();

            unsigned totalSize = PyArray_SIZE(array);
            if(totalSize!=T::total_size) return AssistPython::returnError(std::string("The vector length is different than ") +
                                                                    std::to_string(T::total_size) + std::string(" and thus cannot be pushed in ") +
                                                                    core::helper::NameDecoder::decodeFullName(typeid(T)));


            void * data = PyArray_DATA(array);

            memcpy(vec.data(),data,T::total_size*sizeof(typename T::Real));

            flowData->endEdit();

            return AssistPython::returnNone();
        });

        return *this;
    }

    operator int() { return 0; }
};

int bind_dataVecTyped = RegisterDataVecVecXxCommand()
.add<Vec3d>()
.add<Vec3f>()
.add<Vec2i>()
.add<Vec3i>()
.add<Vec4i>()
.add<Vec2u>()
.add<Vec3u>()
.add<Vec4u>()
.add<Quatd>()
.add<Rigid3d>()
.add<Vec6d>();


}
