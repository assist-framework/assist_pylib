#include <assist/pylib/LinkFactory.h>

namespace assist::core {

static LinkFactory * s_instance = NULL;

LinkFactory* LinkFactory::getInstance() {
    if (s_instance == NULL) s_instance = new LinkFactory();
    return s_instance;
}


int LinkFactoryClass = LinkRegisterFactory("Component to load a python file in the python interpretor")
.add<int>();

}
