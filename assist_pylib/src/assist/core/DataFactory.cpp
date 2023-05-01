#include <assist/core/DataFactory.h>

namespace assist::core {

static DataFactory * s_instance = NULL;

DataFactory* DataFactory::getInstance() {
    if (s_instance == NULL) s_instance = new DataFactory();
    return s_instance;
}


int DataFactoryClass = DataRegisterFactory("Component to load a python file in the python interpretor")
.add<int>();

}
