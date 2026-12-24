// Retarget the opaque body after native drawing, keeping gameplay callbacks.
#define CAST 0x80720000u
static float elem(U m,U i){
 return (float)(int)(((U)H(m+i*2)<<16)|H(m+i*2+32))*(1.f/65536);
}
static void storeElem(U m,U i,float v){
 U n=(int)(v*65536.f);
 H(m+i*2)=n>>16;H(m+i*2+32)=n;
}
static void outfit(U p,U slot,U start,U end){
 if(W(CAST)!=0x43415354||start<0x80000000u||end>0x80400000u||end-start>0x4000)return;
 U rig=W(CAST+4+4*(slot+0));
 if(rig<CAST||rig>=CAST+0xc0000)return;
 U n=W(rig),dest=W(rig+4)+((W(W(p)+0x2c8)&1)*0x1000);
 if(!n||n>21)return;
 for(U q=start;q+24<=end;q+=8){
  if(W(q)!=0xdb060034||W(q+8)!=0xda380003)continue;
  U m=W(q+4),finish=q+8;
  if(m<0x80000000u||m>0x803ff000u)continue;
  for(;finish+16<=end;finish+=8)if(W(finish)==0xda380003&&W(finish+4)==m+17*64)break;
  if(finish+16>end)continue;
  finish+=16;
  while(finish+8<=end&&W(finish)==0xde000000&&B(finish+4)==6)finish+=8;
  U dl=dest+0x800;
  W(dl)=0xdb060034;W(dl+4)=dest;
  for(U j=0;j<n;j++){
   U part=rig+16+j*64,src=m+W(part)*64,parent=W(part+4),out=dest+j*64;
   U anchor=parent?dest+(parent-1)*64:m;
   for(U row=0;row<3;row++){
    for(U col=0;col<4;col++){
     U s=col==3?anchor:src;
     U k=part+16+(col==3?36:4*col),stride=col==3?4:12;
     float f=elem(s,row)*F(k)+elem(s,row+4)*F(k+stride)+elem(s,row+8)*F(k+stride*2);
     if(col==3)f+=elem(s,row+12);
     storeElem(out,4*col+row,f);
    }
   }
   for(U k=3;k<16;k+=4)storeElem(out,k,k==15?1:0);
   U cmd=dl+8+j*16;
   W(cmd)=0xda380003;W(cmd+4)=out;W(cmd+8)=0xde000000;W(cmd+12)=W(part+8);
  }
  W(dl+8+n*16)=0xdf000000;W(dl+12+n*16)=0;
  W(q)=0xde000000;W(q+4)=dl;
  for(U x=q+8;x<finish;x+=8)W(x)=W(x+4)=0;
  return;
 }
}
