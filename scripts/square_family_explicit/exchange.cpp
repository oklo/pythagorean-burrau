// Triple (63,16,65) (m=2) from release, with a rigorous change of Levi-Civita pair after the exchange.
// usage: exchange m order tol bits dswitch smin       units: short side=1, masses b (1), A (2), 1 (3)
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
using namespace capd; using std::cout; using std::endl; typedef MpInterval I; typedef MpIVector V;
typedef capd::autodiff::Node ND;
static double L(const I&x){return toDouble(x.leftBound());} static double U(const I&x){return toDouble(x.rightBound());}
// Pair (i,j), R=x_j-x_i=u^2, third body k, Z=x_k-cm(i,j). P[0]=mi, P[1]=mj, P[2]=mk, P[3]=1/(mi+mj)
static void field(ND,ND x[],int,ND f[],int,ND P[],int){ND u=x[0],v=x[1],p=x[2],q=x[3],e=x[4];
 ND uu=u^2,vv=v^2,r=uu+vv,rx=(uu-vv)*P[3],ry=2.*u*v*P[3];
 ND ax=x[5]+P[1]*rx,ay=x[6]+P[1]*ry,cx=x[5]-P[0]*rx,cy=x[6]-P[0]*ry; // x_k-x_i, x_k-x_j
 ND g2=((ax^2)+(ay^2))^(-1.5),g3=((cx^2)+(cy^2))^(-1.5);
 ND ex=ax*g2,ey=ay*g2,hx=cx*g3,hy=cy*g3,px=P[2]*(hx-ex),py=P[2]*(hy-ey),h=0.5*r,k=0.5*e;
 f[0]=p;f[1]=q;f[2]=k*u+h*(u*px+v*py);f[3]=k*v+h*(u*py-v*px);f[4]=2.*((p*u-q*v)*px+(p*v+q*u)*py);f[5]=r*x[7];f[6]=r*x[8];
 ND c=-r*(1.+P[2]*P[3]);f[7]=c*(P[0]*ex+P[1]*hx);f[8]=c*(P[0]*ey+P[1]*hy);}
struct Sys{I mi,mj,mk;I Mp()const{return mi+mj;}I N()const{return mi+mj+mk;}
 void sep(const V&x,V&a,V&c)const{I rx=(power(x[0],2)-power(x[1],2))/Mp(),ry=I(2.)*x[0]*x[1]/Mp();a=V(2);c=V(2);a[0]=x[5]+mj*rx;a[1]=x[6]+mj*ry;c[0]=x[5]-mi*rx;c[1]=x[6]-mi*ry;}
 void dist2(const V&x,I&da,I&dc)const{V a,c;sep(x,a,c);da=power(a[0],2)+power(a[1],2);dc=power(c[0],2)+power(c[1],2);}
 bool escaped(const V&x,double&dl,double&sl)const{I Y2=power(x[5],2)+power(x[6],2);if(!(L(Y2)>0))return false;I Y=sqrt(Y2),yd=(x[5]*x[7]+x[6]*x[8])/Y;if(!(L(yd)>0)||!(U(x[4])<0))return false;
  I eta=-x[4].right()*I(9.)/I(10.),R=Mp()/eta,s0=Y-R;if(!(L(s0)>0))return false;I del=power(yd,2)/I(2.)-N()/s0;if(!(L(del)>0))return false;
  I lhs=x[4]+mk*sqrt(I(2.)*Mp()*R)/(sqrt(I(2.)*del)*power(s0,2));if(!((lhs+eta).rightBound()<MpFloat(0.)))return false;I r=power(x[0],2)+power(x[1],2);dl=L(del);sl=-U(lhs+eta);return L(r)>0;}};
