#include "validate.hpp"
// Coefficients of the graph from ordinary products, square roots and reciprocals.
// Store degrees as (total degree, degree in P).
const int N=46;
struct Bi{
 Iv t[N+1][N+1];
 Iv& at(int d,int i){return t[d][i];}
};
Iv mixed(Bi& x,Bi& y,int d,int i){
 Iv s=0;
 for(int k=1;k<d;k++)
  for(int j=max(0,i+k-d);j<=min(k,i);j++)
   s=s+x.at(k,j)*y.at(d-k,i-j);
 return s;
}
Bi x,y,dist[2],cube[2],grav[2],sq[2];
const Iv lx=(1+root(7))/2,ly=(1+root(19))/2,ell=root(3)/2;
void coefficients(){
 x.at(1,1)=y.at(1,0)=1;
 for(int d=1;d<=N;d++)for(int i=0;i<=d;i++){
  auto& u=x.at(d,i);auto& v=y.at(d,i);
  Iv w=lx*i+ly*(d-i);
  for(int pass=d==1?1:0;pass<=1;pass++){
   Iv fx=0,fy=0;
   for(int m=0;m<2;m++){
    Iv h=m-.5;
    Bi &D=dist[m],&C=cube[m],&G=grav[m],&S=sq[m];
    S.at(d,i)=mixed(x,x,d,i)+mixed(y,y,d,i)+2*(h*u+ell*v);
    D.at(d,i)=(S.at(d,i)-mixed(D,D,d,i))/2;
    C.at(d,i)=D.at(d,i)+S.at(d,i)+mixed(D,S,d,i);
    G.at(d,i)=-C.at(d,i)-mixed(G,C,d,i);
    fx=fx-h*G.at(d,i)-mixed(x,G,d,i);
    fy=fy-ell*G.at(d,i)-mixed(y,G,d,i);
   }
   if(pass==0){
    u=fx/(w*(w-1)-1.5);v=fy/(w*(w-1)-4.5);
   }
  }
 }
}
Box saddle(Iv c){
 Iv P[N+1],Q[N+1];P[0]=Q[0]=1;
 for(int i=1;i<=N;i++){P[i]=P[i-1]/128;Q[i]=Q[i-1]*(c/1000);}
 Box v;
 for(int d=N;d>0;--d)for(int i=0;i<=d;i++){
  Iv w=lx*i+ly*(d-i);
  Iv xx=x.at(d,i)*P[i]*Q[d-i],yy=y.at(d,i)*P[i]*Q[d-i];
  v[0]=v[0]+xx;v[1]=v[1]+w*xx;v[2]=v[2]+yy;v[3]=v[3]+w*yy;
 }
 v[2]=v[2]+ell;
 for(auto& z:v)z=z+spread(4e-17);
 return v;
}
Clock clockAt(Mode m,Iv t){if(m==Join)return {m,0,square(t),2*t};return {m,0,1,0};}
double clearance=1,radial=1,Htop=-1e5;
int countSteps=0;
bool run(Iv c,Box& answer,bool verbose){
 Cloud f(saddle(c));
 int sign=-1;
 double localD=1,localR=1,localH=-100;
 for(auto m:{In,Join,Out}){
  double t=m==In?-2:m==Join?-1:0,stop=m==In?0:m==Join?1:4.5;
  double h=.0625;
  while(t<stop){
   h=min({h*2,stop-t,.125});
   if(t<0)h=min(h,-t);
   Box w;
   Clock r;
   for(;;h*=.5){
    r=clockAt(m,Iv(t,t+h));
    if(h<1e-7)return false;
    if(f.advance(clockAt(m,t),r,h,4e-17,w))break;
   }
   countSteps++;
   auto [a,v,b,u]=w;
   Iv radius=square(a)+square(b);
   if(radius.a<=0)return false;
   localR=min(localR,radius.a);
   for(double p:{-.5,.5})localD=min(localD,(square(a+p*r.r)+square(b)).a);
   Iv deriv=a*v+b*u+(m==In?-2:(m==Out?2:0))*radius;
   if(deriv.a>0)sign=1;
   else if(deriv.b<0){if(sign!=-1)return false;}
   else{
    if(m!=Join)return false;
    // d(Z.V)/dt in physical time
    Iv second=square(v)+square(u);
    for(double p:{-.5,.5}){
     Iv dx=a+p*r.r,dist=square(dx)+square(b);
     second=second-(a*dx+square(b))/(root(dist)*dist);
    }
    if(second.a<=0||r.r.a<=0)return false;
    if(sign<0)sign=0;
   }
   t+=h;
   if(t==0&&m==Join){
    auto [xx,vx,yy,vy]=f.hull();Iv H=xx*vy-yy*vx;
    if(verbose){printf("join H ");print(H);puts("");}
    if(H.b>=-.5)return false;
    localH=H.b;
   }
  }
  if(verbose){printf("mode %d ",m);print(f.hull());}
  if(m!=Out){
   array<Box,4> A={};for(int i=0;i<4;i++)A[i][i]=1;
   A[1][0]=A[3][2]=-2;
   Box w=f.center;w[1]=w[1]-2*w[0];w[3]=w[3]-2*w[2];f.map(A,w);
  }
 }
 if(sign!=1)return false;
 clearance=min(clearance,localD);radial=min(radial,localR);Htop=max(Htop,localH);
 answer=f.hull();return true;
}
int leaves;
Box total;
double Emax;
void verify(Iv c,int depth=0){
 Box w;
 if(run(c,w,false)){
  auto [a,v,b,u]=w;
  Iv E=square(u+b/2)+Iv(.95,above(.95))*square(b);
  if(a.a> -1.22899&&a.b< -1.17101&&v.size()<.11999&&b.a>0&&E.b<.010989){
   Emax=max(Emax,E.b);
   for(int i=0;i<4;i++)total[i]=leaves?unite(total[i],w[i]):w[i];
   leaves++;return;
  }
 }
 assert(depth<14);
 verify({c.a,c.mid()},depth+1);verify({c.mid(),c.b},depth+1);
}
int main(){
 setbuf(stdout,nullptr);
 coefficients();
 Iv c(.175147105,.17514725);
 print(saddle(c));
 Box l,r;
 assert(run(c.a,l,true));assert(run(c.b,r,true));
 assert(l[0].a>-1.17899&&l[1].a>.04001&&r[0].b<-1.21101&&r[1].b<-.04001);
 verify(c);print(total);
 printf("%d cells, Emax %.12g, min pole dist^2 %.10g min radius^2 %.10g H upper %.12g steps %d\n",leaves,Emax,clearance,radial,Htop,countSteps);
}
