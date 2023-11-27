import bpy
import sys
import os

def load_assist():
    import libassist_pylib as pylib
    import libassist_pylib_blender as libassist_pylib_blender
    libassist_pylib_blender.init_blender(bpy)

class ExportSomeData(bpy.types.Operator):
    """Test exporter which just writes hello world"""
    bl_idname = "export.some_data"
    bl_label = "Open"

    filepath: bpy.props.StringProperty(subtype="DIR_PATH")

    def execute(self, context):
        print(os.path.dirname(self.filepath))
        sys.path.append(os.path.dirname(self.filepath))
        load_assist()        
        return {'FINISHED'}

    def invoke(self, context, event):
        context.window_manager.fileselect_add(self)
        return {'RUNNING_MODAL'}

# test call
try:
    load_assist()
except ImportError:
    bpy.utils.register_class(ExportSomeData)
    bpy.ops.export.some_data('INVOKE_DEFAULT')
    
    




#class DialogOperator(bpy.types.Operator):
    #bl_idname = "object.dialog_operator"
    #bl_label = "Simple Dialog Operator"


    ##my_float: bpy.props.FloatProperty(name="Some Floating Point")
    ##my_bool: bpy.props.BoolProperty(name="Toggle Option")
    ##my_string: bpy.props.StringProperty(name="String Value")
    #inFilePath: bpy.props.StringProperty(name="input file", subtype="FILE_PATH")
    ##outFilePrefix: bpy.props.StringProperty(name="out prefix", subtype="FILE_PATH")
        
    #def execute(self, context):
        #print("POPO",self.inFilePath)
        #return {'FINISHED'}

    #def invoke(self, context, event):
        #wm = context.window_manager
        #return wm.invoke_props_dialog(self)

#bpy.utils.register_class(DialogOperator)

#bpy.ops.object.dialog_operator('INVOKE_DEFAULT')

#print(bpy.app.binary_path)

#import bpy
#import addon_utils



##addon_utils.paths().append("/home/hadrien/travail/icube-forge.unistra.fr/assist/assist_config/build-hadrien-Desktop-RelWithDebInfo/install/lib/")

#print(addon_utils.paths())