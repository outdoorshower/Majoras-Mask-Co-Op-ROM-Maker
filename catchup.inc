// Give the camera time to frame the party. Use a separate grace period per port.
__attribute__((noinline,section(".catchup"))) static void catchup(U a,U p){
 for(U slot=0;slot<3;slot++){
  U timer=0x80774610+slot;
  if(!S.active||S.host!=a||S.play!=p||!safe(a)||!safe(G)||H(p+0x16f1c)||
     B(p+0x18875)||B(p+0x1f2c)||OWNER(slot+1)||OWNER(0)==slot+2){
   B(timer)=0;continue;
  }
  float x=F(G+36)-F(a+36),y=F(G+40)-F(a+40),z=F(G+44)-F(a+44);
  if(x*x+y*y+z*z<=950.f*950.f){B(timer)=0;continue;}
  if(++B(timer)>=20){B(timer)=0;nearby(p,G,a,slot);}
 }
}
