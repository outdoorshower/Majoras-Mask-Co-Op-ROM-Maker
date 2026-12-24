from extract import *
from oot import encode,crc
import hashlib
assert hashlib.md5(d).hexdigest()=='2a0a8acb61538235bc1094d297fb6556'
d=bytearray(d)
syms={l.split()[2]:int(l.split()[0],16) for l in Path('symbols').read_text().splitlines()}
jal=lambda x:0xc000000|((x>>2)&0x3ffffff)
pack=lambda *x:struct.pack('>%dI'%len(x),*x)
blob=Path('payload.bin').read_bytes()
assert len(blob)==0x4e04 and syms['update']==0x80770000
assert not any(blob[0x4000:0x4220]+blob[0x4300:0x4640]) and syms["native_draw"]==0x80774e00
payload=blob.ljust(0x4f00,b'\0')+pack(0x27bdffe8,0xafbf0014,jal(syms['launch']),0,0x8fbf0014,0x27bd0018,0x8e223cb0,0x03e00008,0x8e0e0000)
for addr,old,new in [(0x1683f4,jal(0x8013f6fc),jal(syms["sharedView"])),(0x168f9c,jal(0x80167de4),jal(syms['pauseInput'])),(0x169050,jal(0x80168dac),jal(syms['pauseDraw'])),(0x175ce4,0x0c02258c,0),(0x174c4c,0x3c188078,0x3c188072),(0xb9744,0x0320f809,jal(syms['update'])),(0xba088,0xc02e681,jal(syms['draw'])),(0xba5a8,0xc02e681,jal(syms['draw'])),(0x16a2e4,0x8e223cb0,jal(0x80774f00)),(0x16a2e8,0x8e0e0000,0)]:
 i=addr-0xa5ac0
 assert c[i:i+4]==pack(old)
 c[i:i+4]=pack(new)
# AudioLoad_Init uses physical ROM offsets instead of the DMA table.
shift=0x5000+len(Path('mask-guest.bin').read_bytes())
for pc,base in [(0x190e5c,0x46af0),(0x190e70,0x20700),(0x190e84,0x97f70)]:
 def load(v):return pack(0x3c050000|((v+32768)>>16),0x24a50000|(v&65535))
 i=pc-0xa5ac0
 assert c[i:i+8]==load(base)
 c[i:i+8]=load(base+shift)
out=encode(c)
cut=0x20700;bank=Path('mask-guest.bin').read_bytes()
assert len(bank)<0x50000
gap=0x5000+len(bank);extra=max(0,len(out)-(b-a))
end=0
for t in range(0x1a500+48,cut,16):
 v,y,m,n=struct.unpack_from('>4I',d,t)
 if not y:break
 if m==0xffffffff:continue
 assert m>=cut
 end=max(end,n or m+y-v)
 step=gap+(extra if m>=b else 0)
 struct.pack_into('>II',d,t+8,m+step,m+step+len(out) if m==a else n+step if n else 0)
assert end+gap+extra<len(d) and d[end:]==bytes(i&255 for i in range(end,len(d)))
d[b+gap+extra:end+gap+extra]=d[b:end]
d[a+gap:a+gap+len(out)]=out
d[cut+gap:a+gap]=d[cut:a]
pc=0x80080000+cut-4096
src=pc+128
loader=pack(0x3c080000|(src>>16),0x35080000|(src&65535),0x3c09a077,0x240a0000|len(payload),
 0x8d0b0000,0x25080004,0xad2b0000,0x254afffc,0x1540fffb,0x25290004,
 0x3c08800a,0x35084700,0x3c09a072,0x3c0a0000|(len(bank)>>16),0x354a0000|(len(bank)&65535),
 0x8d0b0000,0x25080004,0xad2b0000,0x254afffc,0x1540fffb,0x25290004,
 0x3c09a077,0xad204000,0xad204004,0xad204020,0xad204024,0xad204040,0xad204044,
 *struct.unpack_from('>II',d,4096),0x08020002,0)
assert len(loader)<=128 and pc+0x5000==0x800a4700
d[cut:cut+gap]=(loader.ljust(128,b'\0')+payload).ljust(0x5000,b'\0')+bank
d[4096:4104]=pack(0x08000000|((pc>>2)&0x3ffffff),0)
assert d[0x123c:0x1240]==pack(0x8fa50018)
d[0x123c:0x1240]=pack(0x3c058072)
assert gap==shift and d[cut+gap:0x5e06e0+gap]==Path("original.z64").read_bytes()[cut:0x5e06e0]
d[16:24]=crc(d)
assert len(d)==33554432
Path('MaskParty.z64').write_bytes(d)
print(hashlib.sha256(d).hexdigest())
