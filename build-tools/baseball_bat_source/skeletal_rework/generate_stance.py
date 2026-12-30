"""Generate original skeletal melee animation from the user's local ET rig.
Never exports the supplied mesh, textures, or existing animation frames.
Requires numpy/scipy; optional matplotlib for local diagnostic previews.
"""
import argparse, struct, zipfile, json, math
from pathlib import Path
import numpy as np
from scipy.spatial.transform import Rotation, Slerp
ap=argparse.ArgumentParser()
ap.add_argument('pak0',type=Path)
ap.add_argument('--out',type=Path, default=Path(__file__).resolve().parents[1]/'pak/animations/parazit')
ap.add_argument('--inspect',action='store_true')
args=ap.parse_args(); out=args.out;out.mkdir(parents=True,exist_ok=True)
z=zipfile.ZipFile(args.pak0)
p=z.read('animations/human/base/body.mdx')
ident,ver,_,n,b,fo,bo,tp,end=struct.unpack_from('<4si64s6i',p)
assert (ident,ver,b)==(b'MDXW',2,53) and end==len(p) and bo==fo+n*(52+12*b)
info=[struct.unpack_from('<64siffi',p,bo+80*i) for i in range(b)]
names=[a[0].split(b'\0')[0].decode() for a in info]
parents=np.array([a[1] for a in info]);length=np.array([a[3] for a in info])
def unit(v):
 n=np.linalg.norm(v);assert n>1e-8;return v/n
def eul(m):return Rotation.from_matrix(m.T).as_euler('ZYX',degrees=True)[[1,0,2]]
def mat(v):return Rotation.from_euler('ZYX',np.asarray(v)[[1,0,2]],degrees=True).as_matrix()
def short(v):return int((round(v*65536/360)+32768)%65536-32768)
def dirangle(v):
 x,y,z=unit(v);return np.array([-math.degrees(math.asin(np.clip(z,-1,1))),math.degrees(math.atan2(y,x))])
def readframe(f):
 off=fo+(52+12*b)*f
 root=np.array(struct.unpack_from('<13f',p,off)[10:]);a=np.array(struct.unpack_from('<'+'h'*(b*6),p,off+52)).reshape(b,6)*360/65536
 mats=Rotation.from_euler('ZYX',a[:,[1,0,2]],degrees=True).as_matrix().transpose(0,2,1)
 dirs=Rotation.from_euler('ZYX',np.stack([a[:,5],a[:,4],np.zeros(b)],axis=-1),degrees=True).as_matrix()[:,:,0]
 pos=np.zeros((b,3))
 for i,(_,par,_,dist,_) in enumerate(info):
  pos[i]=root if par<0 else pos[par]+dirs[i]*dist
 return pos,mats
# Read reference to calibrate skeletal axes/attachment only. New arm poses,
# finger curls and all time curves are generated independently.
refP,refR=readframe(1094)
def align(a,b):
 a=unit(a);b=unit(b);cross=np.cross(a,b)
 if np.linalg.norm(cross)<1e-8:
  if a@b>0:return np.eye(3)
  return Rotation.from_rotvec(unit(np.cross(a,[1,0,0] if abs(a[0])<.9 else [0,1,0]))*np.pi).as_matrix()
 return Rotation.from_rotvec(unit(cross)*math.acos(np.clip(a@b,-1,1))).as_matrix()
def solve_elbow(s,w,L1,L2,pole):
 v=w-s;d=np.linalg.norm(v);u=unit(v)
 if not abs(L1-L2)+.01<d<L1+L2-.01:raise ValueError(('unreachable',s,w,d,L1,L2))
 x=(L1**2-L2**2+d*d)/(2*d);r=math.sqrt(max(0,L1**2-x*x));p=unit(pole-u*(pole@u))
 return s+x*u+r*p
# Anatomical coordinate system: X forward, Y left, Z up.
def around_axis(axis,hint):
 axis=unit(axis);right=unit(hint-axis*(hint@axis));up=np.cross(axis,right)
 return np.column_stack((axis,right,up))
