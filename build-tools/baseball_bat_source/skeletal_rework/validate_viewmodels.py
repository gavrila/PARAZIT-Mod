from pathlib import Path
import struct,json,math
root=Path(__file__).resolve().parents[1]
summary=[]
for path in sorted((root/'pak/models/parazit/baseball').glob('*.md3')):
 data=path.read_bytes()
 ident,version,name,flags,nframes,ntags,nsurfs,nskins,offframe,offtag,offsurf,offend=struct.unpack_from('<4si64s9i',data)
 assert ident==b'IDP3' and version==15 and offend==len(data) and 1<=nsurfs<=32
 assert (nframes,ntags)==((1 if path.name=='bat.md3' else 39),0)
 assert offframe==108 and offtag==offframe+56*nframes and offsurf==offtag
 allframes=[[] for _ in range(nframes)]
 start=offsurf;nv=nt=0;shaders=[]
 for i in range(nsurfs):
  ident,name,flags,frames,sh,verts,tris,ot,osh,ost,ox,oe=struct.unpack_from('<4s64s10i',data,start)
  assert ident==b'IDP3' and frames==nframes and sh==1 and 0<verts<=4096 and 0<tris<=8192
  assert (ot,osh,ost,ox,oe)==(108,108+tris*12,108+tris*12+68,108+tris*12+68+verts*8,108+tris*12+68+verts*8+frames*verts*8)
  for t in range(tris):assert all(0<=idx<verts for idx in struct.unpack_from('<3i',data,start+ot+12*t))
  shader=struct.unpack_from('<64s',data,start+osh)[0].split(b'\0')[0].decode()
  assert shader.startswith('models/parazit/baseball/');shaders.append(shader)
  for f in range(frames):
   for j in range(verts):
    x,y,z,n=struct.unpack_from('<3hH',data,start+ox+8*(f*verts+j));allframes[f].append((x/64,y/64,z/64))
  nv+=verts;nt+=tris;start+=oe
 assert start==offend
 for f,points in enumerate(allframes):
  bbox=struct.unpack_from('<10f',data,offframe+56*f)
  assert all(bbox[k]-.02<=p[k]<=bbox[3+k]+.02 for p in points for k in range(3))
 if nframes>1: assert allframes[0]!=allframes[14] and allframes[0]==allframes[-1]
 summary.append({'file':path.name,'frames':nframes,'surfaces':nsurfs,'vertices':nv,'triangles':nt,'shaders':shaders,'checks':'PASS'})
metrics=json.loads((root/'source/rig_metrics.json').read_text());ex=json.loads((root/'source/export_metrics.json').read_text())
assert len(metrics)==39 and ex['max_grip_error']<.005
for row in metrics:
 for a in row['arms'].values():
  assert 20<a['elbow_deg']<175 and 0<=a['wrist_bend_deg']<60
  assert a['upper_length']==12.3 and a['forearm_length']==13.5
print(json.dumps({'models':summary,'rig':{'checks':'PASS','max_grip_error':ex['max_grip_error'],'frames':39,'fps':60,'max_wrist_bend_deg':max(a['wrist_bend_deg'] for row in metrics for a in row['arms'].values())},'ET_Legacy_live':'NOT_TESTED'},indent=2))
