import io
import os
import re
import sys
import tarfile
import xml.etree.ElementTree as ET

config = '/unitree/etc/cyclonedds_noshm.xml'
data = open(config, 'rb').read()
root = ET.fromstring(data)
if root.find('.//Security') is None:
    raise SystemExit('DDS Security configuration absent')
files = {os.path.basename(config): (config, data)}
for element in root.iter():
    value = (element.text or '').strip()
    if value.startswith('file:'):
        path = '/' + value[5:].lstrip('/')
        if not re.fullmatch(r'/(unitree|root)/[A-Za-z0-9_./-]+', path) or '..' in path:
            raise SystemExit('unexpected DDS credential path')
        name = os.path.basename(path)
        if name in files and files[name][0] != path:
            raise SystemExit('colliding DDS credential filenames')
        content = open(path, 'rb').read()
        if not content:
            raise SystemExit('empty DDS credential')
        files[name] = (path, content)
with tarfile.open(fileobj=sys.stdout.buffer, mode='w|gz') as output:
    for name, (_, content) in files.items():
        info = tarfile.TarInfo(name)
        info.mode = 0o600
        info.size = len(content)
        output.addfile(info, io.BytesIO(content))
