// Pick a supported spot on this side of the door. Check beyond the feet
// as well, so contact with a teammate can't push a guest off a narrow ledge.
typedef struct {float x,y,z;} Point;
typedef int (*Line)(U,Point*,Point*,Point*,U*,int,int,int,int,U*);
__attribute__((section(".spots"))) static void nearby(U p,U who,U src,U rank){
 static const signed char dirs[8][2]={{32,0},{22,22},{0,32},{-22,22},{-32,0},{-22,-22},{0,-32},{22,-22}};
 Point from={F(src+36),F(src+40)+20,F(src+44)},hit;
 U poly,bg;
 for(U j=0;j<8;j++){
  U k=(j+(rank==1?4:rank==2?2:0))&7;
  float dx=dirs[k][0],dz=dirs[k][1];
  Point to={from.x+dx*1.35f,from.y,from.z+dz*1.35f};
  if(((Line)0x800c55c4)(p+0x830,&from,&to,&hit,&poly,1,1,1,0,&bg))continue;
  float y=0;
  int ok=1;
  for(int n=0;n<2;n++){
   y=((float(*)(U,U*,U*,Point*))0x800c40b4)(p+0x830,&poly,&bg,&to);
   if(y<from.y-36||y>from.y-6){ok=0;break;}
   to.x=from.x+dx;to.z=from.z+dz;
  }
  if(!ok)continue;
  for(U slot=0;slot<3;slot++)if(S.active&&G!=who&&G!=src){
   float x=F(G+36)-to.x,z=F(G+44)-to.z;
   if(x*x+z*z<625)ok=0;
  }
  if(ok){place(who,to.x,y,to.z);return;}
 }
 place(who,from.x,from.y-20,from.z);
}
