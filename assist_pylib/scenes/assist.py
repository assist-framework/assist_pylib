import sys
import time
import libassist_pylib as pylib
import libassist_pylib_imgui as pylib_imgui
import libassist_pylib_glfw as pylib_glfw
import libassist_pylib_node_editor as pylib_node_editor

# pylib.load_library("assist_imgui")
# pylib.load_library("assist_glfw")
# pylib.load_library("assist_node-editor")

MW = pylib_glfw.create_window()

MW.add_custom_gui(pylib_imgui.create_gui("NodeView",name='NodeView'))
 
C = pylib_core.get_context()

RT = C.create_node("RTScheduler",name="Toto")
F = C.create_node("PyExecuteFunction",name="fct",function="print('toto')")

pylib_node_editor.get_gui(F).set_position(500,20)

RT.signal.connect(F.signal)

start = time.monotonic()
called = False
while True:
    pylib.step()
    
    if not called and time.monotonic() - start >= 1.0:
        C.delete_node(RT)
        called = True  # pour ne plus jamais l'appeler
