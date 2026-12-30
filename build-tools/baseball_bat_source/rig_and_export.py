import bpy, bmesh, math, sys, struct, json, os
from pathlib import Path
from mathutils import Vector, Matrix
from math import sin,cos,pi,sqrt
root=Path(__file__).resolve().parents[1]
out=root/'pak/models/parazit/baseball';out.mkdir(parents=True,exist_ok=True)
src=Path(sys.argv[sys.argv.index('--')+1])
bpy.ops.wm.open_mainfile(filepath=str(src))
scene=bpy.context.scene
# Retain original wood, finger geometry, gloves, materials; replace the distorted sleeves.
objects=[o for o in bpy.data.objects if o.type=='MESH']
bat=[o for o in objects if o.name.startswith(('Ash wood','Leather tape'))]
hands=[o for o in objects if o.name.startswith(('Right upper','Left lower')) and 'cloth sleeve' not in o.name and 'cuff fold' not in o.name and 'stitched seam' not in o.name]
for o in objects:
 if o not in bat+hands:bpy.data.objects.remove(o,do_unlink=True)
for o in hands:
 o.data=o.data.copy();o.data.materials.clear();o.data.materials.append(bpy.data.materials['skin_texture'])
for o in list(bpy.data.objects):
 if o.type in {'CAMERA','LIGHT','ARMATURE'}:bpy.data.objects.remove(o,do_unlink=True)
# In ET view coordinates +X forward,+Y left,+Z up. Uniform scale avoids stretched hands.
scale=.50
M=Matrix(((0,scale,0,20),(-scale,0,0,-6.8),(0,0,scale,-14.8),(0,0,0,1)))
tilt=Matrix.Rotation(math.radians(21),4,'Y')
def conv(v):return M@tilt@Vector(v)
for o in bat+hands:
 o.data=o.data.copy();o.data.transform(M@o.matrix_world);o.matrix_world=Matrix.Identity(4)
# Thicken gloves, palms, fingers and wrists around each part center for native ET proportions.
import bmesh
for o in hands:
 vs=o.data.vertices
 if not len(vs):continue
 c=Vector((0,0,0))
 for v in vs:c+=v.co
 c/=len(vs)
 lname=o.name.lower()
 thick=1.18 if any(k in lname for k in ('glove','palm','finger','thumb','knuckle')) else 1.10
 for v in vs:v.co=c+(v.co-c)*thick
 # Close open tube ends and make every surface solid / outward-facing for ET renderer.
 bm=bmesh.new();bm.from_mesh(o.data)
 edges=[e for e in bm.edges if e.is_boundary]
 if edges:bmesh.ops.holes_fill(bm,edges=edges,sides=0)
 bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
 bm.to_mesh(o.data);bm.free();o.data.update()
# Both hands remain rigidly attached to the bat. Sleeve meshes follow separate articulated bones.
arms={}
for side,label,z in [(1,'Right upper',10.5),(-1,'Left lower',5.6)]:
 cuff=conv((side*4.05,-1.15,z-3.15))
 shoulder=Vector((3.0,-side*10.4,-15.8))
 arms[label]={'side':side,'cuff':cuff,'shoulder':shoulder,'L1':12.3,'L2':13.5}
def solve(a,wrist):
 s=a['shoulder'];delta=wrist-s;d=delta.length;u=delta.normalized()
 assert abs(a['L1']-a['L2'])+.01<d<a['L1']+a['L2']-.01,(d,wrist)
 x=(a['L1']**2-a['L2']**2+d*d)/(2*d);h=sqrt(max(0,a['L1']**2-x*x))
 pole=Vector((0,-a['side']*.85,-1.0));p=(pole-u*pole.dot(u)).normalized()
 return s+u*x+p*h
for a in arms.values():a['elbow']=solve(a,a['cuff'])
# Actual Blender armature, driven by analytic two-link IK with consistent elbow pole.
armdata=bpy.data.armatures.new('PARAZIT two-hand skeleton');rig=bpy.data.objects.new('PARAZIT IK rig',armdata);bpy.context.collection.objects.link(rig)
bpy.context.view_layer.objects.active=rig;rig.select_set(True);bpy.ops.object.mode_set(mode='EDIT')
def bone(name,head,tail):
 b=armdata.edit_bones.new(name);b.head=head;b.tail=tail;return b
pivot=(arms['Right upper']['cuff']+arms['Left lower']['cuff'])/2
bone('BatGrip',pivot,pivot+Vector((0,0,4)))
for label,a in arms.items():
 bone(label+'.upper',a['shoulder'],a['elbow'])
 bone(label+'.forearm',a['elbow'],a['cuff'])
 bone(label+'.hand',a['cuff'],a['cuff']+Vector((0,0,2)))
bpy.ops.object.mode_set(mode='OBJECT')
def attach(o,weights):
 for name,vals in weights.items():
  g=o.vertex_groups.new(name=name)
  for i,w in vals:
   if w>0:g.add([i],w,'REPLACE')
 mod=o.modifiers.new('Articulated deformation','ARMATURE');mod.object=rig;mod.use_deform_preserve_volume=True
