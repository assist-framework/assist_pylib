import bpy
import bgl as gl
import gpu
from bpy.props import IntProperty, FloatProperty
import numpy
import bmesh

import libassist_pylib as pylib
import libassist_pylib_imgui as pylib_imgui
import libassist_pylib_blender as pylib_blender

def assist_create_object(NAME):
    for obj in bpy.context.scene.objects:
        if obj.name == NAME:
            return obj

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

def assist_set_pos_to_blender(OBJ,POS):
    print(POS)
    for obj in bpy.context.scene.objects:
        if obj == OBJ:
            mesh=obj.data
            if len(mesh.vertices)*3 == len(POS):
                print("SAME SIZE")
                mesh.vertices.foreach_set('co',POS)
            else :
                mesh.clear_geometry()
                pos_sz=int(len(POS)/3)
                pos = numpy.reshape(POS, (pos_sz, 3)).tolist()
                mesh.from_pydata(pos, [], [])
                mesh.update()
            obj.update_tag(refresh={'DATA'})
            return

    print("CANNOT FIND OBJECT")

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
    keys = numpy.zeros(pylib_blender.get_size_key(), dtype=numpy.int32)

    @classmethod
    def get(cls):
        if cls._instance is None:
            cls._instance = GlobalImgui()
            cls._instance.init()
        return cls._instance

    def init(self):
        backend = pylib_blender.get_backend()
        backend.set_create_object_func(assist_create_object)
        backend.set_delete_object_func(assist_delete_object)
        backend.set_rename_object_func(assist_rename_object)
        backend.set_pos_to_blender_func(assist_set_pos_to_blender)
        backend.init()

        if "Assist_scene" in bpy.context.scene.collection:
            backend.load_scene(bpy.context.scene.collection["Assist_scene"])

        bpy.types.SpaceConsole.draw_handler_add(self.draw, (bpy.types.SpaceConsole,), 'WINDOW', 'POST_PIXEL')

    def getArea(self):
        for area in bpy.context.screen.areas:
            if area.type == 'CONSOLE':
                return area
        return None
    
    def draw(self, CurrentSpaceType):
        backend = pylib_blender.get_backend()
        backend.set_display_size(self.window_width,self.window_height)
        backend.set_mouse_pos(self.mouse_x,self.mouse_y)
        backend.set_font_global_scale(self.ui_scale)
        backend.mouse_state(self.mouse_left_pressed, self.mouse_right_pressed, self.mouse_middle_pressed)
        backend.mouse_wheel(self.mouse_wheel)
        backend.set_keys(self.keys)
        self.mouse_wheel = 0

        backend.draw()

        bpy.context.scene.collection["Assist_scene"] = backend.get_scene_path()

        #print("Mouse coords are",self.mouse_x,self.mouse_y)

class MouseKeyOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.mouskey_operator"
    bl_label = "Catch Mouse/Key for imgui"

    def testKey(self, GUI, event, EV_TYPE, IMGUI_KEY):
        if event.type==EV_TYPE:
            if event.value == 'PRESS': GUI.keys[IMGUI_KEY] = 1
            else: GUI.keys[IMGUI_KEY] = 0
            return True
        return False
    


    def modal(self, context, event):
        GUI = GlobalImgui.get()
        area = GUI.getArea()
        if area==None : return {'PASS_THROUGH'}
        
        x = event.mouse_x
        y = event.mouse_y
        GUI.ui_scale = bpy.context.preferences.view.ui_scale
        GUI.window_width = int(area.width)
        GUI.window_height = int(area.height-25)
        GUI.mouse_x = int(x-area.x)
        GUI.mouse_y = int((area.height - (y - area.y+25)))

        #Test keys only if we are inside the window (the return true/false also block blender-clicks when mouse is on imgui
        if GUI.mouse_x>0 and GUI.mouse_x<area.x+area.width and GUI.mouse_y>0 and GUI.mouse_y<GUI.window_height:
            bpy.context.window.cursor_modal_set("DEFAULT")
            
            if event.type=='LEFTMOUSE':
                if event.value == 'PRESS': GUI.mouse_left_pressed = True
                elif event.value == 'RELEASE': GUI.mouse_left_pressed = False
            elif event.type=='RIGHTMOUSE':
                if event.value == 'PRESS': GUI.mouse_right_pressed = True
                elif event.value == 'RELEASE': GUI.mouse_right_pressed = False
            elif event.type=='MIDDLEMOUSE':
                if event.value == 'PRESS': GUI.mouse_middle_pressed = True
                elif event.value == 'RELEASE': GUI.mouse_middle_pressed = False
            elif event.type=='WHEELUPMOUSE':
                GUI.mouse_wheel = 1 
            elif event.type=='WHEELDOWNMOUSE':
                GUI.mouse_wheel = -1
            
            self.testKey(GUI,event,'LEFT_ARROW',513)
            self.testKey(GUI,event,'RIGHT_ARROW',514)
            self.testKey(GUI,event,'UP_ARROW',515)
            self.testKey(GUI,event,'DOWN_ARROW',516)

            self.testKey(GUI,event,'HOME', 519)
            self.testKey(GUI,event,'END', 520)

            self.testKey(GUI,event,'DEL',522)

            self.testKey(GUI,event,'SPACE', 524)
            self.testKey(GUI,event,'RET',525)

            self.testKey(GUI,event,'LEFT_CTRL',527)
            self.testKey(GUI,event,'LEFT_SHIFT', 528)

            self.testKey(GUI,event,'RIGHT_CTRL', 531)

            self.testKey(GUI,event,'ZERO',536)
            self.testKey(GUI,event,'ONE',537)
            self.testKey(GUI,event,'TWO',538)
            self.testKey(GUI,event,'THREE',539)
            self.testKey(GUI,event,'FOUR',540)
            self.testKey(GUI,event,'FIVE',541)
            self.testKey(GUI,event,'SIX',542)
            self.testKey(GUI,event,'SEVEN',543)
            self.testKey(GUI,event,'EIGHT',544)
            self.testKey(GUI,event,'NINE',545)

            self.testKey(GUI,event,'A',546)
            self.testKey(GUI,event,'B',547)
            self.testKey(GUI,event,'C',548)
            self.testKey(GUI,event,'D',549)
            self.testKey(GUI,event,'E',550)
            self.testKey(GUI,event,'F',551)
            self.testKey(GUI,event,'G',552)
            self.testKey(GUI,event,'H',553)
            self.testKey(GUI,event,'I',554)
            self.testKey(GUI,event,'J',555)
            self.testKey(GUI,event,'K',556)
            self.testKey(GUI,event,'L',557)
            self.testKey(GUI,event,'M',558)
            self.testKey(GUI,event,'N',559)
            self.testKey(GUI,event,'O',560)
            self.testKey(GUI,event,'P',561)
            self.testKey(GUI,event,'Q',562)
            self.testKey(GUI,event,'R',563)
            self.testKey(GUI,event,'S',564)
            self.testKey(GUI,event,'T',565)
            self.testKey(GUI,event,'U',566)
            self.testKey(GUI,event,'V',567)
            self.testKey(GUI,event,'W',568)
            self.testKey(GUI,event,'X',569)
            self.testKey(GUI,event,'Y',570)
            self.testKey(GUI,event,'Z',571)

            self.testKey(GUI,event,'NUMPAD_0',600)
            self.testKey(GUI,event,'NUMPAD_1',601)
            self.testKey(GUI,event,'NUMPAD_2',602)
            self.testKey(GUI,event,'NUMPAD_3',603)
            self.testKey(GUI,event,'NUMPAD_4',604)
            self.testKey(GUI,event,'NUMPAD_5',605)
            self.testKey(GUI,event,'NUMPAD_6',606)
            self.testKey(GUI,event,'NUMPAD_7',607)
            self.testKey(GUI,event,'NUMPAD_8',608)
            self.testKey(GUI,event,'NUMPAD_9',609)

            return {'RUNNING_MODAL'}

        return {'PASS_THROUGH'}

    def invoke(self, context, event):
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}

bpy.utils.register_class(MouseKeyOperator)
bpy.ops.object.mouskey_operator('INVOKE_DEFAULT')


class RedrawImguiOperator(bpy.types.Operator):
    """Move an object with the mouse, example"""
    bl_idname = "object.redraw_imgui_operator"
    bl_label = "Redraw imgui"
    
    def modal(self, context, event):
        GUI = GlobalImgui.get()
        area = GUI.getArea()
        if area!=None : area.tag_redraw()
                    
        return {'PASS_THROUGH'}

    def invoke(self, context, event):
        self.m_timer = context.window_manager.event_timer_add(0.05, window=context.window)
        context.window_manager.modal_handler_add(self)
        return {'RUNNING_MODAL'}


bpy.utils.register_class(RedrawImguiOperator)
bpy.ops.object.redraw_imgui_operator('INVOKE_DEFAULT')