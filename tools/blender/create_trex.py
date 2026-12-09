# Blender 3.x/4.x script - generates an animated, game-ready first-pass T-Rex.
# Run: blender --background --python tools/blender/create_trex.py
import bpy, math, os
from mathutils import Vector

# Clean scene
bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete(use_global=False)
for datablocks in (bpy.data.meshes, bpy.data.curves, bpy.data.materials, bpy.data.armatures, bpy.data.actions):
    pass

def material(name, color, roughness=0.82):
    m=bpy.data.materials.new(name); m.diffuse_color=(*color,1); m.roughness=roughness
    return m

skin=material("T_Rex_Skin | weathered grey olive", (0.30,0.31,0.27))
belly=material("T_Rex_Belly | warm desaturated taupe", (0.43,0.39,0.32))
mouth=material("Mouth | deep burgundy", (0.20,0.035,0.045))
teeth=material("Teeth | aged ivory", (0.88,0.81,0.66))
eye=material("Eyes | golden amber", (0.95,0.57,0.10), 0.28)
claw=material("Claws | dark horn", (0.075,0.065,0.055))

# Procedural reptile skin: mottled grey-olive color and fine raised scales.
def reptile_surface(mat, base, light, scale=34.0, bump_strength=0.22):
    mat.use_nodes=True
    nodes=mat.node_tree.nodes; links=mat.node_tree.links
    bsdf=nodes.get("Principled BSDF")
    bsdf.inputs["Roughness"].default_value=0.86
    tex=nodes.new("ShaderNodeTexNoise"); tex.inputs["Scale"].default_value=scale
    tex.inputs["Detail"].default_value=4.0; tex.inputs["Roughness"].default_value=0.72
    ramp=nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].position=0.22; ramp.color_ramp.elements[0].color=(*base,1)
    ramp.color_ramp.elements[1].position=0.78; ramp.color_ramp.elements[1].color=(*light,1)
    bump=nodes.new("ShaderNodeBump"); bump.inputs["Strength"].default_value=bump_strength
    bump.inputs["Distance"].default_value=0.028
    links.new(tex.outputs["Fac"],ramp.inputs["Fac"])
    links.new(ramp.outputs["Color"],bsdf.inputs["Base Color"])
    links.new(tex.outputs["Fac"],bump.inputs["Height"])
    links.new(bump.outputs["Normal"],bsdf.inputs["Normal"])

reptile_surface(skin,(0.17,0.18,0.16),(0.43,0.42,0.35),38.0,0.24)
reptile_surface(belly,(0.31,0.27,0.22),(0.55,0.48,0.38),24.0,0.12)

# Armature in side-view coordinates: X is length, Z is height, Y is width.
arm_data=bpy.data.armatures.new("T_Rex_Rig")
arm=bpy.data.objects.new("T_Rex_Rig",arm_data)
bpy.context.collection.objects.link(arm)
bpy.context.view_layer.objects.active=arm
arm.select_set(True)
bpy.ops.object.mode_set(mode='EDIT')
bones={
 "root":((0,0,1.7),(0,0,2.2),None),
 "body":((0,0,2.2),(0.65,0,2.55),"root"),
 "neck":((0.55,0,2.55),(1.15,0,2.95),"body"),
 "head":((1.1,0,2.95),(1.85,0,2.9),"neck"),
 "jaw":((1.35,0,2.68),(1.85,0,2.67),"head"),
 "tail_1":((-0.45,0,2.35),(-1.15,0,2.15),"body"),
 "tail_2":((-1.15,0,2.15),(-1.85,0,1.92),"tail_1"),
 "tail_3":((-1.85,0,1.92),(-2.5,0,1.72),"tail_2"),
 "leg_L":((0.05,-0.28,1.95),(0.02,-0.28,0.95),"body"),
 "shin_L":((0.02,-0.28,0.95),(0.22,-0.28,0.18),"leg_L"),
 "leg_R":((0.05,0.28,1.95),(0.02,0.28,0.95),"body"),
 "shin_R":((0.02,0.28,0.95),(0.22,0.28,0.18),"leg_R"),
 "arm_L":((0.82,-0.32,2.45),(1.02,-0.32,2.12),"body"),
 "arm_R":((0.82,0.32,2.45),(1.02,0.32,2.12),"body")
}
for name,(a,b,parent) in bones.items():
    eb=arm_data.edit_bones.new(name); eb.head=a; eb.tail=b
    if parent: eb.parent=arm_data.edit_bones[parent]