def pose(grip,axis,twist=0, crouch=0,phase=0,move=0,release=0):
 axis=unit(np.array(axis,dtype=float));G=np.array(grip,dtype=float)
 # Geometry of the bat: local +X points toward the barrel; grip centers at -1 and -5.95.
 B=around_axis(axis,np.array([1.,0.,0.]))
 if twist:B=Rotation.from_rotvec(axis*twist).as_matrix()@B
 P=refP.copy();R=refR.copy()
 # procedurally authored torso turn/root bob. Reference used only to preserve joint conventions.
 root_shift=np.array([0.,0.,-crouch+(.35*math.sin(phase*2) if move else 0)])
 P+=root_shift;G+=root_shift
 # Neutral torso remains stable so the existing locomotion layer can blend leg motion.
 # Bake authored arm positions using calibrated actual bone lengths.
 for side,shoulder,elbow,hand in [('R',27,28,29),('L',8,9,10)]:
  sign=1 if side=='R' else -1
  # thumbs point toward barrel; knuckles travel around the shaft.
  # Use distinct left/right hands and orient palm on opposed sides.
  # Palm local +Y is the curl direction (observed in neutral-to-grip frame).
  radial=unit(B[:,1]*.70-B[:,2]*(.72*sign))
  y=-radial
  zaxis=axis if side=='R' else -axis
  x=unit(np.cross(y,zaxis))
  H=np.column_stack((x,y,zaxis))
  longitudinal=(-1.05 if side=='R' else -5.95)*0.90  # 90% visual bat scale: recalibrated grip points
  target=G+axis*longitudinal
  # Palm center lies ~2.1 units from wrist along its signed local X.
  palm_local=np.array([2.95,1.00,0.0])
  wrist=target-H@palm_local
  if side=='L' and release:wrist+=np.array([-1.0,4.0,-3.0])*release
  sh=P[shoulder]
  if side=='R':
   anatomical=np.array([.15,-1.0,-.80])
   ideal=unit(wrist-H[:,0]*length[hand]-sh)
   pole=ideal*.80+anatomical*.55
  else:
   # Left elbow stays outside the ribcage: forward, left and down, away from torso.
   anatomical=np.array([.50,1.10,-.60])
   ideal=unit(wrist-H[:,0]*length[hand]-sh)
   pole=ideal*.90+anatomical*.40
  E=solve_elbow(sh,wrist,length[elbow],length[hand],pole)
  P[elbow]=E;P[hand]=wrist
  R[shoulder]=align(refP[elbow]-refP[shoulder],E-sh)@refR[shoulder]
  R[elbow]=align(refP[hand]-refP[elbow],wrist-E)@refR[elbow]
  R[hand]=H
  # Finger root offsets measured from the real rig, then use an authored curl
  # with separate phalange lengths and flexion rather than an A-pose.
  fwd=np.array([1.,0.,0.])
  curl=np.array([0.,1.,0.])
  for j,start in enumerate([hand+1,hand+4,hand+7,hand+10,hand+13]):
   for k,i in enumerate(range(start,start+3)):
    par=parents[i]
    if k==0:
     v=refR[hand].T@(refP[i]-refP[hand])
     if j==0:v=unit(v+np.array([0.,.35,0.]))
     else:v=unit(v+np.array([0.,.0,0.]))
    else:
     alpha=math.radians(([34,62] if j==0 else [48+j*2,88-j*2])[k-1])
     if j==0:v=unit(fwd*math.cos(alpha)+curl*math.sin(alpha)+np.array([0,0,-.55 if side=='R' else .55]))
     else:v=unit(fwd*math.cos(alpha)+curl*math.sin(alpha))
    if release and side=='L': # release pose will be implemented in separate clip; no fake contact
     v=unit(v*(1-release)+fwd*release)
    P[i]=P[par]+H@v*length[i]
    # Preserve the calibrated bone-local skin offset; rotate finger from its reference direction.
    rel=refR[hand].T@(refP[i]-refP[par])
    R[i]=H@align(rel,v)@refR[hand].T@refR[i]
 return P,R,G,B
def local_tags(m):
 h=struct.unpack_from('<4si64s2f5i',m);o=h[-2];tags={}
 for k in range(h[-3]):
  name,*rest=struct.unpack_from('<64s9fi3f3i',m,o);tags[name.split(b'\0')[0].decode()]=(rest[9],np.array(rest[:9]).reshape(3,3).T,np.array(rest[10:13]));o+=rest[-1]
 return tags
models=[a for a in z.namelist() if a.startswith('models/players/temperate/') and a.endswith('/body.mdm')]
tags=[local_tags(z.read(a)) for a in models]
assert len(models)==10
tag=tags[0]['tag_weapon'];assert tag[0]==29
# Verify exact tag transforms across all classes, not only medic.
assert all(t['tag_weapon'][0]==29 and np.max(np.abs(t['tag_weapon'][1]-tag[1]))<1e-4 and np.max(np.abs(t['tag_weapon'][2]-tag[2]))<1e-4 for t in tags)
# Fixed local correction between right-hand tag and bat. Computed on desired
# grip, and verified in each generated frame; NOT a guessed angle.
def tag_pose(P,R):
 i,A,v=tag
 return P[i]+R[i]@v,R[i]@A
