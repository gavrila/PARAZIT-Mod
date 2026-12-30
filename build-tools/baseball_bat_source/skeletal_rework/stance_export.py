import bpy, math, sys, struct, json, os
from pathlib import Path
from mathutils import Vector, Matrix
from math import sin,cos,pi,sqrt
root=Path(__file__).resolve().parents[1]
out=root/'pak/models/parazit/baseball';out.mkdir(parents=True,exist_ok=True)
src=Path(sys.argv[sys.argv.index('--')+1])
bpy.ops.wm.open_mainfile(filepath=str(src))
scene=bpy.context.scene
# Retain original bat mesh and textures. Replace all hand meshes with
# custom closed, remeshed anatomical grips, rather than mirroring old fingers.
objects=[o for o in bpy.data.objects if o.type=='MESH']
bat=[o for o in objects if o.name.startswith(('Ash wood','Leather tape'))]
for o in objects:
 if o not in bat:bpy.data.objects.remove(o,do_unlink=True)
for o in list(bpy.data.objects):
 if o.type in {'CAMERA','LIGHT','ARMATURE'}:bpy.data.objects.remove(o,do_unlink=True)
oldtilt=Matrix.Rotation(math.radians(21),4,'Y')
for o in bat:
 o.data=o.data.copy();o.data.transform(oldtilt.inverted()@o.matrix_world);o.matrix_world=Matrix.Identity(4)
hands=[];wrist_points={};palm_points={}
def radial(a,r,z):return Vector((r*cos(a),r*sin(a),z))
def ellipsoid(name,center,scales,phi):
 bpy.ops.mesh.primitive_uv_sphere_add(segments=24,ring_count=16,location=center)
 o=bpy.context.object;o.name=name;o.scale=scales;o.rotation_euler.z=phi
 bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
 return o
def capsule(name,points,radii):
 # Smooth connected curved, tapered finger; caps are closed, not open rings.
 pts=[Vector(p) for p in points];N=16;v=[];f=[]
 for i,p in enumerate(pts):
  t=(pts[min(i+1,len(pts)-1)]-pts[max(i-1,0)]).normalized()
  ref=Vector((0,0,1))
  if abs(t.dot(ref))>.92:ref=Vector((0,1,0))
  u=t.cross(ref).normalized();w=t.cross(u).normalized()
  for j in range(N):
   a=2*pi*j/N;v.append(p+radii[i]*(u*cos(a)+w*sin(a)))
 for i in range(len(pts)-1):
  for j in range(N):
   a=i*N+j;b=i*N+(j+1)%N;f.append((a,b,b+N,a+N))
 f.append(tuple(reversed(range(N))));f.append(tuple(range((len(pts)-1)*N,len(pts)*N)))
 me=bpy.data.meshes.new(name);me.from_pydata(v,[],f);me.update()
 o=bpy.data.objects.new(name,me);bpy.context.collection.objects.link(o);return o