bpy.ops.object.mode_set(mode='OBJECT')
arm.show_in_front=True

def attach(obj,bone_name,mat):
    obj.data.materials.append(mat)
    vg=obj.vertex_groups.new(name=bone_name)
    vg.add(list(range(len(obj.data.vertices))),1.0,'REPLACE')
    mod=obj.modifiers.new("T_Rex_Rig_Deform","ARMATURE"); mod.object=arm
    obj.parent=arm
    obj.matrix_parent_inverse=arm.matrix_world.inverted()
    obj.select_set(False)
    return obj

def ball(name, loc, scale, bone, mat=skin, subdivisions=2):
    bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=subdivisions, radius=1, location=loc)
    o=bpy.context.object; o.name=name; o.scale=scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    for poly in o.data.polygons: poly.use_smooth=True
    return attach(o,bone,mat)

def cone_between(name, a, b, r1, r2, bone, mat=skin, vertices=8):
    va,vb=Vector(a),Vector(b); d=vb-va
    bpy.ops.mesh.primitive_cone_add(vertices=vertices, radius1=r1, radius2=r2, depth=d.length, location=(va+vb)/2)
    o=bpy.context.object; o.name=name; o.rotation_mode='QUATERNION'; o.rotation_quaternion=d.to_track_quat('Z','Y')
    for poly in o.data.polygons: poly.use_smooth=True
    return attach(o,bone,mat)

# Core silhouette: heavy torso, deep chest, hips, curved neck, skull and lower jaw.
ball("Torso",(0,0,2.15),(0.92,0.48,0.68),"body",skin,3)
ball("Chest",(0.55,0,2.35),(0.57,0.47,0.66),"body",skin,2)
ball("Belly",(0.05,0,1.86),(0.66,0.40,0.36),"body",belly,2)
ball("Hip",(-0.48,0,2.12),(0.52,0.47,0.53),"body",skin,2)
cone_between("Neck",(0.48,0,2.45),(1.18,0,2.95),0.43,0.32,"neck",skin,10)
ball("Skull",(1.45,0,2.98),(0.62,0.43,0.43),"head",skin,3)
ball("Snout",(1.88,0,2.82),(0.55,0.37,0.25),"head",skin,2)
ball("Lower_Jaw",(1.73,0,2.62),(0.53,0.34,0.13),"jaw",mouth,2)
ball("Mouth_Interior",(1.75,0,2.72),(0.46,0.30,0.055),"head",mouth,2)
# Tail taper in three independently animated sections.
cone_between("Tail_Base",(-0.45,0,2.3),(-1.2,0,2.12),0.36,0.24,"tail_1",skin,10)
cone_between("Tail_Mid",(-1.15,0,2.13),(-1.9,0,1.91),0.25,0.13,"tail_2",skin,9)
cone_between("Tail_Tip",(-1.85,0,1.92),(-2.55,0,1.72),0.14,0.015,"tail_3",skin,8)
# Short forearms and two-finger claws.
for side,y,bn in [("L",-0.34,"arm_L"),("R",0.34,"arm_R")]:
    cone_between("Forearm_"+side,(0.82,y,2.43),(1.02,y,2.13),0.13,0.085,bn,skin,8)
    for k in range(2):
        cone_between("Hand_Claw_"+side+str(k),(1.0,y+(k-.5)*.08,2.13),(1.13,y+(k-.5)*.09,2.08),0.055,0.008,bn,claw,6)
