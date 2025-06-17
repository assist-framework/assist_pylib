#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/pylib/AssistPython.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/vector.h>
#include <vector>
#include <assist/pybinding/TypeConversion.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::pylib::binding {

//struct RegisterParamCommand {

//   template<typename TDATA>
//    RegisterParamCommand & add() {
//       AssistPython::RegisterCommand()
//       .add<assist::core::Params<TDATA> >("get_value", "Get an object from the graph",
//       [] (PyObject * self, PyObject * /*args*/,PyObject * /*kwds*/) -> PyObject * {
//           assist::core::BaseParams * data_base = AssistPython::reinterpret_self<core::BaseParams>(self);


//           if (data_base == NULL) return AssistPython::returnError(std::string("Cannot cast the python object as BaseParameter"));
//            //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
//            assist::core::Params<TDATA> * data = dynamic_cast<assist::core::Params<TDATA>*>(data_base);

//           if (data == NULL) return AssistPython::returnError(std::string("Cannot cast the param as ") +
//                                                      core::helper::NameDecoder::decodeFullName(typeid(TDATA)));
//           return AssistPython::makePy(data->getValue());
//       });

//       AssistPython::RegisterCommand()
//       .add<assist::core::Params<TDATA> >("set_value", "Get an object from the graph",
//       [] (PyObject * self, PyObject * args,PyObject * /*kwds*/) -> PyObject * {

//           auto pargs = AssistPython::parseArguments<TDATA>(args);
//           if (! pargs->isValid())
//               return AssistPython::returnError(pargs->error());

//           TDATA * val = pargs->template get<0>();
//           assist::core::BaseParams * data_base = AssistPython::reinterpret_self<core::BaseParams>(self);

//           if (data_base == NULL) return AssistPython::returnError(std::string("Cannot cast the python object as BaseParameter"));

//            //Passing directly to a reinterpret_cast doesn't work properly, the resulting point is misplaced.
//            assist::core::Params<TDATA> * data = dynamic_cast<assist::core::Params<TDATA>*>(data_base);
//           if (data == NULL) return AssistPython::returnError(std::string("Cannot cast the param as ") +
//                                                             core::helper::NameDecoder::decodeFullName(typeid(TDATA)));

//            data->setValue(*val);
//           return AssistPython::returnNone();
//       });

//       return *this;
//   }

//   operator int() { return 0; }
//};

//int bind_paramsTyped = RegisterParamCommand()
//.add<bool>()
//.add<int>()
//.add<long>()
//.add<float>()
//.add<double>()
//.add<unsigned>()
//.add<std::string>();


}