idle_grip=np.array([8.4,-7.0,34.4]);idle_axis=np.array([-.32,-.34,.885])
p0,r0,g0,b0=pose(idle_grip,idle_axis,.39)
T0,A0=tag_pose(p0,r0);offset=A0.T@(g0-T0);rot=A0.T@b0
# Clip data: 60 FPS, 39 frames for swing, original ready/idle. Upper-body tracks
# will be used with existing lower-body locomotion. The root is fixed in each
# animation; full-body walking is intentionally not exported as stock animation.
clips={};frames=[]
def append(name,seq,loop):
 start=len(frames);frames.extend(seq);clips[name]={'start':start,'count':len(seq),'loop':len(seq) if loop else 0}
def interp(keys,t):
 for a,b in zip(keys,keys[1:]):
  if a[0]<=t<=b[0]:
   f=(t-a[0])/(b[0]-a[0]);f=f*f*(3-2*f)
   g=np.array(a[1])*(1-f)+np.array(b[1])*f
   ax=Slerp([0,1],Rotation.from_matrix(np.stack([around_axis(np.array(a[2]),np.array([1.,0.,0.])),around_axis(np.array(b[2]),np.array([1.,0.,0.]))])))([f]).as_matrix()[0][:,0]
   return g,ax
 return np.array(keys[-1][1]),np.array(keys[-1][2])
idle=[pose(idle_grip+[0.,0.,.20*math.sin(2*math.pi*i/60)],idle_axis,.39) for i in range(60)]
append('parazit_bat_idle',idle,True)
keys=[(0,idle_grip,idle_axis),(7,[7.9,-6.9,35.8],[-.50,-.32,.805]),(14,[11.2,-1.4,26.6],[.59,.66,.46]),(17,[13.2,-2.4,25.2],[.85,.45,.20]),(24,[9.7,-2.9,30.7],[.18,.38,.9]),(38,idle_grip,idle_axis)]
append('parazit_bat_attack',[pose(*interp(keys,i),float(np.interp(i,[0,7,14,17,24,38],[.39,.43,.70,.80,.30,.39]))) for i in range(39)],False)
for name,amp,count,drop in [('walk',.45,48,1.1),('run',.75,36,2.4),('crouch',.18,60,2.0)]:
 append('parazit_bat_'+name,[pose(idle_grip+[amp*.3*math.sin(i*2*math.pi/count),0,-drop+amp*math.sin(i*2*math.pi/count)],idle_axis,.39) for i in range(count)],True)
throwkeys=[(0,idle_grip,idle_axis),(6,[7.9,-6.9,35.8],[-.50,-.32,.805]),(13,[11.2,-5.4,35.2],[.35,-.12,.93]),(16,[14.2,-3.9,32.2],[.8,.12,.58]),(24,[11.2,-2.9,29.7],[.65,.3,.7]),(38,idle_grip,idle_axis)]
append('parazit_bat_throw',[pose(*interp(throwkeys,i),float(np.interp(i,[0,6,13,16,24,38],[.39,.43,.48,.65,.45,.39])),release=float(np.interp(i,[0,5,12,24,38],[0,0,1,1,0]))) for i in range(39)],False)
# World attachment is constant iff all poses share hand-to-bat local relation.
errors=[];angleerrors=[];wristangles=[];raw=[]
for P,R,G,B in frames:
 t,a=tag_pose(P,R)
 wristangles.extend(float(np.degrees(np.arccos(np.clip(unit(P[h]-P[el])@R[h,:,0],-1,1)))) for h,el in [(10,9),(29,28)])
 errors.append(float(np.linalg.norm(t+a@offset-G)))
 angleerrors.append(float(np.max(np.abs(a@rot-B))))
 # conservative bounds based on authored bone positions plus existing model margins.
 lo=np.minimum(P.min(0)-7,[-18,-20,-25]);hi=np.maximum(P.max(0)+7,[18,20,45])
 hdr=struct.pack('<13f',*lo,*hi,0,0,0,float(max(np.linalg.norm(lo),np.linalg.norm(hi))),*P[0])
 data=bytearray(hdr)
 for i in range(b):
  ang=eul(R[i])
  d=dirangle(P[i]-P[parents[i]]) if parents[i]>=0 else [0.,0.]
  data.extend(struct.pack('<6h',*(short(v) for v in [*ang,0,*d])))
 # Position roundtrip uses the same fixed distances and quantized bone directions.
 checkpos=np.zeros_like(P)
 for i in range(b):
  a=struct.unpack_from('<6h',data,52+12*i);rot2=mat([a[4]*360/65536,a[5]*360/65536,0])
  checkpos[i]=P[0] if parents[i]<0 else checkpos[parents[i]]+rot2[:,0]*length[i]
 assert np.max(np.linalg.norm(checkpos-P,axis=1))<.02
 raw.append(data)
