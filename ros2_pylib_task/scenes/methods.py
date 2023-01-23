import sys
import numpy
import libros2_pylib as pylib
import libros2_pybinding_general as pybinding_general

incr = 0
CTX=pylib.root()

def method():
    global incr, CTX

    intVal = CTX.get_data("DataInt").get_value()
    print("Current int value : " + str(intVal))
    CTX.get_data("DataInt").set_value(intVal + 1)
    print("Updated int value : " + str(CTX.get_data("DataInt").get_value()))
    print(" ")

    floatVal = CTX.get_data("DataFloat").get_value()
    print("Current float value : " + str(floatVal))
    CTX.get_data("DataFloat").set_value(floatVal + 0.1)
    print("Updated float value : " + str(CTX.get_data("DataFloat").get_value()))
    print(" ")

    doubleVal = CTX.get_data("DataDouble").get_value()
    print("Current double value : " + str(doubleVal))
    CTX.get_data("DataDouble").set_value(doubleVal + 0.1)
    print("Updated double value : " + str(CTX.get_data("DataDouble").get_value()))
    print(" ")

    stringVal = CTX.get_data("DataString").get_value()
    print("Current string value : " + stringVal)
    CTX.get_data("DataString").set_value(stringVal + " a")
    print("Updated string value : " + str(CTX.get_data("DataString").get_value()))
    print(" ")

    boolVal = CTX.get_data("DataBool").get_value()
    print("Current bool value : " + str(boolVal))
    CTX.get_data("DataBool").set_value(not(boolVal))
    print("Updated bool value : " + str(CTX.get_data("DataBool").get_value()))
    print(" ")

    unsignedVal = CTX.get_data("DataUnsigned").get_value()
    print("Current unsigned value : " + str(unsignedVal))
    CTX.get_data("DataUnsigned").set_value((unsignedVal + 1))
    print("Updated unsigned value : " + str(CTX.get_data("DataUnsigned").get_value()))
    print(" ")

    vectorIntVal = CTX.get_data("DataVectorInt").get_value()
    print("Current vector int value : " + str(vectorIntVal))
    CTX.get_data("DataVectorInt").set_value(numpy.intc(numpy.append(vectorIntVal , -2)))
    print("Updated vector int value : " + str(CTX.get_data("DataVectorInt").get_value()))
    print(" ")

    vectorUnsignedVal = CTX.get_data("DataVecUnsigned").get_value()
    print("Current vector unsigned value : " + str(vectorUnsignedVal))
    CTX.get_data("DataVecUnsigned").set_value(numpy.uintc(numpy.append(vectorUnsignedVal , 2)))
    print("Updated vector unsigned value : " + str(CTX.get_data("DataVecUnsigned").get_value()))
    print(" ")

    vectorDoubleVal = CTX.get_data("DataVecDouble").get_value()
    print("Current vector double value : " + str(vectorDoubleVal))
    CTX.get_data("DataVecDouble").set_value(numpy.append(vectorDoubleVal , 2.1))
    print("Updated vector double value : " + str(CTX.get_data("DataVecDouble").get_value()))
    print(" ")

    vectorFloatVal = CTX.get_data("DataVecFloat").get_value()
    print("Current vector float value : " + str(vectorFloatVal))
    CTX.get_data("DataVecFloat").set_value(numpy.single(numpy.append(vectorFloatVal , 2.1)))
    print("Updated vector float value : " + str(CTX.get_data("DataVecFloat").get_value()))
    print(" ")

    vectorVec3dVal = CTX.get_data("DataVecVec3d").get_value()
    print("Current vector Vec3d value : " + str(vectorVec3dVal))
    # CTX.get_data("DataVecVec3d").set_value(numpy.single(numpy.append(vectorFloatVal)))
    # print("Updated vector Vec3d value : " + str(CTX.get_data("DataVecVec3d").get_value()))
    print(" ")
    print("-----------------------------------------------------------------")
    print(" ")


    return

