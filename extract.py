from pathlib import Path
import struct
from oot import decode
d=Path('original.z64').read_bytes()
v,e,a,b=struct.unpack_from('>4I',d,0x1a500+31*16)
print(*map(hex,(v,e,a,b)),d[a:a+12])
c=decode(d[a:b])
Path('code').write_bytes(c)