for o in bat:attach(o,{'BatGrip':[(i,1) for i in range(len(o.data.vertices))]})
for o in hands:
 label='Right upper' if o.name.startswith('Right upper') else 'Left lower'
 attach(o,{label+'.hand':[(i,1) for i in range(len(o.data.vertices))]})
# Only bare hands and the bat are visible in first person (no gloves, no sleeves/forearms).
sleeves=[]
allmesh=bat+hands+sleeves
# Normalize all model surfaces: solid closed shells with outward-facing normals.
for o in allmesh:
 bm=bmesh.new();bm.from_mesh(o.data)
 bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
 bm.to_mesh(o.data);bm.free();o.data.update()
# Motion: 60 fps, idle -> anticipation -> forward/down strike -> recovery.
# Joint lengths are constant; the wrist attachment is rigid, no linear mesh stretch.
FPS=60;FRAMES=39
keys=[(0,0,0,0,0),(7,-21,10,-.7,5.4),(12,56,-33,2.9,-.9),(15,70,-39,2.3,-2.6),(24,22,-11,1,-.8),(38,0,0,0,0)]
def params(i):
 for a,b in zip(keys,keys[1:]):
  if a[0]<=i<=b[0]:
   f=(i-a[0])/(b[0]-a[0]);f=f*f*(3-2*f);return [a[j]+(b[j]-a[j])*f for j in range(1,5)]
 return [0]*4
def delta(i):
 pitch,roll,dx,dz=params(i)
 R=Matrix.Rotation(math.radians(pitch),4,'Y')@Matrix.Rotation(math.radians(roll),4,'X')
 return Matrix.Translation(pivot+Vector((dx,0,dz)))@R@Matrix.Translation(-pivot)
def segment(name,oldh,oldt,newh,newt):
 rot=(oldt-oldh).rotation_difference(newt-newh).to_matrix().to_4x4()
 return Matrix.Translation(newh)@rot@Matrix.Translation(-oldh)@armdata.bones[name].matrix_local
report=[]
for i in range(FRAMES):
 D=delta(i);pb=rig.pose.bones
 pb['BatGrip'].matrix=D@armdata.bones['BatGrip'].matrix_local
 row={'frame':i,'arms':{}}
 for label,a in arms.items():
  w=D@a['cuff'];e=solve(a,w);s=a['shoulder']
  pb[label+'.upper'].matrix=segment(label+'.upper',s,a['elbow'],s,e)
  pb[label+'.forearm'].matrix=segment(label+'.forearm',a['elbow'],a['cuff'],e,w)
  pb[label+'.hand'].matrix=D@armdata.bones[label+'.hand'].matrix_local
  v1=(s-e).normalized();v2=(w-e).normalized();angle=math.degrees(v1.angle(v2))
  assert 20<angle<175,(i,label,angle)
  assert abs((s-e).length-a['L1'])<1e-4 and abs((w-e).length-a['L2'])<1e-4
  palm=conv((a['side']*1.02,-1.27,10.5 if a['side']==1 else 5.6));wristbend=math.degrees((w-e).angle(D.to_3x3()@(palm-a['cuff'])))
  row['arms'][label]={'wrist_bend_deg':round(wristbend,2),'elbow_deg':round(angle,2),'upper_length':round((s-e).length,5),'forearm_length':round((w-e).length,5)}
 for b in pb:
  b.rotation_mode='QUATERNION'
  for prop in ['location','rotation_quaternion','scale']:b.keyframe_insert(data_path=prop,frame=i+1)
 report.append(row)
scene.render.fps=FPS;scene.frame_start=1;scene.frame_end=FRAMES;scene.frame_set(1)
(root/'source/rig_metrics.json').write_text(json.dumps(report,indent=2))
# Export all animated meshes, preserving UV seams; each surface < MD3 limits.
def fix(s,n):return s.encode()[:n-1].ljust(n,b'\0')
def normal16(n):
 n=n.normalized();lat=math.atan2(n.y,n.x)%(2*pi);lng=math.acos(max(-1,min(1,n.z)))
 return (round(lat*255/(2*pi))%256<<8)|(round(lng*255/(2*pi))%256)
groups={}
for o in allmesh:
 me=o.data;me.calc_loop_triangles();uv=me.uv_layers.active.data
 lookup={};ids=[];st=[];tris=[]
 for tr in me.loop_triangles:
  ii=[]
  for li in tr.loops:
   idx=me.loops[li].vertex_index;t=uv[li].uv;key=(idx,round(t.x,5),round(t.y,5))
   if key not in lookup:lookup[key]=len(ids);ids.append(idx);st.append((float(t.x),1-float(t.y)))
   ii.append(lookup[key])
  tris.append(ii)
 mat=me.materials[0].name; batches=groups.setdefault(mat,[])
 if not batches or len(batches[-1][0])+len(ids)>3900 or len(batches[-1][2])+len(tris)>7800:batches.append(([],[],[]))
 vv,ss,tt=batches[-1];off=len(vv);vv.extend((o.name,j) for j in ids);ss.extend(st);tt.extend(tuple(j+off for j in q) for q in tris)
