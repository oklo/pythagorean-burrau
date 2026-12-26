#include "validate.hpp"
#include <map>
#include <tuple>
const Iv pi(M_PI,above(M_PI));
const int mesh=4096;
long long cost=0;
Clock regular(Mode m,int i){
 static map<int,Clock> memo;
 i=(i%mesh+mesh)%mesh;
 if(!memo.count(i)){
  Iv t=(i>mesh/2?i-mesh:i)*pi/mesh;
  Iv x=1,y=t,tmp=-square(t);
  for(int j=24;j>=1;j--){
   x=1+x*tmp/(2*j*(2*j-1));
   y=t+y*tmp/(2*j*(2*j+1));
  }
  x=x+spread(1e-40);y=y+spread(1e-40);
  memo[i]={Core,1,square(x),-2*x*y};
 }
 Clock c=memo[i];c.mode=m;return c;
}
int directions=0;bool boundZeros=false;
bool walk(Cloud& f,Mode m,int i,int end,double tol,bool positive=false){
 int k=mesh/16;
 while(i<end){
  Clock c=regular(m,i);
  k=min({m==Tail?mesh/8:mesh/16,k*2,end-i});
  for(;;k/=2){
   if(k<=0)return false;
   Iv h=k*pi/mesh;
   Clock t=c;t.r=c.r+spread(h.b);t.s=c.s+spread(2*h.b);
   t.r=Iv(max(0.,t.r.a),min(1.,t.r.b));
   Box w;cost++;
   if(f.advance(c,t,h,tol,w)){
    if(positive&&w[1].a<=0)return false;
    if(boundZeros && w[0].a<=0 && w[0].b>=0){
     if(w[1].a<=0&&w[1].b>=0)return false;
     if((directions%2==0)==(w[1].a>0))directions++;
     else if(!directions)return false;
    }
    break;
   }
  }
  i+=k;
 }
 return true;
}
Box initial(double a,int col=0,int n=80){
 static map<tuple<double,int,int>,Box> known;
 auto key=make_tuple(a,col,n);
 if(known.count(key))return known[key];
 Iv t=(Iv(n)+a)*1.5*pi;
 double b=cbrt(t.mid()*t.mid());Iv w=Iv(b)+spread(2e-12);
 assert(w.a>44&& (Iv(w.a)*w.a*w.a).b<square(t).a&&(Iv(w.b)*w.b*w.b).a>square(t).b);
 Iv h=inverse(w),p=root(h),h2=square(h),h3=h2*h;
 const Iv C=5./64;
 Box init={-w-C*h+spread((.0141*h3).b),2*p*(1-C*h2)+spread((.0801*h2*h2*p).b),
  (col?p*(1+h2/64):1+C*h2)+spread((h3*p).b),
  (col?1+15*h2/64:5*p*h/16)+spread(h3.b)};
 Cloud f(init,true);
 assert(walk(f,Tail,-n*mesh,-mesh,n>100?4e-17:1e-13));
 return known[key]=f.center;
}
Box start(double a,double b,int col=0,int m=80){
 Box x=initial(a,col,m),y=initial(b,col,m);
 for(int j=0;j<4;j++)x[j]=unite(x[j],y[j]);
 return {x[0],x[1],-x[0]*x[2],-x[1]*x[2]+x[3]/(-x[0])};
}
Box central(double a,double b,int col){
 Cloud f(start(a,b,col,512));
 assert(walk(f,Core,-mesh,0,2e-15,true));
 Box w=f.hull();printf("at zero %.11g %.11g col %d ",a,b,col);print(w);return w;
}
void scatter(){
 double l=-.07390964,r=-.07390912;
 assert(central(l,l,0)[0].a>0&&central(r,r,0)[0].b<0);
 Box x=central(l,r,0),y=central(l,r,1);
 Iv a=x[2],c=x[3],b=y[2],d=y[3];
 Box M={a*d+b*c,2*b*d,2*a*c,a*d-b*c};
 printf("M11 M12 M21 detC ");print(M);
 assert(M[0].a>.006839&&M[0].b<.007092&&M[1].a>2.24318&&M[1].b<2.24362&&M[2].a>-.44581&&M[2].b<-.44566);
}
bool launch(Iv q,int dir){
 Cloud f({0,Iv(2.67),0,0},true);
 Iv c0=dir*root(1-q);
 const double dt=1./64;
 for(int j=0;j<400;j++){
  Iv t=dt*j,w=-q*square(t),x=1,y=t;
  for(int k=32;k>0;k--){
   x=1+x*w/(2*k*(2*k-1));y=t+y*w/(2*k*(2*k+1));
  }
  x=x+spread(1e-40);y=y+spread(1e-40);
  Iv u=x+c0*y,p=c0*x-q*y;
  Iv U=u+spread(dt),P=p+spread(dt);
  if(dir<0&&P.b>=0)return false;
  Box tube;cost++;
  if(!f.advance({Launch,q,square(u),2*p*u},{Launch,q,square(U),2*P*U},dt,1e-6,tube))return false;
  if(dir>0){
   if(tube[1].a<=0)return false;
   if((f.center[0]*square(f.center[1])).a>4)return true;
  }else{
   if(tube[0].a<=0&&tube[1].a<=0)return false;
   if(f.center[1].b<0)return true;
  }
 }
 return false;
}
int late(Iv q,int dir){
 if(launch(q,dir))return 1;
 if(q.b-q.a<1e-8){print(q);puts(" FAILED");exit(1);}
 return late({q.a,q.mid()},dir)+late({q.mid(),q.b},dir);
}
int done[2][5],leaves,checks;
double highest=-100;
int test(double a,double b){
 Cloud f(start(a,b));
 for(int j=1;j<=4;j++){
  if(!walk(f,Core,(j==1?-1:j-1)*mesh,j*mesh,1e-12))return 0;
  auto [z,v,x,u]=f.hull();
  if(z.b<0||v.b<0){done[0][j]++;return 1;}
  if(z.a>2){
   Iv bound=z*u-x*v+.77*max(0.,x.b)/(square(z)*root(z));
   if(bound.b<0){highest=max(highest,bound.b);done[1][j]++;return 1;}
  }
  if(v.a<=0){
   if(u.a<=0&&u.b>=0)return 0;
   checks++;
  }
 }
 return 0;
}
void cover(double a,double b){
 if(test(a,b)){leaves++;return;}
 if(b-a<1.e-8){printf("fail %.10g %.10g\n",a,b);exit(1);}
 double c=.5*(a+b);
 cover(a,c);cover(c,b);
}
void early(){
 Cloud f(start(-.078125,-.078125)),g(start(.296875,.296875));
 assert(walk(f,Core,-mesh,0,1e-13,true)&&walk(g,Core,-mesh,824,1e-13,true));
 print(f.hull());print(g.hull());
 assert(f.hull()[0].a>0&&g.hull()[0].b<0&&regular(Core,824).r.b<.65625);
 for(int j=-10;j<38;j++){
  cover(j/128.,(j+1)/128.);
  printf("i=%d n=%d work=%lld\n",j,leaves,cost);fflush(stdout);
 }
 printf("leaves %d worst bound %.13g\n",leaves,highest);
 for(int j=1;j<=4;j++)printf("k=%d sign %d remainder %d\n",j,done[0][j],done[1][j]);
}
Iv example(double a,double b,int k,int n,Iv target,int depth=0){
 boundZeros=true;directions=0;
 Cloud f(start(a,b));
 if(walk(f,Core,-mesh,k*mesh,4e-14)){
  auto [z,v,x,u]=f.hull();
  Iv h=u*.5;
  if((n%2?z.a>0:z.b<0)&&directions<=n&&h.a>target.a&&h.b<target.b){
   if(a==b)return v;
   return h;
  }
 }
 assert(a<b&&depth<16);
 double c=(a+b)*.5;
 return unite(example(a,c,k,n,target,depth+1),example(c,b,k,n,target,depth+1));
}
void signs(){
 auto check=[](int i,int k,int n,Iv t){
  double a=i/256.,b=(i+1)/256.;
  Iv l=example(a,a,k,n,t),r=example(b,b,k,n,t);
  assert((l*r).b<0);
  printf("bracket %d k=%d count=%d vL vR xprime ",i,k,n);
  print(l);print(r);print(example(a,b,k,n,t));puts("");
 };
 check(50,1,1,{.200001,.239999});
 check(24,2,1,{-.023999,-.002501});
 check(103,1,2,{86.001,102.999});
}
int main(int argc,char** argv){
 setbuf(stdout,nullptr);
 if(argc==1||*argv[1]=='m')scatter();
 if(argc==1||*argv[1]=='l')for(int dir:{-1,1})printf("dir %d late boxes %d\n",dir,late({0,.65625},dir));
 if(argc==1||*argv[1]=='e')early();
 if(argc==1||*argv[1]=='s')signs();
 printf("attempts %lld\n",cost);
}
