import bpy
import bmesh
import libassist_pylib as pylib
import libassist_pylib_blender as pylib_blender
import sys

#Specific modal in blender to catch event (mouse/keyboard)
class MouseKeyOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.mouskey_operator"
    bl_label = "Catch Mouse/Key for imgui"

    def modal(self, context, event): 
        print(bpy.context.scene.collection["Assist_scene"])
        sys.stdout.flush()
        if pylib_blender.blender_modal(event) : return {'RUNNING_MODAL'}
        else : return {'PASS_THROUGH'}

    def invoke(self, context, event):
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}


#Store the driver in blender so that if the script is re-executed is will not re-run over previous
if not "_AssistDriver_" in bpy.app.driver_namespace:
    pylib_blender.init_blender(bpy)
        
    #Add operator for mouse handling
    bpy.utils.register_class(MouseKeyOperator)
    bpy.ops.object.mouskey_operator('INVOKE_DEFAULT')
    
    bpy.app.driver_namespace["_AssistDriver_"] = True #No load driver anymore
