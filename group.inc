// Adjust only the world view, preserving the game's camera and input axes.
typedef struct {float x,y,z;} Vec;
typedef struct {U play,scene,frame; Vec focus; float pull,extra;} Rig;
#define R (*(Rig*)0x80774300u)
#define V(x) (*(Vec*)(x))
static inline float root(float x){float y;__asm__("sqrt.s %0,%1":"=f"(y):"f"(x));return y;}
static inline float min(float a,float b){return a<b?a:b;}
static inline float max(float a,float b){return a>b?a:b;}
static inline float absf(float a){return a<0?-a:a;}
static inline Vec add(Vec a,Vec b){return (Vec){a.x+b.x,a.y+b.y,a.z+b.z};}
static inline Vec sub(Vec a,Vec b){return (Vec){a.x-b.x,a.y-b.y,a.z-b.z};}
static inline Vec mul(Vec a,float f){return (Vec){a.x*f,a.y*f,a.z*f};}
static inline float dot(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float length(Vec a){return root(dot(a,a));}
static inline float ease(float current,float target){return current+(target-current)*(target>current?.27f:.105f);}
typedef int (*Cast)(U,Vec*,Vec*,Vec*,U*,int,int,int,int,U*);
static void group(U p,U v,U host){
 U frame=W(p+0x18840),scene=H(p+0xa4);
 float fov=F(v+24);
 if(!host||H(p+0x810)||B(p+0x18875)||B(p+0x1f2c)||H(p+0x16f1c)||!safe(host)||!(fov>=48&&fov<85)){
  R.play=0;return;
 }
 Vec main=V(host+36),lo=main,hi=main;
 U count=1;
 for(U slot=0;slot<3;slot++){
  if(!S.active||S.play!=p||S.host!=host||S.scene!=scene)continue;
  Vec q=V(G+36);
  lo.x=min(lo.x,q.x);lo.y=min(lo.y,q.y);lo.z=min(lo.z,q.z);
  hi.x=max(hi.x,q.x);hi.y=max(hi.y,q.y);hi.z=max(hi.z,q.z);
  count++;
 }
 if(R.play!=p||R.scene!=scene||frame-R.frame>3){
  R.focus=(Vec){0,0,0};R.pull=R.extra=0;R.play=p;R.scene=scene;
 }
 R.frame=frame;
 if(count==1&&R.pull<.3f&&R.extra<.1f&&length(R.focus)<.5f)return;
 Vec eye=V(v+40),at=V(v+52),back=sub(eye,at);
 float dist=length(back);
 if(!(dist>45&&dist<1200))return;
 back=mul(back,1/dist);
 Vec span=sub(hi,lo),center=mul(add(hi,lo),.5f);
 float width=length(span);
 if(W(0x80774600)){width=max(width,88);center.y+=7;}
 float blend=min(1,max(0,width*.032f));
 center.y+=32;
 Vec offset=mul(sub(center,at),blend);
 R.focus=add(R.focus,mul(sub(offset,R.focus),.25f));
 // Frame the group at a moderate angle; use more FOV if a wall limits travel.
 float want=max(0,width*.94f+123-dist)*blend+width*.235f;

 R.pull=ease(R.pull,min(1180,want));
 Vec target=add(at,R.focus),move=add(R.focus,mul(back,R.pull));
 move.y+=R.pull*.31f;
 Vec end=add(eye,move),hit;
 U poly,bg;
 float allowed=1,travel=length(move);
 Cast cast=(Cast)0x800c54ac;
 if(travel>1&&cast(p+0x830,&eye,&end,&hit,&poly,1,1,1,0,&bg)){
  allowed=min(1,max(0,(length(sub(hit,eye))-12)/travel));
 }
 Vec next=add(eye,mul(move,allowed));
 // Door leaves often have no camera collision. Keep the eye on the
 // party's side of a nearby doorway, gaining height in tight spaces.
 Vec anchor=main;anchor.y+=36;
 float room=1;
 if(cast(p+0x830,&anchor,&next,&hit,&poly,1,1,1,0,&bg)){
  room=min(1,max(.05f,(length(sub(hit,anchor))-12)/max(1,length(sub(next,anchor)))));
 }
 for(U door=W(p+HEAD+8*12);door;door=W(door+0x12c)){
  Vec local=sub(anchor,V(door+36));
  if(dot(local,local)>240*240)continue;
  int yaw=(short)H(door+0xbe);
  Vec normal={((float(*)(int))0x800fed84)(yaw),0,((float(*)(int))0x800fed44)(yaw)};
  float front=dot(local,normal),rear=dot(sub(next,V(door+36)),normal);
  if(front<0){front=-front;rear=-rear;}
  if(front>8&&rear<16&&rear<front){
   float t=max(0,(front-16)/(front-rear));
   Vec cross=add(local,mul(sub(next,anchor),t));
   if(dot(cross,cross)<135*135)room=min(room,t);
  }
 }
 if(room<1||allowed<1){
  allowed=min(allowed,room);
  next=add(anchor,mul(sub(next,anchor),room));
  float lift=min(1,max(0,(R.pull-160)*.004f))*min(1,(1-allowed)*4);
  // A solid wall between the team and its midpoint would fill the screen.
  if(cast(p+0x830,&anchor,&target,&hit,&poly,1,1,1,0,&bg)){
   target=at;next=eye;lift=0;
  }else{
   Vec pivot=add(anchor,mul(sub(target,anchor),.56f));
   next=add(next,mul(sub(pivot,next),lift));
  }
  Vec up=next;up.y+=(1-allowed)*(70+R.pull*.56f*lift);
  if(!cast(p+0x830,&next,&up,&hit,&poly,1,1,1,0,&bg))next=up;
  else next.y=max(next.y,hit.y-12);
 }
 float extra=min(30,width*.05f+(1-allowed)*travel*.08f);
 R.extra=ease(R.extra,extra);
 F(v+24)=min(96,fov+R.extra);
 V(v+40)=next;
 if(length(sub(target,next))>25)V(v+52)=target;
}
U sharedView(U v,U flags){
 U p=v-0xb8;
 Vec eye=V(v+40),at=V(v+52);float fov=F(v+24);
 group(p,v,W(p+HEAD));
 U result=((U(*)(U,U))0x8013f6fc)(v,flags);
 V(v+40)=eye;V(v+52)=at;F(v+24)=fov;
 return result;
}
