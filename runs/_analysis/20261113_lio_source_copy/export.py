from pathlib import Path
import tarfile,hashlib,json,sys
root=Path('/home/cat/ros2_ws/projects/go2_navigation')
entries={}
exclude={'runs','run','build','install','log','logs','runtime','results','result','data','maps','bags','.git','__pycache__','.pytest_cache'}
for source,prefix in [(root/'third_party/localization/LIO-SAM',''),(root/'config/localization/lio_sam','board_config'),(root/'patches/lio_sam','board_patches')]:
 for f in sorted(source.rglob('*')):
  if not f.is_file() or f.is_symlink():continue
  rel=f.relative_to(source)
  if any(v in exclude for v in rel.parts) or rel.parts[:2]==('config','doc') or f.suffix in {'.pyc','.pyo','.bag','.db3','.mcap','.pcd','.lvx'}:continue
  name=str(Path(prefix)/rel)
  entries[name]=f
mode=sys.argv[1]
if mode=='manifest':
 print(json.dumps({n:{'sha256':hashlib.sha256(f.read_bytes()).hexdigest(),'bytes':f.stat().st_size} for n,f in entries.items()},indent=2))
elif mode=='tar':
 with tarfile.open(fileobj=sys.stdout.buffer,mode='w|gz') as t:
  for n,f in entries.items():t.add(f,arcname=n,recursive=False)
