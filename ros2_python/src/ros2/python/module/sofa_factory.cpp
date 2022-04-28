#include <ros2/python/module/sofa_commands.h>

namespace sofa {

namespace sofaterminal {

PyObject* sofa_factory(PyObject */*self*/, PyObject */*args*/) {
    SofaPython::FactoryType & factory = SofaPython::getFactory();

    for (auto it = factory.cbegin();it!=factory.cend();it++) {
        std::cout << it->second.name << std::endl;

        for (auto it2 = it->second.map.cbegin();it2!=it->second.map.cend();it2++) {
            std::cout << "- " << it2->first << " : " << it2->second.help << std::endl;;
        }

        std::cout << std::endl;
    }

    return SofaPython::returnNone();
}

}

}
