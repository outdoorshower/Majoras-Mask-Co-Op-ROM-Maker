// One identity per joined port. Slots are processed in port order on the game clock.
#define PICK(i) B(ROSTER+4+(i))
static void roster(U p){
 U joined=1,used=0;
 for(U slot=0;slot<3;slot++)if(S.joined)joined|=2u<<slot;
 if(W(ROSTER)!=0x524f5354){W(ROSTER+4)=~0u;W(ROSTER)=0x524f5354;}
 for(U i=0;i<4;i++){
  U c=PICK(i);
  if(!(joined&(1u<<i))||c>3||(used&(1u<<c)))PICK(i)=255;
  else used|=1u<<c;
 }
 // Reserve defaults for all arriving players before processing changes.
 for(U i=0;i<4;i++)if((joined&(1u<<i))&&PICK(i)==255){
  U c=i;
  while(used&(1u<<c))c=(c+1)&3;
  PICK(i)=c;used|=1u<<c;
 }
 for(U i=0;i<4;i++)if(joined&(1u<<i)){
  U box=ROSTER-0x400+(i-1)*64;
  U pad=i&&W(box)==0x50414434?box+16:p+20+i*24;
  U press=H(pad+12)&0x300;
  if(press!=0x100&&press!=0x200)continue;
  U c=PICK(i),step=press==0x100?1:3;
  for(U k=0;k<3;k++){
   c=(c+step)&3;
   if(!(used&(1u<<c))){
    used=(used&~(1u<<PICK(i)))|(1u<<c);PICK(i)=c;break;
   }
  }
 }
}
static void drawPort(Call render,U p,U who,U port){
 U head=W(p)+OPA,begin=W(head);
 render(p,who);
 U id=PICK(port);
 if(id>=1&&id<=3)outfit(p,id-1,begin,W(head));
}
