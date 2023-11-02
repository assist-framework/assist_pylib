import bpy
import bgl as gl
import gpu
from bpy.props import IntProperty, FloatProperty
import numpy
import bmesh
import sys

import libassist_pylib as pylib
import libassist_pylib_imgui as pylib_imgui
import libassist_pylib_blender as pylib_blender

def assist_get_object(NAME):
    for obj in bpy.context.scene.objects:
        if obj.name == NAME:
            return obj
    return None

def assist_create_object(NAME):
    mesh_data = bpy.data.meshes.new(NAME)
    mesh_data.update()

    obj = bpy.data.objects.new(NAME, mesh_data)
    scene = bpy.context.scene
    bpy.context.collection.objects.link(obj)
    return obj

def assist_delete_object(OBJ):
    bpy.context.collection.objects.unlink(OBJ)

def assist_rename_object(OBJ,NAME):
    OBJ.name = NAME

def assist_set_pos_to_blender(OBJ,POS):
    mesh=OBJ.data
    if len(mesh.vertices)*3 == len(POS):
        mesh.vertices.foreach_set('co',POS)
    else :
        mesh.clear_geometry()
        pos_sz=int(len(POS)/3)
        pos = numpy.reshape(POS, (pos_sz, 3)).tolist()
        mesh.from_pydata(pos, [], [])
        mesh.update()
        
    OBJ.update_tag(refresh={'DATA'})

def redraw_imgui():
    backend = pylib_blender.get_backend()
    
    for area in bpy.context.screen.areas:
        if area.type == 'CONSOLE':
            area.tag_redraw()
        
    return backend.imgui_frequency()

#post drawing of assist by blender
#This is only called by blender if a console (Asssist) is visible
def blender_post_draw_assist(CurrentSpaceType):
    backend = pylib_blender.get_backend()
    backend.draw_imgui()
    bpy.context.scene.collection["Assist_scene"] = backend.get_scene_path()

def init_assist():
    backend = pylib_blender.get_backend()
    backend.set_create_object_func(assist_create_object)
    backend.set_get_object_func(assist_get_object)
    backend.set_delete_object_func(assist_delete_object)
    backend.set_rename_object_func(assist_rename_object)
    backend.set_pos_to_blender_func(assist_set_pos_to_blender)
    backend.init()
            
    if "Assist_scene" in bpy.context.scene.collection:            
        backend.load_scene(bpy.context.scene.collection["Assist_scene"])

def redraw_blender():
    backend = pylib_blender.get_backend()
    
    for area in bpy.context.screen.areas:
        if area.type == 'VIEW_3D':
            backend.update_mesh()
            area.tag_redraw()
            print("Blender")
            sys.stdout.flush()
    
    return backend.blender_frequency()



