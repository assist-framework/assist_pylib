import bpy
import bgl as gl
import numpy
import bmesh
import sys

import libassist_pylib as pylib
import libassist_pylib_blender as pylib_blender

AssistArea = None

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
    for obj in bpy.context.scene.objects:
        if obj == OBJ:
            obj.name = NAME
            return
    print("OBJECT NOT FOUND")

def assist_set_topo_to_blender(OBJ,POS,TOPO):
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
    global AssistArea
    
    backend = pylib_blender.get_backend()
    
    for area in bpy.context.screen.areas:
        if area.type == 'CONSOLE':
            AssistArea = area
            AssistArea.tag_redraw()
            return backend.imgui_frequency()
       
    AssistArea = None    
    return backend.imgui_frequency()

#post drawing of assist by blender
#This is only called by blender if a console (Asssist) is visible
def blender_post_draw_assist(CurrentSpaceType):
    if AssistArea == None : return
    
    backend = pylib_blender.get_backend()    
    backend.set_font_global_scale(bpy.context.preferences.view.ui_scale)
    window_width = int(AssistArea.width)
    window_height = int(AssistArea.height-25)
    backend.set_display_size(window_width,window_height)  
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
    
    return backend.blender_frequency()



#Specific modal in blender to catch event (mouse/keyboard)
class MouseKeyOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.mouskey_operator"
    bl_label = "Catch Mouse/Key for imgui"

    def modal(self, context, event): 
        bpy.context.window.cursor_modal_set("DEFAULT")  
        #Test is area is displayed
        if AssistArea==None : return {'PASS_THROUGH'}
                
        backend = pylib_blender.get_backend()
        mouse_x = int(event.mouse_x - AssistArea.x)
        mouse_y = int((AssistArea.height - (event.mouse_y - AssistArea.y+25)))
        backend.set_mouse_pos(mouse_x,mouse_y)
        
        MouseOnAssist = mouse_x>0 and mouse_x<AssistArea.x+AssistArea.width and mouse_y>0 and mouse_y<int(AssistArea.height-25)
        
        if event.type=='LEFTMOUSE':
            if event.value == 'PRESS': backend.mouse_left(True)
            elif event.value == 'RELEASE': backend.mouse_left(False)
        elif event.type=='RIGHTMOUSE':
            if event.value == 'PRESS': backend.mouse_right(True)
            elif event.value == 'RELEASE': backend.mouse_right(False)
        elif event.type=='MIDDLEMOUSE':
            if event.value == 'PRESS': backend.mouse_middle(True)
            elif event.value == 'RELEASE': backend.mouse_middle(False)
                
        #Test keys only if we are inside the window (the return true/false also block blender-clicks when mouse is on imgui
        if MouseOnAssist:
            if event.unicode:                
                char = ord(event.unicode)
                if 0 < char < 512: 
                    backend.setInputKey(char, True)  

            if event.type=='LEFTMOUSE': return {'RUNNING_MODAL'}
            elif event.type=='RIGHTMOUSE': return {'RUNNING_MODAL'}
            elif event.type=='MIDDLEMOUSE': return {'RUNNING_MODAL'}
            elif event.type=='WHEELUPMOUSE': backend.mouse_wheel(1)
            elif event.type=='WHEELDOWNMOUSE': backend.mouse_wheel(-1)
            elif event.type == 'TAB' : backend.setInputKey(512, event.value == 'PRESS')
            elif event.type == 'LEFT_ARROW' : backend.setInputKey(513, event.value == 'PRESS')
            elif event.type == 'RIGHT_ARROW' : backend.setInputKey(514, event.value == 'PRESS')
            elif event.type == 'UP_ARROW' : backend.setInputKey(515, event.value == 'PRESS')
            elif event.type == 'DOWN_ARROW' : backend.setInputKey(516, event.value == 'PRESS')

            elif event.type == 'PAGE_UP' : backend.setInputKey(517, event.value == 'PRESS')
            elif event.type == 'PAGE_DOWN' : backend.setInputKey(518, event.value == 'PRESS')
            elif event.type == 'HOME' : backend.setInputKey(519, event.value == 'PRESS')
            elif event.type == 'END' : backend.setInputKey(520, event.value == 'PRESS')

            elif event.type == 'INSERT' : backend.setInputKey(521, event.value == 'PRESS')
            elif event.type == 'DEL' : backend.setInputKey(522, event.value == 'PRESS')

            elif event.type == 'BACK_SPACE' : backend.setInputKey(523, event.value == 'PRESS')
            elif event.type == 'SPACE' : backend.setInputKey(524, event.value == 'PRESS')
            elif event.type == 'RET' : backend.setInputKey(525, event.value == 'PRESS')
            elif event.type == 'ESC' : backend.setInputKey(526, event.value == 'PRESS')
                            
            elif event.type == 'LEFT_CTRL' : backend.setInputKey(527, event.value == 'PRESS')
            elif event.type == 'LEFT_SHIFT' : backend.setInputKey(528, event.value == 'PRESS')
            elif event.type == 'LEFT_ALT' : backend.setInputKey(529, event.value == 'PRESS')

            elif event.type == 'RIGHT_CTRL' : backend.setInputKey(531, event.value == 'PRESS')
            elif event.type == 'RIGHT_SHIFT' : backend.setInputKey(532, event.value == 'PRESS')
            elif event.type == 'RIGHT_ALT' : backend.setInputKey(533, event.value == 'PRESS')
            elif event.type == 'OSKEY' : backend.setInputKey(535, event.value == 'PRESS')

            elif event.type == 'ZERO' : backend.setInputKey(536, event.value == 'PRESS')
            elif event.type == 'ONE' : backend.setInputKey(537, event.value == 'PRESS')
            elif event.type == 'TWO' : backend.setInputKey(538, event.value == 'PRESS')
            elif event.type == 'THREE' : backend.setInputKey(539, event.value == 'PRESS')
            elif event.type == 'FOUR' : backend.setInputKey(540, event.value == 'PRESS')
            elif event.type == 'FIVE' : backend.setInputKey(541, event.value == 'PRESS')
            elif event.type == 'SIX' : backend.setInputKey(542, event.value == 'PRESS')
            elif event.type == 'SEVEN' : backend.setInputKey(543, event.value == 'PRESS')
            elif event.type == 'EIGHT' : backend.setInputKey(544, event.value == 'PRESS')
            elif event.type == 'NINE' : backend.setInputKey(545, event.value == 'PRESS')

            elif event.type == 'A' : backend.setInputKey(546, event.value == 'PRESS')
            elif event.type == 'B' : backend.setInputKey(547, event.value == 'PRESS')
            elif event.type == 'C' : backend.setInputKey(548, event.value == 'PRESS')
            elif event.type == 'D' : backend.setInputKey(549, event.value == 'PRESS')
            elif event.type == 'E' : backend.setInputKey(550, event.value == 'PRESS')
            elif event.type == 'F' : backend.setInputKey(551, event.value == 'PRESS')
            elif event.type == 'G' : backend.setInputKey(552, event.value == 'PRESS')
            elif event.type == 'H' : backend.setInputKey(553, event.value == 'PRESS')
            elif event.type == 'I' : backend.setInputKey(554, event.value == 'PRESS')
            elif event.type == 'J' : backend.setInputKey(555, event.value == 'PRESS')
            elif event.type == 'K' : backend.setInputKey(556, event.value == 'PRESS')
            elif event.type == 'L' : backend.setInputKey(557, event.value == 'PRESS')
            elif event.type == 'M' : backend.setInputKey(558, event.value == 'PRESS')
            elif event.type == 'N' : backend.setInputKey(559, event.value == 'PRESS')
            elif event.type == 'O' : backend.setInputKey(560, event.value == 'PRESS')
            elif event.type == 'P' : backend.setInputKey(561, event.value == 'PRESS')
            elif event.type == 'Q' : backend.setInputKey(562, event.value == 'PRESS')
            elif event.type == 'R' : backend.setInputKey(563, event.value == 'PRESS')
            elif event.type == 'S' : backend.setInputKey(564, event.value == 'PRESS')
            elif event.type == 'T' : backend.setInputKey(565, event.value == 'PRESS')
            elif event.type == 'U' : backend.setInputKey(566, event.value == 'PRESS')
            elif event.type == 'V' : backend.setInputKey(567, event.value == 'PRESS')
            elif event.type == 'W' : backend.setInputKey(568, event.value == 'PRESS')
            elif event.type == 'X' : backend.setInputKey(569, event.value == 'PRESS')
            elif event.type == 'Y' : backend.setInputKey(570, event.value == 'PRESS')
            elif event.type == 'Z' : backend.setInputKey(571, event.value == 'PRESS')

            elif event.type == 'NUMPAD_0' : backend.setInputKey(600, event.value == 'PRESS')
            elif event.type == 'NUMPAD_1' : backend.setInputKey(601, event.value == 'PRESS')
            elif event.type == 'NUMPAD_2' : backend.setInputKey(602, event.value == 'PRESS')
            elif event.type == 'NUMPAD_3' : backend.setInputKey(603, event.value == 'PRESS')
            elif event.type == 'NUMPAD_4' : backend.setInputKey(604, event.value == 'PRESS')
            elif event.type == 'NUMPAD_5' : backend.setInputKey(605, event.value == 'PRESS')
            elif event.type == 'NUMPAD_6' : backend.setInputKey(606, event.value == 'PRESS')
            elif event.type == 'NUMPAD_7' : backend.setInputKey(607, event.value == 'PRESS')
            elif event.type == 'NUMPAD_8' : backend.setInputKey(608, event.value == 'PRESS')
            elif event.type == 'NUMPAD_9' : backend.setInputKey(609, event.value == 'PRESS')
            
            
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