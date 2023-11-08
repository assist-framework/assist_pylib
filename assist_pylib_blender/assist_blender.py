import bpy
import libassist_pylib as pylib
import libassist_pylib_blender as pylib_blender

#Calling menu operator
class AssistMenuOperator(bpy.types.Operator):
    bl_idname = 'assist.menu'
    bl_label = 'assist menu'
    
    function_call: bpy.props.StringProperty(
        name = 'function_call',
        default = 'no_value'
    )
        
    def execute(self, context):
        pylib_blender.execute_menu(self.function_call)
        return {'FINISHED'}
            
#Specific modal in blender to catch event (mouse/keyboard)
class AssistMouseKeyOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "assist.mouskey"
    bl_label = "Catch Mouse/Key for imgui"

    def __del__(self):
        pylib_blender.stop()
  
    def modal(self, context, event): 
        if pylib_blender.blender_modal(event) : return {'RUNNING_MODAL'}
        else : return {'PASS_THROUGH'}

    def invoke(self, context, event):        
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}

#Display menu callback
class VIEW3D_MT_menu(bpy.types.Menu):
    bl_label = "Assist"

    def draw(self, context):
        pylib_blender.draw_menu(self)
        #self.layout.operator("assist.menu")
        
    def addmenu_callback(self, context):
        self.layout.menu("VIEW3D_MT_menu")     
    
#Store the driver in blender so that if the script is re-executed is will not re-run over previous
if not "_AssistDriver_" in bpy.app.driver_namespace:
    pylib_blender.init_blender(bpy)
    
    #Add operator for mouse handling
    bpy.utils.register_class(AssistMouseKeyOperator)
    bpy.ops.assist.mouskey('INVOKE_DEFAULT')
    
    bpy.utils.register_class(AssistMenuOperator)
    bpy.utils.register_class(VIEW3D_MT_menu)
    bpy.types.VIEW3D_MT_editor_menus.append(VIEW3D_MT_menu.addmenu_callback)
    
    bpy.app.driver_namespace["_AssistDriver_"] = True #No load driver anymore