print("attachment errors",max(errors),max(angleerrors));assert max(errors)<.005 and max(angleerrors)<.005
# Bone hierarchy record necessary for compatibility; no original frame bytes are copied.
boneinfo=b''.join(struct.pack('<64siffi',name.encode().ljust(64,b'\0'),int(par),float(w),float(dist),int(flags)) for name,(_,par,w,dist,flags) in zip(names,info))
payload=b''.join(raw);bo2=96+len(payload)
hdr=struct.pack('<4si64s6i',b'MDXW',2,b'animations/parazit/bat_stance.mdx'.ljust(64,b'\0'),len(raw),b,96,bo2,tp,bo2+len(boneinfo))
(out/'bat_stance.mdx').write_bytes(hdr+payload+boneinfo)
(out/'bat_stance.aninc').write_text(''.join(f'{name} {d["start"]} {d["count"]} {d["loop"]} 60 0 0 0\n' for name,d in clips.items()))
report={'bone_count':b,'class_models':len(models),'clips':clips,'tag_weapon_bone':names[tag[0]],'attachment_tag_local_offset':offset.tolist(),'attachment_axes_columns':rot.T.tolist(),'max_attachment_error':max(errors),'max_axis_error':max(angleerrors),'max_wrist_axis_angle_deg':max(wristangles),'game_test':'NOT_TESTED','note':'Original upper-body pose candidate; requires animation script dispatch and engine test.'}
(out/'bat_stance_integration.json').write_text(json.dumps(report,indent=2))
# Diagnostic skeleton and actual local skin vertices for offline inspection only.
# Do not export the supplied character meshes.
if args.inspect:
 import matplotlib
 matplotlib.use('Agg')
 import matplotlib.pyplot as plt
 from mpl_toolkits.mplot3d.art3d import Poly3DCollection
 def mesh():
  m=z.read('models/players/temperate/allied/medic/body.mdm');h=struct.unpack_from('<4si64s2f5i',m);off=h[6];surfs=[]
  for i in range(h[5]):
   ident,name,shader,*a=struct.unpack_from('<i64s64s11i',m,off)
   nv,ov,nt,ot=a[3:7];vpos=off+ov;weights=[]
   for _ in range(nv):
    nw=struct.unpack_from('<i',m,vpos+20)[0];vpos+=24;l=[]
    for __ in range(nw):
     k,w,x,y,zz=struct.unpack_from('<if3f',m,vpos);vpos+=20;l.append((k,w,np.array([x,y,zz])))
    weights.append(l)
   tr=np.array(struct.unpack_from('<'+'i'*(nt*3),m,off+ot)).reshape(-1,3)
   surfs.append((weights,tr));off+=a[-1]
  return surfs
 surfs=mesh()
 def render_frame(idx,P,R,G,B,path):
  fig=plt.figure(figsize=(12,5),facecolor='#161b20')
  for j,(el,az) in enumerate([(7,-38),(7,-90),(5,0)]):
   ax=fig.add_subplot(1,3,j+1,projection='3d',facecolor='#161b20')
   for k,(weights,tr) in enumerate(surfs):
    v=np.array([sum(w*(P[i]+R[i]@loc) for i,w,loc in row) for row in weights])
    ax.add_collection3d(Poly3DCollection(v[tr],facecolors=['#797f6d','#a19478','#5b6452','#a19478'][k],edgecolor='none',alpha=.95,shade=True))
   for i in range(1,b):
    if i not in range(11,26) and i not in range(30,45):continue
    q=np.array([P[parents[i]],P[i]])
    ax.plot(*q.T,color='#e7ae65',linewidth=.65)
   # original bat schematic, matches authored local grip points.
   rings=[(-11.4,1.2),(-9.5,.75),(1.2,.75),(6,1),(15,1.7),(28,2),(31,1.3)]
   vv=[]
   for x,r in rings:
    vv.extend(G+B@np.array([x,r*math.cos(a),r*math.sin(a)]) for a in np.linspace(0,2*np.pi,20,endpoint=False))
   q=np.array(vv);fs=[]
   for i in range(len(rings)-1):
    for k in range(20):fs.append([i*20+k,i*20+(k+1)%20,(i+1)*20+(k+1)%20,(i+1)*20+k])
   ax.add_collection3d(Poly3DCollection(q[fs],facecolors='#a86c35',edgecolor='none',shade=True))
   ax.set(xlim=(-28,35),ylim=(-32,32),zlim=(-25,64));ax.set_box_aspect((63,64,89));ax.view_init(el,az);ax.set_axis_off()
  plt.tight_layout(pad=0);fig.savefig(path,dpi=130,facecolor=fig.get_facecolor());plt.close(fig)
 for idx in [0,67,74,77]:
  render_frame(idx,*frames[idx],Path(__file__).resolve().parents[2]/f'inspection_{idx}.png')
print(json.dumps(report,indent=2))
