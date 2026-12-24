// Let the original door actor perform facing, lock and schedule checks.
// Only hand an accepted guest request to the native scene controller.
static int guestDoor(U door,U p,Call run){
 U host=W(p+HEAD);
 if(!host||!safe(host)||B(p+0x18875)||B(p+0x1f2c)||B(host+0x37c)||W(0x807744a0))return 0;
 for(U slot=0;slot<3;slot++){
  if(!S.active||S.play!=p||S.host!=host||!safe(G)||(!B(0x80774490+slot)&&H(door)!=0x100))continue;
  float x=F(door+36)-F(G+36),z=F(door+44)-F(G+44);
  if(x*x+z*z>10000)continue;
  B(G+0x37c)=0;W(G+0x380)=0;
  W(p+HEAD)=G;run(door,p);W(p+HEAD)=host;
  U type=B(G+0x37c);
  if(W(G+0x380)==door && (type==1||type==2||type==4||type==5)){
   place(host,F(G+36),F(G+40),F(G+44));
   H(host+0xbe)=H(host+0x32)=H(host+0xad4)=H(G+0xbe);
   W(host+0x37c)=W(G+0x37c);W(host+0x380)=door;
   W(0x807744a0)=host;W(0x807744a4)=door;
  }
  B(G+0x37c)=0;W(G+0x380)=0;
  return 1;
 }
 return 0;
}
