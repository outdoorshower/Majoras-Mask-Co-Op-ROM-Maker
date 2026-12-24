// Wired Mario mapping: Y = C-left, L trigger = Z, plus D-down.
#define RALLY 0x2402u
#define REQUEST W(0x80774480)
#define HELD W(0x80774484)
static void place(U who,float x,float y,float z){
 F(who+36)=x;F(who+40)=y;F(who+44)=z;
 copy(who+0x108,who+36,12);
 copy(who+8,who+36,12);
 W(who+0x64)=W(who+0x68)=W(who+0x6c)=W(who+0x70)=W(who+0xad0)=0;
 W(who+0xa4)=W(who+0xa8)=W(who+0xac)=0;
 H(who+0xb68)=(int)y;H(who+0xb6a)=0;
}
#include "landing.inc"
static void rally(U a,U p,U held){
 U edges=(held&~HELD)|(REQUEST&15);
 HELD=held;REQUEST=0;
 if(!edges||!safe(a)||B(p+0x18875)||B(p+0x1f2c)||H(p+0x16f1c))return;
 U players[4]={a,0,0,0};
 for(U slot=0;slot<3;slot++)if(S.active&&S.play==p&&S.host==a&&safe(G))players[slot+1]=G;
 U src=0;
 for(U i=0;i<4;i++)if((edges&(1u<<i))&&players[i]){src=players[i];break;}
 if(!src)return;
 U n=0;
 for(U i=0;i<4;i++){
  U who=players[i];
  if(!who||who==src)continue;
  nearby(p,who,src,n);
  n++;
 }
}
