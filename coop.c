typedef unsigned int U;
typedef unsigned char Byte;
typedef void (*Call)(U,U);
#define M(t,x) (*(volatile t *)(x))
#define W(x) M(U,x)
#define H(x) M(unsigned short,x)
#define B(x) M(Byte,x)
#define F(x) M(float,x)
#define G (0x80775000u+slot*0x1000)
#define HEAD 0x1ccc
typedef struct {U joined,active,scene,room,play,host,frame,parked;} Party;
#define S (*(volatile Party*)(0x80774000u+slot*32))
volatile U native_draw=0x800b9a04;
static void copy(U to,U from,U n){
 for(U i=0;i<n;i+=4) W(to+i)=W(from+i);
}
static int safe(U a){
 return !B(a+0x394) && !(W(a+0xa6c)&0x200008e0) && !W(a+0x34c) && !W(a+0x390) && !W(a+0x120);
}
#include "rally.inc"
#include "doors.inc"
static void clearContact(U g){
 // Player clones skip Actor_UpdateAll's CollisionCheck_ResetDamage.
 W(g+0xa4)=W(g+0xa8)=W(g+0xac)=W(g+0xb8)=0;
}
static void spawn(U a,U p,U slot){
 for(U i=0;i<0xd78;i+=4){
  U v=W(a+i);
  W(G+i)=v-a<0xd78?G+(v-a):v;
 }
 W(G+0x120)=W(G+0x124)=W(G+0x128)=W(G+0x12c)=0;
 W(G+0x380)=W(G+0x388)=W(G+0x730)=0;
 for(U i=0;i<12;i+=4) F(G+0x58+i)*=0.88f;
 // The initial camera looks across the tower ramp from the side.
 if(H(p+0xa4)==111 && F(a+0x24)<-245 && F(a+0x2c)<-690){
  F(G+0x24)+=32+slot*16;
  F(G+0x2c)+=slot*42;
 }else nearby(p,G,a,slot);
 clearContact(G);copy(G+0x108,G+36,12);
 S.parked=0;
 S.scene=H(p+0xa4);S.room=B(p+0x186e0);S.play=p;S.host=a;S.active=1;
}
#include "cast.inc"
#define ROSTER 0x80774500u
#define OPA 0x2b0
#include "roster.inc"
#include "carry.inc"
#include "catchup.inc"
#define MASK
#include "near.inc"
#include "jump.inc"
void update(U a,U p){
 Call run=(Call)W(a+0x138);
 if(B(a+2)==10&&guestDoor(a,p,run))return;
 U held=(H(p+20)&RALLY)==RALLY;
 if(a==W(p+HEAD)&&!H(a)&&B(a+2)==2){
  for(U slot=0;slot<3;slot++){
  U pad=p+0x2c+slot*24,f=W(p+0x18840);
  // One mailbox per virtual pad. Derive edges on the game clock.
  U box=0x80774100+slot*64;
  if(W(box)==0x50414434){
   S.joined=W(box+4);
   pad=box+16;
   U last=W(pad),cur=W(box+8),press=(cur&~last)|W(box+12);
   W(box+12)=0;
   W(pad)=cur;H(pad+4)=0;
   H(pad+6)=last>>16;H(pad+8)=last;H(pad+10)=0;
   W(pad+12)=press&0xffff0000;H(pad+16)=0;
   H(pad+18)=(last&~cur)>>16;H(pad+20)=cur;H(pad+22)=0;
  }
  else if(B(pad+4)) S.joined=0;
  else if(H(pad+12)&0x1000) S.joined=!S.joined;
  if(!S.joined||S.host!=a||S.play!=p||S.scene!=H(p+0xa4)||S.room!=B(p+0x186e0)
   || f<S.frame ||B(p+0x18875)) S.active=S.parked=0;
  else if((B(p+0x1f2c)||!safe(a))&&S.active){S.active=0;S.parked=1;}
  W(0x80774200)=a;W(0x80774204)=p;S.frame=f;
  if(S.joined&&!B(p+0x18875)&&!B(p+0x1f2c)&&!H(p+0x16f1c)&&safe(a)&&W(a+0x13c)){
   if(S.parked){S.parked=0;S.active=1;}
   if((H(pad)&RALLY)==RALLY)held|=2u<<slot;
   if(!S.active)spawn(a,p,slot);
   else if(B(G+0x14b)!=B(a+0x14b)||!safe(G)){
    float x=F(G+36),y=F(G+40),z=F(G+44);
    spawn(a,p,slot);place(G,x,y,z);
   }
   B(0x80774490+slot)=!!(H(pad+12)&0x8000);
   U old[6];
   copy((U)old,p+20,24);copy(p+20,pad,24);
   for(U i=0;i<24;i+=6) H(p+20+i)&=0xc010;
   if(riding(G,slot+1,pad))for(U k=0;k<24;k+=4)W(p+20+k)=0;
   copy(G+0x108,G+0x24,12);
   W(p+HEAD)=G;
   leap(G,p,slot+1);run(G,p);clearContact(G);
   W(p+HEAD)=a;
   copy(p+20,(U)old,24);
   if(!W(G+0x13c)||B(p+0x18875)) S.active=0;
  }
 }
 }
 if(a==W(p+HEAD)&&!H(a)&&B(a+2)==2)roster(p);
 int host=a==W(p+HEAD)&&!H(a)&&B(a+2)==2;
 U press=H(p+32),forward=host&&W(0x807744a0)==a&&W(0x807744a4)==W(a+0x380)&&B(a+0x37c);
 if(host)W(0x807744a0)=0;
 // A door can lead to another part of the same room, with no scene change.
 U door=host && !(W(a+0xa6c)&0x20000000) && B(a+0x37c)>0 && B(a+0x37c)<=5 && W(a+0x380);
 if(forward)H(p+32)|=0x8000;
 U saved[6];int mute=host&&riding(a,0,p+20)&&!forward&&safe(a);
 if(mute){copy((U)saved,p+20,24);for(U k=0;k<24;k+=4)W(p+20+k)=0;}
 if(host&&!forward)leap(a,p,0);
 run(a,p);
 if(mute)copy(p+20,(U)saved,24);
 if(forward)H(p+32)=press;
 if(door && (W(a+0xa6c)&0x20000000)){
  // Wait for the native door animation to finish before placing the party.
  for(U slot=0;slot<3;slot++)S.active=S.parked=0;
 }
 if(host){rally(a,p,held);catchup(a,p);carry(a,p);}
}
void draw(U p,U a){
 Call render=(Call)native_draw;
 for(U slot=0;slot<3;slot++) if(S.active&&S.play==p&&S.host==a&&a==W(p+HEAD)&&W(G+0x13c))passengerDraw(render,p,a,slot+1);
 if(a==W(p+HEAD))passengerDraw(render,p,a,0);else drawPort(render,p,a,0);
}

#define SAVE 0x801ef670u
#include "supplies.inc"
// Only replace the attract-mode launch. Ordinary doors and respawns stay native.
void launch(void){
 if(W(SAVE+0x3ca8)!=1)return;
 W(SAVE+0x3ca8)=0;W(SAVE+0x3ca0)=0;
 ((void (*)(void))0x80144968)();
 W(SAVE)=0xd800;B(SAVE+5)=0;W(SAVE+8)=0;
 H(SAVE+0xc)=0x6000;W(SAVE+0x18)=1;B(SAVE+0x20)=4;
 W(SAVE+0x3cb0)=0;B(SAVE+0x3dbf)=1;
 H(SAVE+0x3f16)=0xffff;H(SAVE+0x3f4a)=0;H(SAVE+0x3f4e)=0xffff;
 H(SAVE+0x3f52)=0;B(SAVE+0x3f55)=0xff;
 H(SAVE+0x34)=H(SAVE+0x36)=0x140;
 supplies(0);
 W(0x80774600)=W(0x80774604)=0;W(0x80774208)=1;
}
#include "group.inc"
#include "pause.inc"
