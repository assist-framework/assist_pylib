import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general

incr = 0
pylib.start()
CTX=pylib.root()

def method():
    global incr

    print(CTX.get_data("DataNode94825459103680").get_value())

