// Port-keyed links. No nesting or cycles. Reset across gameplay transitions.
#define OWNER(i) B(0x80774600u+(i))
#define SWING(i) B(0x80774604u+(i))
#define RELEASE(i) B(0x80774608u+(i))
#define SAVED_OC(i) B(0x8077460cu+(i))
static U actor(U host,U i){return i?0x80774000u+i*0x1000:host;}
__attribute__((section(".catchup"))) static U active(U host,U p,U i){
 if(!i)return safe(host);
 U slot=i-1;
 return S.active&&S.play==p&&S.host==host&&safe(G);
}
static U carrying(U i){
 for(U j=0;j<4;j++)if(OWNER(j)==i+1)return 1;
 return 0;
}
static U riding(U who,U port,U pad){
 RELEASE(port)=H(pad+12)>>15;
 if(!OWNER(port))return 0;
 B(who+0x52a)|=SAVED_OC(port);
 return 1;
}
static void carry(U host,U p){
 if(H(p+0x16f1c))return;
 for(U i=0;i<4;i++){
  U who=actor(host,i),parent=OWNER(i);
  if(!parent)continue;
  U driver=actor(host,parent-1);
  if(!active(host,p,i)||!active(host,p,parent-1)||RELEASE(i)||B(p+0x18875)){
   B(who+0x52a)|=SAVED_OC(i);OWNER(i)=0;
   if(active(host,p,i)&&active(host,p,parent-1))nearby(p,who,driver,i%3);
  }
 }
 for(U i=0;i<4;i++){
  U src=actor(host,i);
  if(!active(host,p,i)||B(src+0xadb)!=1){SWING(i)=0;continue;}
  if(SWING(i)||OWNER(i)||carrying(i))continue;
  U yaw=H(src+0xbe),spin=B(src+0xada)>=30;
  float sx=((float(*)(int))0x800fed84)((short)yaw),sz=((float(*)(int))0x800fed44)((short)yaw);
  U pick=4;float best=spin?6400:3600;
  for(U j=0;j<4;j++){
   if(j==i||OWNER(j)||carrying(j)||!active(host,p,j))continue;
   U other=actor(host,j);
   float x=F(other+36)-F(src+36),z=F(other+44)-F(src+44),y=F(other+40)-F(src+40);
   float d=x*x+z*z,dot=x*sx+z*sz;
   if(d>=best||y*y>1296||(!spin&&(dot<=0||dot*dot<.16f*d)))continue;
   Point a={F(src+36),F(src+40)+24,F(src+44)},b={a.x+x,a.y+y,a.z+z},hit;
   U poly,bg;
   if(((Line)0x800c55c4)(p+0x830,&a,&b,&hit,&poly,1,1,1,0,&bg))continue;
   pick=j;best=d;
  }
  if(pick<4){
   SWING(i)=1;OWNER(pick)=i+1;
   SAVED_OC(pick)=B(actor(host,pick)+0x52a)&1;
  }
 }
 for(U i=0;i<4;i++)if(OWNER(i)){
  U who=actor(host,i),driver=actor(host,OWNER(i)-1);
  B(who+0x52a)&=~1;
  clearContact(who);
  place(who,F(driver+36),F(driver+40),F(driver+44));
  H(who+0xbe)=H(who+0x32)=H(who+0xad4)=H(driver+0xbe);
 }
}
// Change only the drawing pose. Native joint data stays intact between frames.
static void passengerDraw(Call render,U p,U host,U i){
 U who=actor(host,i);
 if(!OWNER(i)){drawPort(render,p,who,i);return;}
 U joints=W(who+0x260)+24;
 if(joints<0x80000000u||joints>=0x807fff00u){drawPort(render,p,who,i);return;}
 U saved[9],pos[3];copy((U)saved,joints,36);copy((U)pos,who+36,12);
 int yaw=(short)H(who+0xbe);
 F(who+36)-=9*((float(*)(int))0x800fed84)(yaw);
 F(who+44)-=9*((float(*)(int))0x800fed44)(yaw);
 F(who+40)+=16;
 for(int k=0;k<2;k++){
  U thigh=joints+18*k;
  H(thigh+2)+=k?-5700:5700;H(thigh+4)+=14600;H(thigh+10)-=15000;
 }
 drawPort(render,p,who,i);
 copy(joints,(U)saved,36);copy(who+36,(U)pos,12);
}
