import bpy
import bgl as gl
import gpu
from bpy.props import IntProperty, FloatProperty

import libassist_pylib as pylib
import libassist_pylib_imgui as imgui
import libassist_pylib_blender as pylib_blender

class SimpleMouseOperator(bpy.types.Operator):
    """ This operator shows the mouse location,
        this string is used for the tooltip and API docs
    """
    bl_idname = "wm.mouse_position"
    bl_label = "Mouse location"
 
    x: bpy.props.IntProperty()
    y: bpy.props.IntProperty()
    left_pressed = False
    
    def execute(self, context):
        context = bpy.context
        region = context.region
                
        context.area.x
        w = int(context.area.width)
        h = int(context.area.height-25)
        mouse_x = int(self.x-context.area.x)
        mouse_y = int((context.area.height - (self.y - context.area.y+25)))
                
        io = imgui.get_io()
        io.set_display_size(w,h)
        io.set_mouse_pos(mouse_x,mouse_y)
        io.set_font_global_scale(context.preferences.view.ui_scale)
        io.left_pressed(self.left_pressed)

        # rather then printing, use the report function,
        # this way the message appears in the header,
        #self.report({'INFO'}, "Mouse coords are %d %d -- %d %d" % (self.x, self.y, w,h) )
        
        return {'FINISHED'}
 
    def invoke(self, context, event):
        self.x = event.mouse_x
        self.y = event.mouse_y
        
        if event.type=='LEFTMOUSE':
            if event.value == 'PRESS':
                print("LEFT")
                self.left_pressed = True
            elif event.value == 'RELEASE':  
                print("RELEASE")
                self.left_pressed = False  
        return self.execute(context)
 
bpy.utils.register_class(SimpleMouseOperator)

class GlobalImgui:
    # Simple Singleton pattern, use GlobalImgui.get() rather
    # than creating your own instances of this calss
    _instance = None

    @classmethod
    def start(cls):
        if cls._instance is None:
            cls._instance = GlobalImgui()
            pylib_blender.create_window()
            bpy.types.SpaceConsole.draw_handler_add(cls._instance.draw, (bpy.types.SpaceConsole,), 'WINDOW', 'POST_PIXEL')
        return cls._instance
    
    def draw(self, CurrentSpaceType):
        # Automatically display mouse position on startup
        bpy.ops.wm.mouse_position('INVOKE_DEFAULT')
        pylib_blender.update_imgui()
        

GlobalImgui.start()



class RedrawOperator(bpy.types.Operator) :
    bl_idname = 'wm.redraw'
    bl_label = 'Redraw Scene'
    m_timer = None
        
    def modal(self, context, event):
        # Update the object with the received data.
        if event.type == 'TIMER':
            for area in bpy.context.screen.areas:
                if area.type == 'CONSOLE':
                    area.tag_redraw()

        return {'PASS_THROUGH'}


    def execute(self, context):
        self.m_timer = context.window_manager.event_timer_add(0.05, window=context.window)
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}

bpy.utils.register_class(RedrawOperator)
bpy.ops.wm.redraw('INVOKE_DEFAULT') 
