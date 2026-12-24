import struct,hashlib,zipfile
title='ZELDA PARTY TEST'
def decode(d):
 assert d[:4]==b'Yaz0'
 n=int.from_bytes(d[4:8],'big')
 out=bytearray()
 i=16
 while len(out)<n:
  flags=d[i];i+=1
  for k in range(7,-1,-1):
   if flags>>k&1:out.append(d[i]);i+=1
   else:
    off=((d[i]&15)<<8)+d[i+1]+1
    m=d[i]>>4;i+=2
    if not m:m=d[i]+18;i+=1
    else:m+=2
    for _ in range(m):out.append(out[-off])
   if len(out)>=n:break
 assert len(out)==n
 return out
def encode(d):
 out=bytearray(b'Yaz0'+struct.pack('>I',len(d))+bytes(8))
 def match(i):
  end=min(len(d)-i,273)
  if end<3:return 0,0
  a=max(0,i-4096);p=d.rfind(d[i:i+3],a,i+2)
  m=2;b=0
  while p>=a:
   j=3
   while j<end and d[p+j]==d[i+j]:j+=1
   if j>m:m=j;b=i-p-1
   if j==end:break
   p=d.rfind(d[i:i+m+1],a,p+m)
  return m,b
 i=0
 while i<len(d):
  f=len(out);out.append(0)
  for k in range(7,-1,-1):
   m,b=match(i)
   if m<3 or match(i+1)[0]>m+1:
    out[f]|=1<<k;out.append(d[i]);i+=1
   else:
    if m<18:out.extend(((m-2)*16+(b>>8),b&255))
    else:out.extend((b>>8,b&255,m-18))
    i+=m
   if i>=len(d):break
 out.extend(bytes(-len(out)%16))
 assert decode(out)==d
 return out
def patch(c):
 words=list(struct.unpack('>%dI'%(len(c)//4),c))
 def stores(i,offsets):return words[i]>>26==41 and words[i]&65535 in offsets
 jr=0x03e00008
 hits=[]
 for i in range(120,len(words)-16):
  if not stores(i,(0xc04c,0x13cc)):continue
  if jr not in words[i-1:i+5]:continue
  for j in range(i-22,i):
   if not stores(j,(0xacae,0x2e)) or jr not in words[j-1:j+4]:continue
   ret=next(r for r in range(j-1,j+4) if words[r]==jr)
   start=ret+2
   while words[start]==0:start+=1
   if not start<=i or not any(x>>26==33 and x&65535 in (0xc04c,0x13cc) for x in words[start:i]):continue
   end=next(r for r in range(i-1,i+5) if words[r]==jr)
   if end+2-start<5:continue
   prev=max((r for r in range(j-20,j-1) if words[r]==jr),default=-1)
   if prev<0:continue
   for h in range(prev-96,prev-5):
    if words[h]>>16!=0x27bd or not words[h]&0x8000:continue
    if not any(x>>16==0xafbf for x in words[h:h+10]):continue
    if jr in words[h:prev] or not any(stores(t,(0xacb0,0x30)) for t in range(h,prev+2)):continue
    if not any(x>>26==3 and x&0x3ffffff==(0x116e0//4+h) for x in words[:220000]):continue
    hits.append((h,start))
 assert len(hits)==1,('expected one health/wallet pair',hits)
 h,r=hits[0]
 # Health_ChangeBy returns alive after refilling to current capacity.
 struct.pack_into('>5I',c,h*4,0x3c088012,0x8509acae,0xa509acb0,jr,0x24020001)
 # Rupees_ChangeBy restores 500 and clears pending deductions.
 struct.pack_into('>5I',c,r*4,0x3c088012,0x240901f4,0xa509acb4,jr,0xa500c04c)
 print('validated locations',hex(0x800116e0+h*4),hex(0x800116e0+r*4))
def build(src):
 d=bytearray(src)
 if d[:2]==b'7\x80':d[::2],d[1::2]=d[1::2],d[::2]
 if d[:4]==bytes.fromhex('40123780'):d=bytearray(b''.join(d[i:i+4][::-1] for i in range(0,len(d),4)))
 assert hashlib.md5(d).hexdigest()=='57a9719ad547c516342e1a15d5c28c3d'
 assert crc(d)==d[16:24]
 t=0x7960+27*16
 v,e,a,b=struct.unpack_from('>4I',d,t)
 assert 0x101000<a and 0x100000<e-v<0x180000
 c=decode(d[a:b]) if b else d[a:a+e-v]
 assert len(c)==e-v
 patch(c)
 if b:
  out=encode(c)
  # Relocate the following compressed files together only if more room is needed.
  extra=max(0,len(out)-(b-a))
  if extra:
   assert extra%16==0
   rows=[]
   for u in range(t+16,0x10000,16):
    x,y,p,q=struct.unpack_from('>4I',d,u)
    if not y:break
    if p==0xffffffff:continue
    assert b<=p and p%16==0
    rows.append((u,p,q,q or p+y-x))
   end=max(r[-1] for r in rows)
   assert end+extra<=len(d) and (not any(d[end:end+extra]) or d[end:]==bytes(i&255 for i in range(end,len(d))))
   d[b+extra:end+extra]=d[b:end]
   for u,p,q,_ in rows:struct.pack_into('>II',d,u+8,p+extra,q+extra if q else 0)
  d[a:a+len(out)]=out
  if extra:struct.pack_into('>I',d,t+12,a+len(out))
  d[16:24]=crc(d)
  assert decode(d[a:a+len(out)])==c
 else:d[a:a+len(c)]=c
 d[32:52]=title.encode().ljust(20)
 return d
def crc(d):
 a=b=c=e=f=g=0xdf26f436
 mask=0xffffffff
 for i in range(0x1000,0x101000,4):
  x=struct.unpack_from('>I',d,i)[0]
  r=((x<<(x&31))|(x>>(32-(x&31))))&mask
  if g+x>mask:e=(e+1)&mask
  g=(g+x)&mask
  c^=x
  f=(f+r)&mask
  b^=r if b>x else g^x
  a=(a+(struct.unpack_from('>I',d,0x750+(i&255))[0]^x))&mask
 return struct.pack('>II',g^e^c,f^b^a)
def rom(p):
 if p.suffix.lower()!='.zip':return p.read_bytes()
 with zipfile.ZipFile(p) as z:
  a,=[i for i in z.infolist() if i.file_size==33554432 and not i.filename.startswith('__MACOSX')]
  return z.read(a)
