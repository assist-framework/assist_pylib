import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general

CTX=pylib.root()

intVal = CTX.get_data("DataInt").get_value()
print("Current int value : " + str(intVal))
CTX.get_data("DataInt").set_value(intVal + 1)
print("Updated int value : " + str(CTX.get_data("DataInt").get_value()))
print(" ")