# Powerful hind legs, shins and feet.
for side,y,thigh,shin in [("L",-0.28,"leg_L","shin_L"),("R",0.28,"leg_R","shin_R")]:
    ball("Thigh_"+side,(0.02,y,1.48),(0.34,0.29,0.62),thigh,skin,2)
    cone_between("Shin_"+side,(0.03,y,1.05),(0.22,y,0.20),0.19,0.12,shin,skin,9)
    ball("Foot_"+side,(0.34,y,0.13),(0.32,0.22,0.13),shin,skin,2)
    for k in range(3):
        x=0.48+k*0.035; yy=y+(k-1)*0.12
        cone_between("Toe_Claw_"+side+str(k),(x,yy,0.12),(x+0.13,yy,0.075),0.07,0.008,shin,claw,6)
# Eyes and brow ridges on both sides.
for y in (-0.39,0.39):
    ball("Eye",(1.56,y,3.12),(0.105,0.045,0.105),"head",eye,2)
    ball("Brow",(1.53,y*1.02,3.23),(0.20,0.075,0.075),"head",skin,2)
# Teeth: small conical ivory teeth along both jaw edges.
for i in range(6):
    x=1.52+i*0.115
    for y in (-0.30,0.30):
        cone_between("Upper_Tooth",(x,y,2.78),(x+0.025,y,2.66),0.045,0.004,"head",teeth,6)
        cone_between("Lower_Tooth",(x+0.04,y,2.66),(x+0.06,y,2.74),0.04,0.004,"jaw",teeth,6)

# Animation actions with looping keys. Angles are intentionally restrained for the console target.
def action(name, frames, rotations):
    bpy.ops.object.mode_set(mode='OBJECT')
    arm.animation_data_create()
    act=bpy.data.actions.new(name)
    arm.animation_data.action=act
    for frame, pose in zip(frames,rotations):
        for bone_name, euler in pose.items():
            pb=arm.pose.bones[bone_name]
            pb.rotation_mode='XYZ'; pb.rotation_euler=euler
            pb.keyframe_insert(data_path="rotation_euler",frame=frame,group=bone_name)
    for fc in act.fcurves:
        for kp in fc.keyframe_points: kp.interpolation='BEZIER'
    return act

walk_frames=[1,9,17,25,33]
action("TREX_WALK",walk_frames,[
 {"leg_L":(0,0,-.30),"leg_R":(0,0,.30),"shin_L":(0,0,.18),"shin_R":(0,0,0),"tail_1":(0,.08,0),"tail_2":(0,.05,0),"head":(0,0,.02)},
 {"leg_L":(0,0,0),"leg_R":(0,0,0),"shin_L":(0,0,0),"shin_R":(0,0,.16),"body":(0,.025,0),"tail_1":(0,-.05,0)},
 {"leg_L":(0,0,.30),"leg_R":(0,0,-.30),"shin_L":(0,0,0),"shin_R":(0,0,.18),"tail_1":(0,-.08,0),"tail_2":(0,-.05,0),"head":(0,0,-.02)},
 {"leg_L":(0,0,0),"leg_R":(0,0,0),"shin_L":(0,0,.16),"shin_R":(0,0,0),"body":(0,-.025,0),"tail_1":(0,.05,0)},
 {"leg_L":(0,0,-.30),"leg_R":(0,0,.30),"shin_L":(0,0,.18),"shin_R":(0,0,0),"tail_1":(0,.08,0),"tail_2":(0,.05,0),"head":(0,0,.02)}
])
action("TREX_RUN",[1,5,9,13,17],[
 {"leg_L":(0,0,-.62),"leg_R":(0,0,.62),"shin_L":(0,0,.45),"shin_R":(0,0,0),"body":(0,.06,0),"tail_1":(0,.12,0)},
 {"leg_L":(0,0,0),"leg_R":(0,0,0),"shin_L":(0,0,0),"shin_R":(0,0,.4),"body":(0,-.06,0),"tail_1":(0,-.12,0)},
 {"leg_L":(0,0,.62),"leg_R":(0,0,-.62),"shin_L":(0,0,0),"shin_R":(0,0,.45),"body":(0,.06,0),"tail_1":(0,.12,0)},
 {"leg_L":(0,0,0),"leg_R":(0,0,0),"shin_L":(0,0,.4),"shin_R":(0,0,0),"body":(0,-.06,0),"tail_1":(0,-.12,0)},
 {"leg_L":(0,0,-.62),"leg_R":(0,0,.62),"shin_L":(0,0,.45),"shin_R":(0,0,0),"body":(0,.06,0),"tail_1":(0,.12,0)}
])
action("TREX_ROAR",[1,8,16,24,32],[
 {"head":(0,0,0),"jaw":(0,0,0),"neck":(0,0,0)},
 {"head":(-.08,0,0),"jaw":(0,0,-.62),"neck":(-.08,0,0)},
 {"head":(-.12,0,0),"jaw":(0,0,-.82),"neck":(-.12,0,0),"tail_1":(0,.08,0)},
 {"head":(-.06,0,0),"jaw":(0,0,-.45),"neck":(-.05,0,0)},
 {"head":(0,0,0),"jaw":(0,0,0),"neck":(0,0,0)}
])
action("TREX_ATTACK",[1,6,12,18,24],[
 {"head":(0,0,0),"jaw":(0,0,0),"neck":(0,0,0)},
 {"head":(-.18,0,0),"jaw":(0,0,-.75),"neck":(-.15,0,0)},
 {"head":(.22,0,0),"jaw":(0,0,-.9),"neck":(.16,0,0),"body":(0,-.05,0)},
 {"head":(.08,0,0),"jaw":(0,0,-.3),"neck":(.08,0,0)},
 {"head":(0,0,0),"jaw":(0,0,0),"neck":(0,0,0),"body":(0,0,0)}
])

