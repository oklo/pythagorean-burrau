// Numerical estimate of the two constants in (9a) using only limiting equations.
// Modified midpoint extrapolation, uniform steps within each chart.
#define SOLVE
#include "full.cpp"
using V=array<D,4>;
V shift(V x,V y,D h){
 for(int i=0;i<4;i++)x[i]=x[i]+h*y[i];return x;
}
V diff(V x,V y){for(int i=0;i<4;i++)x[i]=x[i]-y[i];return x;}
template<int P,class Func> V forward(V x,D t,D h,Func field){
 V rows[P];
 for(int j=0;j<P;j++){
  int n=2*j+2;
  D dh=h/n;
  V a=x,b=shift(a,field(t,a),dh);
  for(int i=1;i<n;i++){
   V u=shift(a,field(t+i*dh,b),2*dh);
   a=b;b=u;
  }
  V w=shift(b,diff(shift(a,field(t+h,b),dh),b),.5);
  for(int k=0;k<j;k++){
   D l=(j-k)*(j-k);
   V old=rows[k];rows[k]=w;
   w=shift(w,diff(w,old),l/((j+1)*(j+1)-l));
  }
  rows[j]=w;
 }
 return rows[P-1];
}
double ex=1.1984,nu,lx=(1+sqrt(7.))/2;
void euler(){
 for(int j=0;j<9;j++){
  double a=1/(ex+.5),b=1/(ex-.5);
  ex-=(2*ex-a*a-b*b)/(2+2*(a*a*a+b*b*b));
  nu=sqrt(a*a*a+b*b*b-2.25);
 }
}
V past(double a,int m){
 double w=pow((a+m)*1.5*M_PI,2./3),y=w+5./64/w,v=-2/sqrt(w)*(1-5./64/w/w);
 double l=5./16/w/sqrt(w),rho=1+5./64/w/w;
 V X={y,v,y*rho/2,(l/y+rho*v)/2};
 auto field=[](D t,V x){
  double r=cos(hi(t));r*=r;
  D d=x[0]*x[0]+.25*r*r,g=r/(sqrt(d)*d);
  return V{x[1]*r,-2*x[0]*g,x[3]*r,x[2]*g*(-2+1.5*r*r/d)};
 };
 // Longer steps far back.
 for(int i=m;i>0;i--){
  int k=i>20?4:16;
  for(int j=0;j<k;j++)X=forward<8>(X,(D(j)/k-1)*PI,PI/k,field);
 }
 return X;
}
V fall(V x,double end){
 auto field=[](D t,V x){
  D d=x[0]*x[0]+.25,g=1/(d*sqrt(d));
  double a=tanh(hi(t));
  return V{x[1],x[0]*(2-2*g)+x[1]*a,x[3],x[2]*(2-2*g+1.5*g/d)+x[3]*a};
 };
 for(double t=0;t<end;t+=.125){
  x=forward<9>(x,t,.125,field);
  if(hi(x[0])<.7||hi(x[0])>2.2)return x;
 }
 return x;
}
double incoming(int m,double end){
 double l=.44,r=.47;
 V x=past(l,m),y=past(r,m);
 auto neg=[&](V p){return hi(p[0])<sqrt(.75);};
 if(!neg(fall(x,5))||neg(fall(y,5))){printf("bracket failed ");printf("%.10g %.10g\n",hi(fall(x,5)[0]),hi(fall(y,5)[0]));exit(1);}
 for(int j=0;j<14;j++){
  double a=(l+r)*.5;
  V p=past(a,m);
  if(neg(fall(p,end))){x=p;l=a;}else{y=p;r=a;}
 }
 D b=0,c=1;V f;
 for(int j=0;j<80;j++){
  D a=(b+c)/2;
  f=fall(shift(x,diff(y,x),a),end);
  if(neg(f))b=a;else c=a;
 }
 double A=hi(f[2])*pow(cosh(end),-lx);
 printf("m %d end %g alpha %.12g A %.12g\n",m,end,l+(r-l)*hi(b),A);
 return pow(128*A,1/lx)*exp(-2);
}
V central(D z){
 // Linear interpolation between the centers of the two enclosed t=-1/3 states.
 // This locates an approximation of the trapped orbit. No unstable shooting
 // data from actual full triangles enter this prediction.
 V x={.296162909874,.5303300353995,.8931924336505,.0667522595955};
 V y={.2961629093235,.530330033758,.8931924648765,.0667523446397};
 x=shift(x,diff(y,x),z);
 auto change=[](V& x){x[1]=x[1]-2*x[0];x[3]=x[3]-2*x[2];};
 change(x);
 auto field=[](D t,V x){
  D r=t*t;
  V w={r*x[1],0,r*x[3],0};
  for(double s:{-.5,.5}){
   D u=x[0]+s*r,d=u*u+x[2]*x[2],g=r/(d*sqrt(d));
   w[1]=w[1]-u*g;w[3]=w[3]-x[2]*g;
  }
  return w;
 };
 for(double t=-1;t<1;t+=.015625)x=forward<11>(x,t,.015625,field);
 change(x);return x;
}
V future(D z,double end){
 V x=central(z);
 auto field=[](D,V x){
  V w={x[1],2*x[0]-x[1],x[3],2*x[2]-x[3]};
  for(double s:{-.5,.5}){
   D u=x[0]+s,d=u*u+x[2]*x[2],g=1/(d*sqrt(d));
   w[1]=w[1]-u*g;w[3]=w[3]-x[2]*g;
  }
  return w;
 };
 for(double t=0;t<end;){
  double h=t<1?.03125:.125;
  x=forward<11>(x,t,h,field);
  t+=h;
  if(t>4.5&&abs(hi(x[0])+ex)>.036)break;
 }
 return x;
}
struct Pair{double y,v;};
Pair rotateBy(Pair w,double a){
 return {w.y*cos(a)+w.v*sin(a),w.v*cos(a)-w.y*sin(a)};
}
Pair outgoing(double end){
 D l=0,r=1;V x;
 for(int j=0;j<66;j++){
  D z=(l+r)*.5;
  x=future(z,end);
  if(hi(x[0])+ex>0)l=z;else r=z;
 }
 assert(abs(hi(x[0])+ex)<1e-5);
 double w=exp(end*.5);
 Pair b=rotateBy({w*hi(x[2]),w*hi(x[3]+x[2]*.5)/nu},-nu*end);
 printf("end %.2f fraction %.13g w= %.12g %.12g\n",end,hi(l),b.y,b.v);
 return b;
}
double elliptic(Pair b){
 double k=nu*nu+.25,t=-15,u=1/cosh(t);
 b=rotateBy(b,nu*log(u));
 V x={b.y/sqrt(u),-tanh(t)*(nu*b.v-.5*b.y)/sqrt(u),0,0};
 for(;t<0;t+=.125)x=forward<8>(x,t,.125,[&](D t,V v){
  return V{v[1],tanh(hi(t))*v[1]-k*v[0],0,0};
 });
 return ex*hi(x[1]);
}
int main(){
 setbuf(stdout,nullptr);
 euler();printf("e %.14g nu %.12g lx %.12g\n",ex,nu,lx);
 incoming(128,9);
 double C=incoming(512,13);
 outgoing(9);Pair b=outgoing(13);
 Pair row={elliptic({1,0}),elliptic({0,1})};
 b=rotateBy(b,-nu*log(C));
 double A=sqrt(C)*(row.y*b.y+row.v*b.v),B=sqrt(C)*(row.y*b.v-row.v*b.y);
 printf("c %.13g row %.12g %.12g\n",C,row.y,row.v);
 printf("prediction %.14g %.14g %.14g %.14g %.14g\n",A,B,nu/lx,1/(2*lx),C);
}