def make_grip(label,z,phi,sign):
 # phi identifies the lateral surface of the grip. Each hand has its own
 # handed curl and finger lengths. Both thumbs sit on the barrel-facing end.
 parts=[]
 palm=radial(phi,1.52,z);palm_points[label]=palm
 parts.append(ellipsoid(label+' palm',palm,(.79,1.26,1.78),phi))
 # Knuckle radii/lengths are distinct; finger tips turn back toward handle.
 for j,(zz,r,arc) in enumerate([(1.17,.43,148),(.38,.47,169),(-.45,.44,159),(-1.18,.36,132)]):
  center=z+zz;points=[radial(phi,1.66,center)]
  for k in range(1,10):
   t=k/9;angle=phi+sign*math.radians(arc)*t
   rr=1.16+.40*(1-t)**3+.06*sin(pi*t)
   points.append(radial(angle,rr,center-.12*t+.07*sin(pi*t)))
  # rounded terminal cap at tightly curled fingertip
  points.append(points[-1]+(points[-1]-points[-2]).normalized()*r*.40)
  parts.append(capsule(label+' digit '+str(j+1),points,[r*1.03]+[r*(1-.18*k/9) for k in range(1,10)]+[.09]))
 # Thumb curls in opposite direction, across top knuckle, not between fingers.
 thumb=[radial(phi-sign*math.radians(a),r,z+h) for a,r,h in [(30,1.64,.48),(44,1.66,1.20),(25,1.59,1.80),(-10,1.43,1.99),(-45,1.38,1.86),(-69,1.25,1.65)]]
 parts.append(capsule(label+' thumb',thumb,[.56,.55,.49,.43,.33,.10]))
 # wrist leaves the palm down and outward; sleeve overlaps the last ring.
 wrist=radial(phi,3.05,z-2.13);wrist_points[label]=wrist
 parts.append(capsule(label+' wrist',[palm,radial(phi,2.1,z-1.10),radial(phi,2.65,z-1.72),wrist],[1.00,1.04,1.04,1.04]))
 bpy.ops.object.select_all(action='DESELECT')
 for o in parts:o.select_set(True)
 bpy.context.view_layer.objects.active=parts[0];bpy.ops.object.join()
 o=bpy.context.object;o.name=label+' unified closed grip'
 bpy.ops.object.transform_apply(location=True,rotation=True,scale=True)
 o.data.remesh_voxel_size=.085;bpy.ops.object.voxel_remesh()
 mod=o.modifiers.new('Smooth anatomical joins','SMOOTH');mod.factor=.8;mod.iterations=4;bpy.ops.object.modifier_apply(modifier=mod.name)
 mod=o.modifiers.new('ET geometry budget','DECIMATE');mod.ratio=min(1,3800/max(1,len(o.data.polygons)*2));bpy.ops.object.modifier_apply(modifier=mod.name)
 o.data.materials.clear();o.data.materials.append(bpy.data.materials['glove_texture'])
 uv=o.data.uv_layers.new(name='Glove UV')
 for poly in o.data.polygons:
  poly.use_smooth=True
  for li in poly.loop_indices:
   co=o.data.vertices[o.data.loops[li].vertex_index].co
   uv.data[li].uv=((co.z-z+3.4)/6.8,(math.atan2(co.y,co.x)/(2*pi)+.5))
 hands.append(o)
 # Verify each finger and thumb are one connected closed grip after remesh.
 edges={}
 for e in o.data.edges:edges[tuple(sorted(e.vertices))]=0
 for poly in o.data.polygons:
  for e in poly.edge_keys:edges[tuple(sorted(e))]+=1
 assert all(n==2 for n in edges.values()),label
 adjacency=[[] for _ in o.data.vertices]
 for e in o.data.edges:
  a,b=e.vertices;adjacency[a].append(b);adjacency[b].append(a)
 seen={0};stack=[0]
 while stack:
  for v in adjacency[stack.pop()]:
   if v not in seen:seen.add(v);stack.append(v)
 assert len(seen)==len(adjacency),(label,len(seen),len(adjacency))
make_grip('Right upper',10.4,math.radians(-38),-1)
make_grip('Left lower',5.45,math.radians(-146),1)
# Camera axes: +X forward,+Y left,+Z up. Bat sits at the right shoulder
# with the handle closer to the body; not a gun-forward pose.
scale=.69
base=Matrix(((0,1,0),(-1,0,0),(0,0,1)))
axis=Vector((.22,-.43,.875)).normalized()
rot=Vector((0,0,1)).rotation_difference(axis).to_matrix()@base
gripOrigin=Vector((20.0,-8.3,-9.6))
M=(rot*scale).to_4x4()
M.translation=gripOrigin-(rot*scale)@Vector((0,0,8))
def conv(v):return M@Vector(v)
for o in bat+hands:
 o.data.transform(M@o.matrix_world);o.matrix_world=Matrix.Identity(4)
arms={}
for side,label in [(1,'Right upper'),(-1,'Left lower')]:
 cuff=conv(wrist_points[label])
 # The wrist is covered by the first sleeve ring, with substantial overlap.
 shoulder=Vector((2.5,-side*10.0,-15.0))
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
# Continuous sleeve tubes, weighted at the elbow and cuff. Closed shoulder end.
def sleeve(label,a):
 s,e,w=a['shoulder'],a['elbow'],a['cuff']
 # from shoulder towards hand; coincident sleeve rings are avoided.
 centers=[s-Vector((1,0,0)),s,s.lerp(e,.4),s.lerp(e,.76),s.lerp(e,.94),e,e.lerp(w,.07),e.lerp(w,.23),e.lerp(w,.55),e.lerp(w,.77),e.lerp(w,.89),e.lerp(w,.96),w,w+(conv(palm_points[label])-w).normalized()*.85]
 radii=[2.1,2.32,2.25,2.05,1.95,1.91,1.91,1.85,1.72,1.62,1.55,1.45,1.27,1.13]
 # weighted transitions near elbow and wrist. Forearm and upper arm keep fixed length.
 upper=[1,1,1,1,.86,.5,.13,0,0,0,0,0,0,0]
 hand=[0]*10+[.05,.35,.85,1.0]
 N=24;verts=[];uv=[];tri=[];weights={label+'.upper':[],label+'.forearm':[],label+'.hand':[]}
 for i,(p,r) in enumerate(zip(centers,radii)):
  t=(centers[min(i+1,len(centers)-1)]-centers[max(0,i-1)]).normalized()
  ref=Vector((0,1,0));b=t.cross(ref).normalized();c=t.cross(b).normalized()
  for j in range(N+1):
   ang=j*2*pi/N;rr=r*(1+.035*sin(5*ang+i*1.7));v=p+rr*(cos(ang)*b+sin(ang)*c*.89)
   idx=len(verts);verts.append(v);uv.append((i/(len(centers)-1),j/N))
   for name,f in [(label+'.upper',upper[i]),(label+'.hand',hand[i]),(label+'.forearm',1-upper[i]-hand[i])]:weights[name].append((idx,f))
 for i in range(len(centers)-1):
  for j in range(N):
   k=i*(N+1)+j;tri.extend([(k,k+1,k+N+1),(k+1,k+N+2,k+N+1)])
 # close both ends using existing boundary vertices (sleeve opening is hidden by hand)
 for j in range(1,N-1):
  tri.append((0,j+1,j));k=(len(centers)-1)*(N+1);tri.append((k,k+j,k+j+1))
 me=bpy.data.meshes.new(label+' tailored sleeve');me.from_pydata(verts,[],tri);me.update();u=me.uv_layers.new(name='UVMap')
 for p in me.polygons:
  p.use_smooth=True
  for li in p.loop_indices:u.data[li].uv=uv[me.loops[li].vertex_index]
 o=bpy.data.objects.new(label+' articulated sleeve',me);bpy.context.collection.objects.link(o);o.data.materials.append(bpy.data.materials['sleeve_texture']);attach(o,weights);return o