# Validate the articulated asset before export; fail CI if a part/action is missing.
required_bones={"root","body","neck","head","jaw","tail_1","tail_2","tail_3",
                "leg_L","shin_L","leg_R","shin_R","arm_L","arm_R"}
required_actions={"TREX_WALK","TREX_RUN","TREX_ROAR","TREX_ATTACK"}
missing_bones=required_bones-set(arm.data.bones.keys())
missing_actions=required_actions-set(a.name for a in bpy.data.actions)
if missing_bones or missing_actions:
    raise RuntimeError("T-Rex rig incomplete: bones=%s actions=%s" %
                       (sorted(missing_bones),sorted(missing_actions)))
# Every visible body component must be weighted to a valid rig bone.
for obj in [o for o in bpy.context.scene.objects if o.type=="MESH"]:
    if not any(m.type=="ARMATURE" and m.object==arm for m in obj.modifiers):
        raise RuntimeError("Mesh part is not rigged: "+obj.name)
print("TREX_VALIDATION bones=%d meshes=%d actions=%s" %
      (len(required_bones),len([o for o in bpy.context.scene.objects if o.type=="MESH"]),
       ",".join(sorted(required_actions))))

# Set a neutral walk pose preview, camera, lights, and save the editable rigged project.
arm.animation_data.action=bpy.data.actions.get("TREX_WALK")
bpy.context.scene.frame_start=1; bpy.context.scene.frame_end=33; bpy.context.scene.frame_set(1)
bpy.ops.object.select_all(action='DESELECT')
arm.select_set(True)
for o in bpy.context.scene.objects:
    if o.type=='MESH': o.select_set(True)
bpy.context.view_layer.objects.active=arm
bpy.ops.wm.save_as_mainfile(filepath=os.path.abspath(os.path.join(os.getcwd(),"ARK360_TREX.blend")) )
# FBX export carries armature and all actions for later conversion to the ARK-360 runtime mesh format.
bpy.ops.export_scene.fbx(filepath=os.path.abspath(os.path.join(os.getcwd(),"ARK360_TREX.fbx")),use_selection=True,object_types={'ARMATURE','MESH'},add_leaf_bones=False,bake_anim=True,bake_anim_use_all_actions=True,bake_anim_simplify_factor=1.0)
print("ARK-360 T-Rex rig and actions exported: TREX_WALK, TREX_RUN, TREX_ROAR, TREX_ATTACK.")
