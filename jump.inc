// Take only fresh A presses in free play. Let native interactions win.
#ifdef MASK
#define JSTATE 0x80774618
#define BG 0x90
#define FLAGS 0xa6c
#define DOOR 0x37c
#define ITEM 0x388
#define TALK 0xa88
#define VY 0x68
#define PAUSED 0x16f1c
#define TRANS 0x18875
#define CS 0x1f2c
#define LEAP __attribute__((noinline))
#else
#define JSTATE 0x80484628
#define BG 0x88
#define FLAGS 0x66c
#define DOOR 0x41c
#define ITEM 0x428
#define TALK 0x684
#define VY 0x60
#define PAUSED 0x10934
#define TRANS 0x11e15
#define CS 0x1d6c
#define LEAP MORE
#endif
static LEAP void leap(U a,U p,U i){
 U foot=H(a+BG),s=JSTATE+i;
 if(foot&1)B(s)=0;
 if(!(H(p+32)&0x8000)||OWNER(i)||!(foot&1)&&B(s)!=1)return;
 if((H(p+20)&0x4010)||(foot&32)||!safe(a)||H(p+PAUSED)||B(p+TRANS)||B(p+CS)||
    (W(a+FLAGS)&0x08401000)||B(a+DOOR)||W(a+ITEM)||W(a+TALK))return;
#ifdef MASK
 if(i&&nearDoor(a,p))return;
#endif
 H(p+32)&=0x7fff;
 H(a+BG)=foot&~3;
 F(a+VY)=B(s)?9.f:10.f;
 B(s)++;
}
