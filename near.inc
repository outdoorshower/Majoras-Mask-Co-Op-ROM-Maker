// Guest door checks run later in the same frame, after player updates.
static __attribute__((noinline,section(".near"))) int nearDoor(U a,U p){
 for(U d=W(p+HEAD+8*12);d;d=W(d+0x12c)){
  float x=F(a+36)-F(d+36),y=F(a+40)-F(d+40),z=F(a+44)-F(d+44);
  if(x*x+z*z<55*55&&y*y<55*55)return 1;
 }
 return 0;
}