// one leg; stop: 0 escape test, 1 change of pair
static int leg(const Sys&Q,V&x,int ord,double tol,double smax,int stop,double dsw,double smin,double&mind,long&n){
 MpIMap f(field,9,9,4);f.setParameter(0,Q.mi);f.setParameter(1,Q.mj);f.setParameter(2,Q.mk);f.setParameter(3,I(1.)/Q.Mp());
 MpIOdeSolver S(f,ord);S.setAbsoluteTolerance(tol);S.setRelativeTolerance(tol);MpC0Rect2Set set(x);
 while(L(set.getCurrentTime())<smax){I da,dc;{V y(set);Q.dist2(y,da,dc);double r=std::max(1e-3,U(power(y[0],2)+power(y[1],2))),dd=std::min(L(da),L(dc));if(!(dd>0))return 1;S.setMaxStep(MpFloat(std::min(1.,.6*std::pow(dd,.75)/r)));}
  MpITimeMap T(S);T.stopAfterStep(true);T(I(smax),set);n++;V e=S.getCurve()(I(I(S.getCurve().getLeftDomain()).leftBound(),I(S.getCurve().getRightDomain()).rightBound()));
  Q.dist2(e,da,dc);double dd=std::min(L(da),L(dc));if(!(dd>0))return 1;mind=std::min(mind,dd);x=V(set);double w=0;for(int i=0;i<9;i++)w=std::max(w,U(x[i])-L(x[i]));
  if(n%500==0)cout<<"  n="<<n<<" s="<<L(set.getCurrentTime())<<" |Z|="<<L(sqrt(power(x[5],2)+power(x[6],2)))<<" e="<<L(x[4])<<" width="<<w<<endl;if(w>.5)return 2;
  double a,b;if(stop==0&&Q.escaped(x,a,b)){cout<<"  escape: n="<<n<<" s="<<L(set.getCurrentTime())<<" |Z|="<<L(sqrt(power(x[5],2)+power(x[6],2)))<<" pair energy="<<L(x[4])<<" delta>="<<a<<" slack in (E)>="<<b<<" width="<<w<<endl;return 0;}
  if(stop==1&&L(set.getCurrentTime())>smin){Q.dist2(x,da,dc);I r=power(x[0],2)+power(x[1],2);/* any nonsingular state serves; this rule picks one near the close pass of 1 and 3 with 2 and 3 separating and r>dsw */ if(mind<2e-3&&L(x[0]*x[2]+x[1]*x[3])>0&&L(r)>dsw&&L(r*r)>9*U(dc)){cout<<"  switch: n="<<n<<" s="<<L(set.getCurrentTime())<<" width="<<w<<endl;return 0;}}}
 return 3;}
int main(int c,char**a){double m=atof(a[1]);int ord=atoi(a[2]);double tol=atof(a[3]);MpFloat::setDefaultPrecision(atoi(a[4]));double dsw=atof(a[5]),smin=atof(a[6]);cout.precision(8);cout<<"args";for(int i=1;i<c;i++)cout<<" "<<a[i];cout<<" capd=731079217a"<<endl;
 try{I n2=power(I(m),2),d=I(4.)*n2*n2+I(1.),b=I(4.)*n2/d,A=(I(4.)*n2*n2-I(1.))/d,one(1.);Sys Q{A,one,b};V x(9);for(int i=0;i<9;i++)x[i]=I(0.);x[1]=one;x[4]=-(one+A);x[5]=-A/(one+A);x[6]=A/b;double md=1e300;long n=0;
  int k=leg(Q,x,ord,tol,2000,1,dsw,smin,md,n);if(k){cout<<"FAIL leg 1 code "<<k<<endl;return 2;}cout<<"leg 1 min squared distance to body 1 >= "<<md<<endl;
  // change of pair: (2,3;1) -> (1,3;2). x_2=-R/M, x_3=A R/M, x_1=Z relative to cm(2,3)
  I M=one+A,r=power(x[0],2)+power(x[1],2);I R[2]={power(x[0],2)-power(x[1],2),I(2.)*x[0]*x[1]};I Rd[2]={I(2.)*(x[2]*x[0]-x[3]*x[1])/r,I(2.)*(x[2]*x[1]+x[3]*x[0])/r}; // R'=2p/conj(u)=2pu/r
  I Mp=one+b,q[2],qd[2],Z[2],Zd[2];for(int i=0;i<2;i++){I X=x[5+i],W=x[7+i];q[i]=A*R[i]/M-X;qd[i]=A*Rd[i]/M-W;Z[i]=-R[i]/M-(b*X+A*R[i]/M)/Mp;Zd[i]=-Rd[i]/M-(b*W+A*Rd[i]/M)/Mp;}
  I rho=sqrt(power(q[0],2)+power(q[1],2));V y(9);if(!(L(r)>0&&L(rho)>0)){cout<<"FAIL singular state at the change of pair"<<endl;return 2;}if(U(q[0])>0&&L(q[0])>=0){y[0]=sqrt((rho+q[0])/I(2.));y[1]=q[1]/(I(2.)*y[0]);}else if(U(q[0])<0){y[1]=sqrt((rho-q[0])/I(2.));y[0]=q[1]/(I(2.)*y[1]);}else{cout<<"FAIL branch"<<endl;return 2;}
  y[2]=(qd[0]*y[0]+qd[1]*y[1])/I(2.);y[3]=(qd[1]*y[0]-qd[0]*y[1])/I(2.); // p=q' conj(u)/2
  y[4]=(power(qd[0],2)+power(qd[1],2))/I(2.)-Mp/rho;for(int i=0;i<2;i++){y[5+i]=Z[i];y[7+i]=Zd[i];}
  Sys Q2{b,one,A};md=1e300;k=leg(Q2,y,ord,tol,20000,0,0,0,md,n);if(k){cout<<"FAIL leg 2 code "<<k<<endl;return 2;}cout<<"leg 2 min squared distance to body 2 >= "<<md<<endl;
  cout<<"PASS m="<<m<<": (2,3) collides before the change of pair, or (1,3) collides after it, or body 2 (mass A) escapes"<<endl;return 0;}catch(std::exception&e){cout<<"FAIL exception "<<e.what()<<endl;return 3;}}
