// clang++ -std=c++17 -O3 -ffp-contract=off proof.cpp -o proof
#include <cstdio>
#include <cmath>
#include <cassert>
#include <algorithm>
#include <map>
#include <array>
#include <cstdlib>
using namespace std;
double up(double x){assert(isfinite(x));return x+(fabs(x)*0x1p-51+1e-200);}
double dn(double x){return -up(-x);}
struct I{
 double l,h;
 I()=default; I(double x):l(x),h(x){}
 I(double x,double y):l(x),h(y){}
 double m()const{return .5*(l+h);}
 double a()const{return max(fabs(l),fabs(h));}
 bool ok()const{return l<=h&&a()<1e40;}
};
I operator-(I a){return {-a.h,-a.l};}
I operator+(I a,I b){return {dn(a.l+b.l),up(a.h+b.h)};}
I operator-(I a,I b){return a+(-b);}
I operator*(I a,I b){
 double p=a.l*b.l,q=a.l*b.h,r=a.h*b.l,s=a.h*b.h;
 return {dn(min(min(p,q),min(r,s))),up(max(max(p,q),max(r,s)))};
}
I inv(I a){assert(a.l>0);return {dn(1/a.h),up(1/a.l)};}
I operator/(I a,I b){return a*inv(b);}
I sq(I x){return {x.h<0?dn(x.h*x.h):x.l>0?dn(x.l*x.l):0,up(x.a()*x.a())};}
I rt(I x){assert(x.l>0);return {dn(sqrt(x.l)),up(sqrt(x.h))};}
I pm(double a){return {-a,a};}
I pm(I a){return pm(a.a());}
I hull(I a,I b){return {min(a.l,b.l),max(a.h,b.h)};}
void show(I x){printf(" [%.10g,%.10g]",x.l,x.h);}
const I pi(3.141592653589793,3.1415926535897936);
const int N=13,grid=1024;
using B=array<I,4>;
void show(B x){for(I i:x)show(i);puts("");}
struct Rdata{I r,d;};
Rdata binary(int i){
 static map<int,Rdata> table;
 i=(i%grid+grid)%grid;if(auto it=table.find(i);it!=table.end())return it->second;
 I t=pi*(2*(i>grid/2?i-grid:i))/grid;
 I c=1,s=t,p=1;
 for(int j=2;j<=41;j+=2){
  p=-p*t*t/((j-1)*j);c=c+p;s=s+p*t/(j+1);
 }
 return table[i]={(1+c)/2+pm(1e-25),-s+pm(1e-25)};
}
using P=I[N+1];
I mul(const P a,const P b,int n){I s=a[0]*b[n];for(int j=1;j<=n;j++)s=s+a[j]*b[n-j];return s;}
void power(P b,const P a,int n,double k){ // b=a^k
 if(!n){assert(a[0].l>0);b[0]=k==-1?inv(a[0]):k==-1.5?inv(a[0]*rt(a[0])):inv(sq(a[0])*rt(a[0]));return;}
 I s=0;
 for(int i=1;i<=n;i++)s=s+(((k+1)*i-n)*a[i])*b[n-i];
 b[n]=s/(n*a[0]);
}
struct Jet{
 P z,v,x,u,r;
 void make(B y,Rdata rd,int mode,int nmax,I mass=1){ // 0 cartesian, 1 incoming (-z positive), 2 axial
  z[0]=y[0];v[0]=y[1];x[0]=y[2];u[0]=y[3];r[0]=rd.r;r[1]=rd.d;
  P d,Z,q,g,h,rg,k,m,p,w;
  for(int n=0;n<nmax;n++){
   if(n>1)r[n]=((n==2?2:0)-4*mass*r[n-2])/(n*(n-1));
   d[n]=n?mul(r,r,n):sq(r[0]);Z[n]=n?mul(z,z,n):sq(z[0]);q[n]=Z[n]+.25*d[n];
   power(g,q,n,-1.5);rg[n]=mul(r,g,n);
   z[n+1]=mul(r,v,n)/(n+1);
   v[n+1]=-2*mul(rg,z,n)/(n+1);
   if(mode==2){x[n+1]=u[n+1]=0;continue;}
   power(h,q,n,-2.5);k[n]=mul(r,d,n);m[n]=1.5*mul(k,h,n);
   if(mode==1){
    power(w,Z,n,-1);p[n]=mul(r,w,n);
    x[n+1]=mul(p,u,n)/(n+1);
    // Z*m=K
    ktmp[n]=mul(Z,m,n);u[n+1]=mul(ktmp,x,n)/(n+1);
   }else{
    x[n+1]=mul(r,u,n)/(n+1);
    p[n]=m[n]-2*rg[n];u[n+1]=mul(p,x,n)/(n+1);
   }
  }
 }
 P ktmp;
 B at(int n){return {z[n],v[n],x[n],u[n]};}
 B value(I h,int m){B a=at(m);for(int n=m-1;n>=0;n--){B b=at(n);for(int j=0;j<4;j++)a[j]=b[j]+h*a[j];}return a;}
};
// Picard tube over one step, binary forcing supplied separately
bool tube(B y,B& e,I h,Rdata f,int mode){
 I r=f.r,dt(0,(h*r).a());
 double wz=1.4*dt.h*(y[1].a()+.05);
 for(int i=0;i<7;i++){
  e[0]=y[0]+pm(wz);I q=sq(e[0])+.25*sq(r);
  if(q.l<1e-6)return false;
  e[1]=y[1]+dt*(-2*e[0]/(q*rt(q)));
  if((dt*e[1]).a()<wz){
   if(mode==2){e[2]=e[3]=0;return true;}
   if(mode&&sq(e[0]).l<.1)return false;
   I g=inv(q*rt(q)), k=mode?1.5*sq(r)*sq(e[0])*g/q:g*(-2+1.5*sq(r)/q),p=mode?inv(sq(e[0])):I(1);
   double wx=1.2*(dt*p).a()*(y[3].a()+.001);
   for(int j=0;j<7;j++){
    e[2]=y[2]+pm(wx);e[3]=y[3]+dt*k*e[2];
    if((dt*p*e[3]).a()<wx)return true;
    wx=1.3*(dt*p*e[3]).a();
   }
   return false;
  }
  wz=1.4*(dt*e[1]).a();
 }
 return false;
}
bool basic(B& y,I h,Rdata d,Rdata f,int mode,double tol,I mass=1,B* out=nullptr){
 B e;
 if(!tube(y,e,h,f,mode))return false;
 Jet j;
 j.make(e,f,mode,N,mass);B rem=j.at(N);I fac=1;for(int i=0;i<N;i++)fac=fac*h;
 for(int i=0;i<(mode==2?2:4);i++){rem[i]=rem[i]*fac;if(!(rem[i].a()<tol))return false;}
 j.make(y,d,mode,N-1,mass);B a=j.value(h,N-1);
 for(int i=0;i<(mode==2?2:4);i++){y[i]=a[i]+rem[i];assert(y[i].ok());}
 if(out)*out=e;
 return true;
}
Rdata tubeR(Rdata d,I h){
 I r=d.r+pm(h);
 return {{max(0.,r.l),min(1.,r.h)},d.d+pm(2*h)};
}
B far(I alpha,int m,int col=0){
 I a=1.5*pi*(m+alpha);double w0=pow(a.m(),2./3);
 I w=w0+pm(1e-10);
 assert((sq(w.l)*w.l).h<sq(a).l && (sq(w.h)*w.h).l>sq(a).h && w.l>44);
 I z=-w-5./64/w+pm(.014/(w*w*w)),v=2/rt(w)*(1-5./64/sq(w))+pm(.08/(sq(sq(w))*rt(w)));
 I x=col?inv(rt(w)):I(1);
 I u=col?I(1):I(0);
 u=u+(col?15./64/sq(w):5./16/(w*rt(w)))+pm(1/(w*w*w));
 x=x+(col?1./64/(w*w*rt(w)):5./64/sq(w))+pm(1/(w*w*w*rt(w)));
 return {z,v,x,u};
}
int nsteps;
B start(I a,int col=0,int m=64){
 B y=far(a,m,col);int k=64;
 for(int i=-m*grid;i<-grid;){
  k=min({2*k,-grid-i,128});Rdata d=binary(i);
  for(;;k/=2){
   assert(k>0);I h=pi*k/grid;
   if(basic(y,h,d,tubeR(d,h),1,m>64?1e-15:1e-12))break;
  }
  nsteps++;i+=k;
 }
 return y;
}
#ifndef LIB
int main(){
 for(double a:{-.08,.0,.12,.30}){nsteps=0;B b=start(a);printf("%g %d ",a,nsteps);show(b);}
}
#endif