sleeves=[sleeve(l,a) for l,a in arms.items()]
allmesh=bat+hands+sleeves
# Motion: 60 fps, idle -> anticipation -> forward/down strike -> recovery.
# Joint lengths are constant; the wrist attachment is rigid, no linear mesh stretch.
FPS=60;FRAMES=39
keys=[(0,0,0,0,0),(7,-27,8,-.6,2.7),(14,52,-32,1.6,-.6),(17,70,-38,1.4,-2.0),(24,25,-12,.7,-.8),(38,0,0,0,0)]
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
  palm=conv(palm_points[label]);wristbend=math.degrees((w-e).angle(D.to_3x3()@(palm-a['cuff'])))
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
  mat={'glove_texture':'stance_glove','sleeve_texture':'stance_sleeve_allies','sleeve_axis_texture':'stance_sleeve_axis'}.get(mat,mat)
  shader='models/parazit/baseball/'+mat
  ot=108;osh=ot+12*t;ost=osh+68;ox=ost+8*v;oe=ox+8*v*FRAMES
  h=struct.pack('<4s64s10i',b'IDP3',fix('s%02d'%i,64),0,FRAMES,1,v,t,ot,osh,ost,ox,oe)
  chunk.append(h+b''.join(struct.pack('<3i',*q) for q in s['tris'])+struct.pack('<64si',fix(shader,64),0)+b''.join(struct.pack('<2f',*q) for q in s['uv'])+s['data'])
 payload=b''.join(chunk);off=108+56*FRAMES
 h=struct.pack('<4si64s9i',b'IDP3',15,fix(filename,64),0,FRAMES,0,len(surfs),0,108,off,off,off+len(payload))
 (out/(filename+'.md3')).write_bytes(h+b''.join(frames)+payload)
(root/'source/export_metrics.json').write_text(json.dumps({'frames':FRAMES,'fps':FPS,'surfaces':len(surfs),'max_grip_error':max(grip_errors),'contact_ms':240},indent=2))
# First person perspective (matching exported geometry)
def aim(o,p):o.rotation_euler=(Vector(p)-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add(location=(0,0,0));cam=bpy.context.object;aim(cam,(1,0,0));cam.data.type='PERSP';cam.data.lens=16.8;cam.data.sensor_width=36;cam.data.clip_start=.1;scene.camera=cam
for pos,power,size,col in [((8,8,24),4300,18,(1,.86,.73)),((10,-19,8),2900,20,(.75,.85,1)),((32,0,10),1100,18,(1,.82,.6))]:
 bpy.ops.object.light_add(type='AREA',location=pos);o=bpy.context.object;o.data.energy=power;o.data.shape='DISK';o.data.size=size;o.data.color=col;aim(o,(20,-6,-4))
scene.world.color=(.24,.24,.24);scene.render.engine='CYCLES';scene.cycles.samples=48;scene.cycles.use_denoising=False
scene.render.resolution_x=960;scene.render.resolution_y=540;scene.render.resolution_percentage=100;scene.render.film_transparent=False;scene.render.image_settings.file_format='PNG';scene.view_settings.view_transform='AgX'
scene.frame_set(1)
for im in bpy.data.images:
 if im.source=='FILE' and not im.packed_file:im.pack()
bpy.ops.wm.save_as_mainfile(filepath=str(root/'source/PARAZIT-BaseballBat-Combined.blend'))
# render representative frames; all geometry is the evaluated animation used in exported MD3.
scene.cycles.samples=12
scene.render.resolution_percentage=65
for i in [0,14]:
 scene.frame_set(i+1);scene.render.filepath=str(root/'preview'/f'frame_{i:02}.png');bpy.ops.render.render(write_still=True)
