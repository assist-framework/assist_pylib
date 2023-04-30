#include <assist/pylib/PyDataFactory.h>

namespace assist::pylib {

static PyDataFactory * s_instance = NULL;

PyDataFactory* PyDataFactory::getInstance() {
    if (s_instance == NULL) s_instance = new PyDataFactory();
    return s_instance;
}



}
