import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general

incr = 0
CTX=pylib.root()



vectorFloatVal = CTX.get_data("PositionObjective").get_value()
print("Current objective function : " + str(vectorFloatVal))
print(" ")