surfs=[]
for mat,batches in groups.items():
 for vv,ss,tt in batches:surfs.append({'mat':mat,'verts':vv,'uv':ss,'tris':tt,'data':bytearray()})
assert len(surfs)<=32
frames=[];grip_errors=[];rest_positions=None
for i in range(FRAMES):
 scene.frame_set(i+1);dg=bpy.context.evaluated_depsgraph_get();cache={}
 for o in allmesh:
  ev=o.evaluated_get(dg);me=ev.to_mesh();cache[o.name]=[(v.co.copy(),v.normal.copy()) for v in me.vertices];ev.to_mesh_clear()
 # verify rigid grip mesh actually follows same motion as the bat (evaluated vertices).
 if i==0:rest_positions={o.name:cache[o.name] for o in bat+hands}
 D=delta(i)
 err=max((p-D@rest_positions[o.name][j][0]).length for o in bat+hands for j,(p,n) in enumerate(cache[o.name]))
 grip_errors.append(err);assert err<.005,(i,err)
 points=[]
 for surf in surfs:
  for name,j in surf['verts']:
   p,n=cache[name][j];points.append(p);surf['data'].extend(struct.pack('<3hH',*(round(c*64) for c in p),normal16(n)))
 lo=[min(v[k] for v in points) for k in range(3)];hi=[max(v[k] for v in points) for k in range(3)]
 frames.append(struct.pack('<10f16s',*lo,*hi,0,0,0,max(v.length for v in points),fix('idle' if i==0 else 'swing_%02d'%i,16)))
for filename,axis in [('bat_view_allies',False),('bat_view_axis',True)]:
 chunk=[]
 for i,s in enumerate(surfs):
  v=len(s['verts']);t=len(s['tris']);mat=s['mat']
  if axis and mat=='sleeve_texture':mat='sleeve_axis_texture'
  shader='models/parazit/baseball/'+mat
  ot=108;osh=ot+12*t;ost=osh+68;ox=ost+8*v;oe=ox+8*v*FRAMES
  h=struct.pack('<4s64s10i',b'IDP3',fix('s%02d'%i,64),0,FRAMES,1,v,t,ot,osh,ost,ox,oe)
  chunk.append(h+b''.join(struct.pack('<3i',*q) for q in s['tris'])+struct.pack('<64si',fix(shader,64),0)+b''.join(struct.pack('<2f',*q) for q in s['uv'])+s['data'])
 payload=b''.join(chunk);off=108+56*FRAMES
 h=struct.pack('<4si64s9i',b'IDP3',15,fix(filename,64),0,FRAMES,0,len(surfs),0,108,off,off,off+len(payload))
 (out/(filename+'.md3')).write_bytes(h+b''.join(frames)+payload)
(root/'source/export_metrics.json').write_text(json.dumps({'frames':FRAMES,'fps':FPS,'surfaces':len(surfs),'max_grip_error':max(grip_errors),'contact_ms':200},indent=2))
# First person perspective (matching exported geometry)
def aim(o,p):o.rotation_euler=(Vector(p)-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add(location=(0,0,0));cam=bpy.context.object;aim(cam,(1,0,0));cam.data.type='PERSP';cam.data.lens=16.8;cam.data.sensor_width=36;cam.data.clip_start=.1;scene.camera=cam
for pos,power,size,col in [((8,8,24),2800,18,(1,.86,.73)),((10,-19,8),1800,20,(.75,.85,1)),((32,0,10),1100,18,(1,.82,.6))]:
 bpy.ops.object.light_add(type='AREA',location=pos);o=bpy.context.object;o.data.energy=power;o.data.shape='DISK';o.data.size=size;o.data.color=col;aim(o,(20,-6,-4))
scene.world.color=(.24,.24,.24);scene.render.engine='CYCLES';scene.cycles.samples=24;scene.cycles.use_denoising=False
scene.render.resolution_x=720;scene.render.resolution_y=480;scene.render.resolution_percentage=100;scene.render.film_transparent=False;scene.render.image_settings.file_format='PNG';scene.view_settings.view_transform='AgX'
scene.frame_set(1)
for im in bpy.data.images:
 if im.source=='FILE' and not im.packed_file:im.pack()
bpy.ops.wm.save_as_mainfile(filepath=str(root/'source/PARAZIT-BaseballBat-Rig.blend'))
# render representative frames; all geometry is the evaluated animation used in exported MD3.
for i in [0,7,11,12,15,24,38]:
 scene.frame_set(i+1);scene.render.filepath=str(root/'preview'/f'frame_{i:02}.png');bpy.ops.render.render(write_still=True)
