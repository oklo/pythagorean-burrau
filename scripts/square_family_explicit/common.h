// Scaled planar three-body problem (short side = 1, masses A,1 heavy, b light), heavy pair in Levi-Civita form.
// State: u(2) [R=u^2=x3-x2], p=du/ds(2), e (pair energy), Z(2)=x1-cm, W=dZ/dtheta(2), b.  dtheta=|u|^2 ds.
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cmath>
#include "capd/capdlib.h"
using namespace capd; using std::cout; using std::endl;
typedef interval I;
typedef capd::autodiff::Node ND;
// parameters: P[0]=A, P[1]=1/M (intervals containing the true values for every b in the set)
static void field(ND,ND x[],int,ND f[],int,ND P[],int){ND u=x[0],v=x[1],p=x[2],q=x[3],e=x[4],b=x[9];
 ND uu=u^2,vv=v^2,r=uu+vv,rx=(uu-vv)*P[1],ry=2.*u*v*P[1];
 ND ax=x[5]+rx,ay=x[6]+ry,cx=x[5]-P[0]*rx,cy=x[6]-P[0]*ry;           // from mass A, from mass 1
 ND g2=((ax^2)+(ay^2))^(-1.5),g3=((cx^2)+(cy^2))^(-1.5);
 ND ex=ax*g2,ey=ay*g2,hx=cx*g3,hy=cy*g3;ND px=b*(hx-ex),py=b*(hy-ey);
 ND h=0.5*r,k=0.5*e;f[0]=p;f[1]=q;f[2]=k*u+h*(u*px+v*py);f[3]=k*v+h*(u*py-v*px);
 f[4]=2.*((p*u-q*v)*px+(p*v+q*u)*py);f[5]=r*x[7];f[6]=r*x[8];ND c=-r*(1.+b*P[1]);f[7]=c*(P[0]*ex+hx);f[8]=c*(P[0]*ey+hy);f[9]=0.*b;}
static IMap mkfield(I A){IMap f(field,10,10,2);f.setParameter(0,A);f.setParameter(1,I(1.)/(I(1.)+A));return f;}
static double L(const I&x){return x.leftBound();} static double Rr(const I&x){return x.rightBound();}
struct Out{bool ok=false;double mind=1e300,H=0,z=0;long n=0;int why=0;};
// Terminal certificate of docs/ESCAPE_CRITERIA.md, tested on an interval state.
static bool escaped(const IVector&x,double&Hl){I b=x[9],A=sqrt(I(1.)-power(b,2)),M=I(1.)+A,N=M+b;
 I Y2=power(x[5],2)+power(x[6],2);if(!(L(Y2)>4))return false;I Y=sqrt(Y2),yd=(x[5]*x[7]+x[6]*x[8])/Y;if(!(L(yd)>0))return false;
 I eta=I(9.)*M/I(10.),R=M/eta,s0=Y-R;if(!(L(s0)>0))return false;I del=power(yd,2)/I(2.)-N/s0;if(!(L(del)>0))return false;
 I v=sqrt(I(2.)*del);I lhs=x[4]+b*sqrt(I(2.)*M*R)/(v*power(s0,2));if(!(Rr(lhs)<L(-eta)))return false;Hl=L(del);
 I r=power(x[0],2)+power(x[1],2);return L(r)>0;} // the criterion is applied at a collision-free time
template<class SET>static Out run(IMap&f,SET&set,int ord,double tol,double smax,double wmax,bool verbose=false){Out o;IOdeSolver S(f,ord);S.setAbsoluteTolerance(tol);S.setRelativeTolerance(tol);ITimeMap T(S);T.stopAfterStep(true);
 try{do{T(I(smax),set);o.n++;IVector e=S.getCurve()(I(S.getCurve().getLeftDomain(),S.getCurve().getRightDomain()));
  I b=e[9],A=sqrt(I(1.)-power(b,2)),M=I(1.)+A,RX_=power(e[0],2)-power(e[1],2),RY_=I(2.)*e[0]*e[1];
  I a2=power(e[5]+RX_/M,2)+power(e[6]+RY_/M,2),a3=power(e[5]-A*RX_/M,2)+power(e[6]-A*RY_/M,2);double d=std::min(L(a2),L(a3));if(d<o.mind)o.mind=d;if(!(d>0)){o.why=1;return o;}
  IVector x(set);if(verbose&&o.n%2000==0){cout<<"  step "<<o.n<<" s="<<L(T.getCurrentTime())<<" Z="<<x[5]<<x[6]<<endl;}
  double w=0;for(int i=0;i<9;i++)w=std::max(w,Rr(x[i])-L(x[i]));if(w>wmax){o.why=2;if(getenv("DBG"))cout<<"  wide at "<<x<<endl;return o;}
  if(getenv("DBG")&&o.n%10==0)cout<<"   n="<<o.n<<" Z="<<x[6]<<" V="<<x[8]<<" uy="<<x[1]<<" ux="<<x[0]<<" X="<<x[5]<<endl;
  if(escaped(x,o.H)){o.ok=true;o.z=L(sqrt(power(x[5],2)+power(x[6],2)));return o;}
 }while(!T.completed());o.why=3;}catch(std::exception&){o.why=4;}return o;}
