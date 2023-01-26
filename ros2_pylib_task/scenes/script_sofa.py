import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general
import libros2_pybinding_sofa as pybinding_sofa

incr = 0
CTX=pylib.root()
SIMU = CTX.get_data("SofaSimulation")
SOFA = SIMU.get_sofa_root()

# OBJ = SOFA.getObject("/FEM/TrajectoryInterpolationGeometry")
# DATA = OBJ.get_data("auto")
# DATA.set_value(not(DATA.get_value()))

# print("Auto value : " + str(DATA.get_value()))


vectorFloatVal = CTX.get_data("PositionObjective").get_value()
print("Current objective function : " + str(vectorFloatVal))
print(" ")