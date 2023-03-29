import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general
import libros2_pybinding_sofa as pybinding_sofa




def main():

    CTX=pylib.root()
    CTX.load_xml("sofaStandAlone.flow")
    SIMU = CTX.get_data("SofaSimulation")
    SOFA = SIMU.get_sofa_root()
    # SOFAROOT = SOFA.getContext('/')

    while(1):
        SIMU.step()
        print(SOFA.getTime())



if __name__=="__main__" :
    main()