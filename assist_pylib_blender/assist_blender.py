import bpy
import bgl as gl
import gpu
from bpy.props import IntProperty, FloatProperty
import numpy

import libassist_pylib as pylib
import libassist_pylib_imgui as imgui
import libassist_pylib_blender as pylib_blender

class GlobalImgui:
    # Simple Singleton pattern, use GlobalImgui.get() rather
    # than creating your own instances of this calss
    _instance = None

    window_width = 0
    window_height = 0
    mouse_x = 0
    mouse_y = 0
    mouse_left_pressed = False
    mouse_right_pressed = False
    mouse_middle_pressed = False
    ui_scale = 1.0
    mouse_wheel = 0
    keys = numpy.zeros(652, dtype=numpy.int32)
    
    @classmethod
    def get(cls):
        if cls._instance is None:
            cls._instance = GlobalImgui()
            cls._instance.init()            
        return cls._instance
    
    def init(self):
        pylib_blender.create_window()
        bpy.types.SpaceConsole.draw_handler_add(self.draw, (bpy.types.SpaceConsole,), 'WINDOW', 'POST_PIXEL')        
    
    def draw(self, CurrentSpaceType):
        io = imgui.get_io()
        io.set_display_size(self.window_width,self.window_height)
        io.set_mouse_pos(self.mouse_x,self.mouse_y)
        io.set_font_global_scale(self.ui_scale)
        io.mouse_state(self.mouse_left_pressed, self.mouse_right_pressed, self.mouse_middle_pressed)
        io.mouse_wheel(self.mouse_wheel)
        io.set_keys(self.keys)
        self.mouse_wheel = 0
        
        pylib_blender.update_imgui()
        
        #print("Mouse coords are",self.mouse_x,self.mouse_y)
        
class ModalOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.modal_operator"
    bl_label = "Simple Modal Operator"

    def testKey(self, GUI, event, EV_TYPE, IMGUI_KEY):
        if event.type==EV_TYPE:
            if event.value == 'PRESS':
                GUI.keys[IMGUI_KEY] = 1
            else:
                GUI.keys[IMGUI_KEY] = 0
                
    def redraw(self, GUI, area, event):
        
        if event.type=='LEFTMOUSE':
            if event.value == 'PRESS':
                GUI.mouse_left_pressed = True
            elif event.value == 'RELEASE':  
                GUI.mouse_left_pressed = False  
        elif event.type=='RIGHTMOUSE':
            if event.value == 'PRESS':
                GUI.mouse_right_pressed = True
            elif event.value == 'RELEASE':  
                GUI.mouse_right_pressed = False 
        elif event.type=='MIDDLEMOUSE': 
            if event.value == 'PRESS':
                GUI.mouse_middle_pressed = True
            elif event.value == 'RELEASE':  
                GUI.mouse_middle_pressed = False 
        elif event.type=='WHEELUPMOUSE': 
            GUI.mouse_wheel = 1
        elif event.type=='WHEELDOWNMOUSE':
            GUI.mouse_wheel = -1
        elif event.type == 'TIMER':
            area.tag_redraw()
            
        x = event.mouse_x
        y = event.mouse_y            
        GUI.ui_scale = bpy.context.preferences.view.ui_scale
        GUI.window_width = int(area.width)
        GUI.window_height = int(area.height-25)
        GUI.mouse_x = int(x-area.x)
        GUI.mouse_y = int((area.height - (y - area.y+25)))
        
        #Test keys only if we are inside the window (the return true/false also block blender-clicks when mouse is on imgui
        if GUI.mouse_x>0 and GUI.mouse_x<area.x+area.width and GUI.mouse_y>0 and GUI.mouse_y<GUI.window_height:
            self.testKey(GUI,event,'A',65)
            self.testKey(GUI,event,'B',66)
            self.testKey(GUI,event,'C',67)
            self.testKey(GUI,event,'D',68)
            
            self.testKey(GUI,event,'ZERO',536)
            
            return True
        return False

    def modal(self, context, event):
        # Update the object with the received data.
        for area in bpy.context.screen.areas:
            if area.type == 'CONSOLE':
                GUI = GlobalImgui.get()
                INSIDE = self.redraw(GUI, area,event)
                if INSIDE:
                    return {'RUNNING_MODAL'}
        
        return {'PASS_THROUGH'}

    def invoke(self, context, event):
        self.m_timer = context.window_manager.event_timer_add(0.02, window=context.window)
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}
    
    
bpy.utils.register_class(ModalOperator)
bpy.ops.object.modal_operator('INVOKE_DEFAULT')