// CAPD check of restricted escape windows. psi from -32pi; r=cos^2 psi; state (z,v,c=cos,s=sin,al). alpha cell carried as a set direction.
#include <iostream>
#include <cmath>
#include <cstdlib>
#include "capd/capdlib.h"
using namespace capd; using namespace std; typedef interval I; typedef capd::autodiff::Node ND;
static void fld(ND,ND x[],int,ND f[],int,ND[],int){ND r=x[2]^2;ND q=(x[0]^2)+0.25*(r^2);f[0]=r*x[1];f[1]=-2.*r*x[0]*(q^(-1.5));f[2]=-x[3];f[3]=x[2];}
int CY=32; long total=0; double worst=1e9;
static I zz(I al){I w=power(I(1.5)*I::pi()*(I(CY)+al),I(2.)/I(3.));return -w-I(5.)/(I(64.)*w);}
static I vv(I al){I w=power(I(1.5)*I::pi()*(I(CY)+al),I(2.)/I(3.));return I(2.)/sqrt(w)*(I(1.)-I(5.)/(I(64.)*w*w));}
// derivative wrt alpha via dw/dal=(2/3)w/(CY+al)
static I dz(I al){I w=power(I(1.5)*I::pi()*(I(CY)+al),I(2.)/I(3.)),dw=I(2.)/I(3.)*w/(I(CY)+al);return dw*(-I(1.)+I(5.)/(I(64.)*w*w));}
static I dv(I al){I w=power(I(1.5)*I::pi()*(I(CY)+al),I(2.)/I(3.)),dw=I(2.)/I(3.)*w/(I(CY)+al);return dw*(-power(w,-1)/sqrt(w)+I(25.)/(I(64.)*power(w,3)*sqrt(w)));}
bool cell(double a,double b){I al(a,b);double m=.5*(a+b);double ez=CY==64?1.7e-7:9e-7,ev=CY==64?4e-9:5e-8;
 IMap f(fld,4,4,0);IOdeSolver S(f,20);S.setAbsoluteTolerance(1e-15);S.setRelativeTolerance(1e-15);ITimeMap T(S);T.stopAfterStep(true);
 I d=al-I(m);IVector x(4),r0(4),r(4);IMatrix C=IMatrix::Identity(4);
 x[0]=zz(I(m));x[1]=vv(I(m));x[2]=I(1.);x[3]=I(0.);
 I Dz=dz(al),Dv=dv(al);double dzm=Dz.mid().leftBound(),dvm=Dv.mid().leftBound();
 // z = z(m)+ dz(xi) d : linear part dzm*d, rest in r
 C[0][0]=I(dzm);C[1][0]=I(dvm);r0[0]=d; I ex=(Dz-I(dzm))*d+I(-ez,ez),ey=(Dv-I(dvm))*d+I(-ev,ev);
 IVector xm(4);for(int i=0;i<4;i++){xm[i]=x[i];} xm[0]=x[0].mid();xm[1]=x[1].mid();ex+=x[0]-xm[0];ey+=x[1]-xm[1];
 // remaining error uses its own column via second half: C0Rect2Set(x,C,r0,B,r)
 IMatrix B=IMatrix::Identity(4);r[0]=ex;r[1]=ey;
 C0Rect2Set set(xm,C,r0,B,r,-I(CY)*I::pi());
 try{do{T(I(11.),set);total++;IVector y=IVector(set);
   IVector tube=S.getCurve()(I(S.getCurve().getLeftDomain(),S.getCurve().getRightDomain()));
   I q=power(tube[0],2)+power(tube[2],4)/I(4.); if(!(q.leftBound()>0))return false;
   if(y[0].leftBound()>.6&&y[1].leftBound()>0){double H=(power(y[1],2)/I(2.)-I(2.)/y[0]).leftBound();if(H>1e-4){worst=std::fmin(worst,H);return true;}}
   if(diam(y[0]).rightBound()>1.)return false;
 }while(!T.completed());}catch(exception&e){return false;} return false;}
int ncell=0;double unproved=0;
void cover(double a,double b,int d){if(cell(a,b)){ncell++;return;} if(!d){cout<<"FAIL "<<a<<" "<<b<<endl;unproved+=b-a;return;}double m=.5*(a+b);cover(a,m,d-1);cover(m,b,d-1);}
int main(int c,char**v){double a=atof(v[1]),b=atof(v[2]);int n=atoi(v[3]);CY=atoi(v[4]);cout.precision(10);
 for(int i=0;i<n;i++){double l=i?a+(b-a)*i/n:a,h=i==n-1?b:a+(b-a)*(i+1)/n;cover(l,h,9);}
 cout<<"window ["<<a<<","<<b<<"] cells "<<ncell<<" unproved "<<unproved<<" steps "<<total<<" min H "<<worst<<endl;}
