import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

if not __debug__:
    sys.exit('Run without -O so revision and patch guards remain enabled.')
root = Path(__file__).resolve().parent
from oot import rom
import models


def read(path, digest):
    data = rom(path)
    if hashlib.md5(data).hexdigest() != digest:
        sys.exit(f'Unsupported input {path}. Expected big-endian MD5 {digest}')
    return data


parser = argparse.ArgumentParser()
parser.add_argument('backup',type=Path)
parser.add_argument('output',type=Path)
parser.add_argument('--cast',type=Path,help='Optional Ocarina US 1.2 backup for guest models')
args = parser.parse_args()
raw = read(args.backup,'2a0a8acb61538235bc1094d297fb6556')
cast = read(args.cast,'57a9719ad547c516342e1a15d5c28c3d') if args.cast else None
with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    for pattern in ('*.py','*.inc','*.c','Makefile'):
        for src in root.glob(pattern):
            shutil.copy(src,work)
    (work/'original.z64').write_bytes(raw)
    (work/'mask-guest.bin').write_bytes(models.build(cast,0x80720000,317440))
    subprocess.run(['make'],cwd=work,check=True)
    subprocess.run([sys.executable,'standalone.py'],cwd=work,check=True)
    with args.output.open('xb') as f:
        f.write((work/'MaskParty.z64').read_bytes())