#Specific modal in blender to catch event (mouse/keyboard)
class MouseKeyOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.mouskey_operator"
    bl_label = "Catch Mouse/Key for imgui"

    def testKey(self, GUI, event, EV_TYPE, IMGUI_KEY):
        if event.type==EV_TYPE:
            if event.value == 'PRESS': GUI.keys_imgui[IMGUI_KEY] = True
            else: keys_imgui[IMGUI_KEY] = False
            return True
        return False

    def getImGuiArea(self):
        for area in bpy.context.screen.areas:
            if area.type == 'CONSOLE':
                return area
        return None
    
    def modal(self, context, event):    
        #Test is area is displayed
        area = self.getImGuiArea()        
        if area==None : 
            return {'PASS_THROUGH'}
        
        
        backend = pylib_blender.get_backend()
        
        backend.set_font_global_scale(bpy.context.preferences.view.ui_scale)
        
        window_width = int(area.width)
        window_height = int(area.height-25)
        backend.set_display_size(window_width,window_height)
        
        mouse_x = int(event.mouse_x - area.x)
        mouse_y = int((area.height - (event.mouse_y - area.y+25)))
        backend.set_mouse_pos(mouse_x,mouse_y)
        
        INSIDE = mouse_x>0 and mouse_x<area.x+area.width and mouse_y>0 and mouse_y<window_height
        
        if event.type=='LEFTMOUSE':
            if event.value == 'PRESS': backend.mouse_left(True)
            elif event.value == 'RELEASE': backend.mouse_left(False)
            
            if INSIDE: return {'RUNNING_MODAL'}
            else : return {'PASS_THROUGH'}
        elif event.type=='RIGHTMOUSE':
            if event.value == 'PRESS': backend.mouse_right(True)
            elif event.value == 'RELEASE': backend.mouse_right(False)
            
            if INSIDE: return {'RUNNING_MODAL'}
            else : return {'PASS_THROUGH'}
        elif event.type=='MIDDLEMOUSE':
            if event.value == 'PRESS': backend.mouse_middle(True)
            elif event.value == 'RELEASE': backend.mouse_middle(False)
            
            if INSIDE: return {'RUNNING_MODAL'}
            else : return {'PASS_THROUGH'}
        elif event.type=='WHEELUPMOUSE':
            backend.mouse_wheel(1)
            
            if INSIDE: return {'RUNNING_MODAL'}
            else : return {'PASS_THROUGH'}
        elif event.type=='WHEELDOWNMOUSE':
            backend.mouse_wheel(-1)
            
            if INSIDE: return {'RUNNING_MODAL'}
            else: return {'PASS_THROUGH'}
                
        #Test keys only if we are inside the window (the return true/false also block blender-clicks when mouse is on imgui
        if INSIDE:  
            bpy.context.window.cursor_modal_set("DEFAULT")    
            
            PRESSED = (event.value == 'PRESS')
            
            if event.unicode:                
                char = ord(event.unicode)
                if 0 < char < 512: 
                    backend.setInputKey(char, PRESSED)         
                            
            
            if event.type == 'TAB': backend.setInputKey(512, PRESSED)    
            elif event.type == 'LEFT_ARROW': backend.setInputKey(513, PRESSED)
            elif event.type == 'RIGHT_ARROW': backend.setInputKey(514, PRESSED)
            elif event.type == 'UP_ARROW': backend.setInputKey(515, PRESSED)
            elif event.type == 'DOWN_ARROW': backend.setInputKey(516, PRESSED)

            elif event.type == 'PAGE_UP': backend.setInputKey(517, PRESSED)
            elif event.type == 'PAGE_DOWN': backend.setInputKey(518, PRESSED)                
            elif event.type == 'HOME': backend.setInputKey(519, PRESSED)
            elif event.type == 'END': backend.setInputKey(520, PRESSED)

            elif event.type == 'INSERT': backend.setInputKey(521, PRESSED)
            elif event.type == 'DEL': backend.setInputKey(522, PRESSED)

            elif event.type == 'BACK_SPACE': backend.setInputKey(523, PRESSED)
            elif event.type == 'SPACE': backend.setInputKey(524, PRESSED)
            elif event.type == 'RET': backend.setInputKey(525, PRESSED)
            elif event.type == 'ESC': backend.setInputKey(526, PRESSED)                
                            
            elif event.type == 'LEFT_CTRL': backend.setInputKey(527, PRESSED)
            elif event.type == 'LEFT_SHIFT': backend.setInputKey(528, PRESSED)
            elif event.type == 'LEFT_ALT': backend.setInputKey(529, PRESSED)                

            elif event.type == 'RIGHT_CTRL': backend.setInputKey(531, PRESSED)
            elif event.type == 'RIGHT_SHIFT': backend.setInputKey(532, PRESSED)                
            elif event.type == 'RIGHT_ALT': backend.setInputKey(533, PRESSED)                                
            elif event.type == 'OSKEY': backend.setInputKey(535, PRESSED)

            elif event.type == 'ZERO': backend.setInputKey(536, PRESSED)
            elif event.type == 'ONE': backend.setInputKey(537, PRESSED)
            elif event.type == 'TWO': backend.setInputKey(538, PRESSED)
            elif event.type == 'THREE': backend.setInputKey(539, PRESSED)
            elif event.type == 'FOUR': backend.setInputKey(540, PRESSED)
            elif event.type == 'FIVE': backend.setInputKey(541, PRESSED)
            elif event.type == 'SIX': backend.setInputKey(542, PRESSED)
            elif event.type == 'SEVEN': backend.setInputKey(543, PRESSED)
            elif event.type == 'EIGHT': backend.setInputKey(544, PRESSED)
            elif event.type == 'NINE': backend.setInputKey(545, PRESSED)

            elif event.type == 'A': backend.setInputKey(546, PRESSED)
            elif event.type == 'B': backend.setInputKey(547, PRESSED)
            elif event.type == 'C': backend.setInputKey(548, PRESSED)
            elif event.type == 'D': backend.setInputKey(549, PRESSED)
            elif event.type == 'E': backend.setInputKey(550, PRESSED)
            elif event.type == 'F': backend.setInputKey(551, PRESSED)
            elif event.type == 'G': backend.setInputKey(552, PRESSED)
            elif event.type == 'H': backend.setInputKey(553, PRESSED)
            elif event.type == 'I': backend.setInputKey(554, PRESSED)
            elif event.type == 'J': backend.setInputKey(555, PRESSED)
            elif event.type == 'K': backend.setInputKey(556, PRESSED)
            elif event.type == 'L': backend.setInputKey(557, PRESSED)
            elif event.type == 'M': backend.setInputKey(558, PRESSED)
            elif event.type == 'N': backend.setInputKey(559, PRESSED)
            elif event.type == 'O': backend.setInputKey(560, PRESSED)
            elif event.type == 'P': backend.setInputKey(561, PRESSED)
            elif event.type == 'Q': backend.setInputKey(562, PRESSED)
            elif event.type == 'R': backend.setInputKey(563, PRESSED)
            elif event.type == 'S': backend.setInputKey(564, PRESSED)
            elif event.type == 'T': backend.setInputKey(565, PRESSED)
            elif event.type == 'U': backend.setInputKey(566, PRESSED)
            elif event.type == 'V': backend.setInputKey(567, PRESSED)
            elif event.type == 'W': backend.setInputKey(568, PRESSED)
            elif event.type == 'X': backend.setInputKey(569, PRESSED)
            elif event.type == 'Y': backend.setInputKey(570, PRESSED)
            elif event.type == 'Z': backend.setInputKey(571, PRESSED)

            elif event.type == 'NUMPAD_0': backend.setInputKey(600, PRESSED)
            elif event.type == 'NUMPAD_1': backend.setInputKey(601, PRESSED)
            elif event.type == 'NUMPAD_2': backend.setInputKey(602, PRESSED)
            elif event.type == 'NUMPAD_3': backend.setInputKey(603, PRESSED)
            elif event.type == 'NUMPAD_4': backend.setInputKey(604, PRESSED)
            elif event.type == 'NUMPAD_5': backend.setInputKey(605, PRESSED)
            elif event.type == 'NUMPAD_6': backend.setInputKey(606, PRESSED)
            elif event.type == 'NUMPAD_7': backend.setInputKey(607, PRESSED)
            elif event.type == 'NUMPAD_8': backend.setInputKey(608, PRESSED)
            elif event.type == 'NUMPAD_9': backend.setInputKey(609, PRESSED)
            
            return {'RUNNING_MODAL'}
        
        return {'PASS_THROUGH'}

    def invoke(self, context, event):
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}

class AssistDriver:
    
    def __init__(self):                
        init_assist()
        
        #Set blender callback for post rendering of console ==> call imgui
        bpy.types.SpaceConsole.draw_handler_add(blender_post_draw_assist, (bpy.types.SpaceConsole,), 'WINDOW', 'POST_PIXEL')
        
        #Add operator for mouse handling
        bpy.utils.register_class(MouseKeyOperator)
        bpy.ops.object.mouskey_operator('INVOKE_DEFAULT')

        #Add timers to refresh imgui and blender scenes
        bpy.app.timers.register(redraw_imgui)
        bpy.app.timers.register(redraw_blender)
        
    def __del__(self):
        print("DESTRUCTOR")
        sys.stdout.flush()
        
#Store the driver in blender so that if the script is re-executed is will not re-run over previous
if "_AssistDriver_" in bpy.app.driver_namespace:
    bpy.app.driver_namespace["_AssistDriver_"].stop()
    
else:
    bpy.app.driver_namespace["_AssistDriver_"] =  AssistDriver()    