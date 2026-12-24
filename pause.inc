// One input pass per Play frame, before the game's native pause check.
#if HEAD == 0x1ccc
#define PLAY_UPDATE 0x80167de4u
#define PLAY_DRAW 0x80168dacu
#define PAUSED 0x16f1c
#define ART 0x8076a000u
#else
#define PLAY_UPDATE 0x8009b60cu
#define PLAY_DRAW 0x8009c798u
#define PAUSED 0x10934
#define ART 0x80584000u
#endif
#define STATE (ROSTER+0x20)
#define LOCK W(STATE+4)
#define DOWN W(STATE+8)
#define CALLER W(STATE+12)
#define FACE W(STATE+16)
#define TOUCH_LOCK W(STATE+20)
#define TOUCH_START W(STATE+24)
#define START 0x1000
#define COMBO 0x2802
void pauseInput(U p){
 if(W(STATE)!=0x50415553){
  LOCK=DOWN=CALLER=FACE=TOUCH_LOCK=TOUCH_START=0;
  W(STATE)=0x50415553;
 }
 U held=0,starts=TOUCH_START,active=1;
 TOUCH_START=0;
 for(U i=0;i<4;i++){
  U bit=1<<i,pad=p+20+i*24,slot=i-1,box=ROSTER-0x400+slot*64;
  if(i && W(box)==0x50414434){
   if(W(box+4))active|=bit;
   continue;
  }
  if(i && (B(pad+4)||!S.joined))continue;
  active|=bit;
  if((H(pad)&COMBO)==COMBO){
   held|=bit;
   H(pad)&=~COMBO;H(pad+12)&=~COMBO;
  }
  if(H(pad+12)&START){
   if(i&&(H(pad)&0x4000)&&!H(p+PAUSED))continue;
   starts|=bit;
   H(pad+12)&=~START;
  }
  H(pad)&=~START;
 }
 U toggle=((held&~DOWN)|TOUCH_LOCK)&active;
 DOWN=held;TOUCH_LOCK=0;
 U lock=LOCK&active;
 if(lock){if(toggle&lock)lock=0;}
 else lock=toggle&-toggle;
 LOCK=lock;
 starts&=lock?lock:active;
 if(starts){
  LOCK=0;
  if(!H(p+PAUSED)){
   U n=0;
   while(!(starts&(1<<n)))n++;
   CALLER=n;FACE=PICK(n)<4?PICK(n):n;
  }
  H(p+20)|=START;H(p+32)|=START;
 }
 supplies(p);
 ((void(*)(U))PLAY_UPDATE)(p);
 supplies(p);
}
// Emit texture rectangles into the overlay arena after native menu rendering.
static __attribute__((noinline)) U tile(U dl,U tex,U x,U y,U h){
#define EMIT(a,b) {W(dl)=(a);W(dl+4)=(b);dl+=8;}
 EMIT(0xe7000000,0)
 EMIT(0xfd100000,tex&0xffffff)
 EMIT(0xf5100000,0x07000000)
 EMIT(0xe6000000,0)
 EMIT(0xf3000000,0x07000000|((32*h-1)<<12)|256)
 EMIT(0xe7000000,0)
 EMIT(0xf5101000,0x80200)
 EMIT(0xf2000000,(124<<12)|((h-1)<<2))
 EMIT(0xe4000000|((x+40)<<14)|((y+h*5/4)<<2),(x<<14)|(y<<2))
 EMIT(0xe1000000,0)
 EMIT(0xf1000000,0x03330333)
 return dl;
}
void pauseDraw(U p){
 ((void(*)(U))PLAY_DRAW)(p);
 U state=H(p+PAUSED),menu=state>=4&&state<=7;
 if((!menu&&!LOCK)||W(CAST)!=0x43415354)return;
 U arena=W(p)+OPA-16,dl=W(arena);
 if(dl<0x80000000u||dl+256>W(arena+4)||dl>0x807fff00u)return;
 U id=CALLER&3,y=24;
 EMIT(0xe7000000,0)
 EMIT(0xef000cf0,0x00504240)
 EMIT(0xfcffffff,0xfffcf279)
 if(menu){
  dl=tile(dl,ART+2048*(FACE&3),262,y,32);y+=40;
 }else y=72;
 if(LOCK&&!menu){
  id=4;
  while(!(LOCK&(1<<(id-4))))id++;
 }
 dl=tile(dl,ART+8192+id*768,262,y,12);
 EMIT(0xe7000000,0)
 W(arena)=dl;
}
