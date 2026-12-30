// Independent interval verification of four transverse one-dip crossings.
// Binary64 RN, gradual underflow, correctly rounded sqrt, no reassociation/FMA.
// No author's code or data files. Coordinates are (x,y,dx,dy) throughout.
// No collision chart even at the two near-misses.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cfenv>
#include <cassert>
#include <algorithm>
#include <array>
#include <cstring>
#include <cstdint>
using namespace std;
double up(double x){
  assert(isfinite(x));
  if(x==0) return 0x1p-1074;
  uint64_t u; memcpy(&u,&x,8);
  if(signbit(x)) --u; else ++u;
  memcpy(&x,&u,8); return x;
}
struct I{
  double l,r;
  I(double a=0):l(a),r(a){}
  I(double a,double b):l(a),r(b){assert(a<=b);}
  double mag()const{return max(abs(l),abs(r));}
  double mid()const{return clamp((l+r)*.5,l,r);}
};
I pm(double x){return {-x,x};}
I operator-(I a){return {-a.r,-a.l};}
I operator+(I a,I b){return {-up(-a.l-b.l),up(a.r+b.r)};}
I operator-(I a,I b){return a+(-b);}
I operator*(I a,I b){
 double x=a.l*b.l,y=a.l*b.r,z=a.r*b.l,w=a.r*b.r;
 return {-up(-min(min(x,y),min(z,w))),up(max(max(x,y),max(z,w)))};
}
I inv(I a){assert(a.l>0);return {-up(-1./a.r),up(1./a.l)};}
I rt(I a){assert(a.l>0);return {-up(-sqrt(a.l)),up(sqrt(a.r))};}
I sq(I a){I b=a*a; b.l=max(0.,b.l);return b;}
I hull(I a,I b){return {min(a.l,b.l),max(a.r,b.r)};}
using Vec=array<I,4>;
using Mat=array<Vec,4>;
const Mat Id={Vec{1,0,0,0},Vec{0,1,0,0},Vec{0,0,1,0},Vec{0,0,0,1}};
Vec operator+(Vec a,Vec b){for(int i=0;i<4;i++)a[i]=a[i]+b[i];return a;}
I dot(Vec a,Vec b){I r;for(int i=0;i<4;i++)r=r+a[i]*b[i];return r;}
Vec operator*(Mat a,Vec b){Vec c;for(int i=0;i<4;i++)c[i]=dot(a[i],b);return c;}
Mat tr(Mat m){for(int i=0;i<4;i++) for(int j=0;j<i;j++)swap(m[i][j],m[j][i]);return m;}
Mat operator*(Mat a,Mat b){b=tr(b);for(Vec&v:b)v=a*v;return tr(b);}
Mat basis(Mat m){ // enclose exact orthogonal Householder product, no numerical inverse
 Mat q=Id;
 for(int j=0;j<3;j++){
   Vec v;
   for(int i=j;i<4;i++)v[i]=m[i][j].mid();
   double a=dot(v,v).mid();
   if(a<1e-24)continue;
   v[j]=v[j].mid()+copysign(sqrt(a),v[j].mid());
   I k=2*inv(dot(v,v));Mat h=Id;
   for(int i=j;i<4;i++)for(int r=j;r<4;r++)h[i][r]=h[i][r]-k*v[i]*v[r];
   m=h*m;q=q*h;
 }
 return q;
}
// Bivariate series in the unscaled amplitudes, indices (power of P,power of Q).
// Euler operator E=P*dP+Q*dQ: 2 d^2 E G = -3 G E(d^2) for G=d^-3.
constexpr int N=50;
struct Pol{ I a[N+1][N+1]; };
Pol pos[2],ds[2],gr[2];
I ell=rt(3)*.5, lx=(1+rt(7))*.5,ly=(1+rt(19))*.5;
void series(){
 pos[0].a[1][0]=1;pos[1].a[0][1]=1;
 for(int n=1;n<=N;n++)for(int i=0;i<=n;i++){
   int j=n-i; I f[2],w=lx*i+ly*j,ns,tail[2],cross[2][2];
   for(int a=0;a<=i;a++)for(int b=0;b<=j;b++){
     int k=a+b;if(!k||k==n)continue;
     for(int d:{0,1}){
       I u=pos[d].a[a][b];ns=ns+u*pos[d].a[i-a][j-b];
       for(int h:{0,1})cross[h][d]=cross[h][d]+u*gr[h].a[i-a][j-b];
       tail[d]=tail[d]+(2*n+k)*ds[d].a[a][b]*gr[d].a[i-a][j-b];
     }
   }
   for(int h:{0,1}){
     I offset[]={h-.5,ell},trial=-(3*n*ns+tail[h])*inv(2*n);
     for(int d:{0,1}) f[d]=f[d]-offset[d]*trial-cross[h][d];
   }
   if(n>1)for(int d:{0,1})pos[d].a[i][j]=f[d]*inv(w*(w-1)-(1.5+3*d));
   for(int h:{0,1}){
     I u=ds[h].a[i][j]=ns+(2*h-1)*pos[0].a[i][j]+2*ell*pos[1].a[i][j];
     gr[h].a[i][j]=-(3*n*u+tail[h])*inv(2*n);
   }
 }
}
Vec initial(I c,bool deriv){
 I p[N+1],q[N+1];p[0]=q[0]=1;
 for(int i=1;i<=N;i++){p[i]=p[i-1]*0x1p-8;q[i]=q[i-1]*c*0x1p-12;}
 Vec r;
 for(int n=N;n>=1;n--)for(int j=deriv;j<=n;j++){
   int i=n-j; I mon=p[i]*(deriv?q[j-1]*(j*0x1p-12):q[j]);
   for(int d:{0,1}){
     I u=mon*pos[d].a[i][j];
     r[d]=r[d]+u;r[d+2]=r[d+2]+(lx*i+ly*j)*u;
   }
 }
 if(!deriv)r[1]=r[1]+ell;
 for(auto&u:r)u=u+pm(deriv?1e-17:1e-19);
 return r;
}
struct D{ // state derivative
 I v;Vec g;
 D(I a=0):v(a){}
};
D operator+(const D&a,const D&b){D r(a.v+b.v); r.g=a.g+b.g;return r;}
D operator-(const D&a){D r(-a.v);for(int i=0;i<4;i++)r.g[i]=-a.g[i];return r;}
D operator-(const D&a,const D&b){return a+(-b);}
D operator*(const D&a,const D&b){
 D r(a.v*b.v);for(int i=0;i<4;i++)r.g[i]=a.v*b.g[i]+b.v*a.g[i];return r;
}
D inv(const D&a){D r(inv(a.v));I k=-sq(r.v);for(int i=0;i<4;i++)r.g[i]=a.g[i]*k;return r;}
D rt(const D&a){D r(rt(a.v));I k=.5*inv(r.v);for(int i=0;i<4;i++)r.g[i]=a.g[i]*k;return r;}
using Jac=array<D,4>;
Jac dual(Vec a,Mat m=Id){Jac r;for(int i=0;i<4;i++){r[i]=D(a[i]);r[i].g=m[i];}return r;}
Mat grad(const Jac&a){Mat r;for(int i=0;i<4;i++)r[i]=a[i].g;return r;}
constexpr int nmax=16;
template<class T>using Poly=array<T,nmax+1>;
template<class T>T prod(const Poly<T>&a,const Poly<T>&b,int n){
 T r;for(int i=0;i<=n;i++)r=r+a[i]*b[n-i];return r;
}
// Power series of ordinary force and position. Use double integration in log time.
// s=0 means using the signed cube root of physical time times 3 (inside root).
template<class T>array<T,4> calc(int s,I time,array<T,4> a,int end,I h,bool last){
 Poly<T> state[4],sep,dx[2],dist[2],rad[2],cube[2],recip[2],fx,fy;
 for(int i=0;i<4;i++)state[i][0]=a[i];
 auto &x=state[0],&y=state[1],&v=state[2],&w=state[3];
 sep[0]=T(s?I(1):sq(time));
 if(!s){sep[1]=T(2*time);sep[2]=T(I(1));}
 for(int n=0;n<end;n++){
   T yy=prod(y,y,n);
   for(int j:{0,1}){
     auto &l=dx[j],&q=dist[j],&r=rad[j],&c=cube[j],&g=recip[j];
     l[n]=x[n]+sep[n]*T(I(j-.5));q[n]=prod(l,l,n)+yy;
     if(!n) r[n]=rt(q[n]);else{
       T z=q[n];for(int k=1;k<n;k++)z=z-r[k]*r[n-k];
       r[n]=z*inv(r[0]+r[0]);
     }
     c[n]=prod(q,r,n);
     if(!n)g[n]=inv(c[0]);else{
       T z;for(int k=1;k<=n;k++)z=z-c[k]*g[n-k];
       g[n]=z*g[0];
     }
     fx[n]=fx[n]-prod(l,g,n);fy[n]=fy[n]-prod(y,g,n);
   }
   T z(inv(n+1));
   if(s){
     x[n+1]=z*v[n];y[n+1]=z*w[n];
     v[n+1]=z*(fx[n]+x[n]+x[n]-T(I(s))*v[n]);
     w[n+1]=z*(fy[n]+y[n]+y[n]-T(I(s))*w[n]);
   }else{
     x[n+1]=z*prod(v,sep,n);y[n+1]=z*prod(w,sep,n);
     v[n+1]=z*prod(fx,sep,n);w[n+1]=z*prod(fy,sep,n);
   }
 }
 for(int d=0;d<4;d++){
   a[d]=state[d][end];if(!last)for(int i=end-1;i>=0;i--)a[d]=a[d]*T(h)+state[d][i];
 }
 return a;
}
struct Set{
 Vec c,e,t;Mat q;
 Set(I u):q(Id){
   Vec a=initial(u.mid(),false);t=initial(u,true);
   Mat m=Id;
   for(int j=0;j<4;j++)m[j][0]=t[j];
   q=basis(m);t=tr(q)*t;
   for(int j=0;j<4;j++){c[j]=a[j].mid();e[j]=a[j]-c[j];}
   e=tr(q)*e;
   for(int j=0;j<4;j++)e[j]=e[j]+t[j]*(u-u.mid());
 }
 Vec range()const{return c+q*e;}
 void push(Vec next,Mat jac){
   Mat m=jac*q;q=basis(m);
   auto p=tr(q);auto l=p*m;
   Vec r;for(int i=0;i<4;i++){c[i]=next[i].mid();r[i]=next[i]-c[i];}
   e=p*r+l*e;t=l*t;
 }
 void switch_chart(){
   Mat j=Id;j[2][0]=j[3][1]=-2;
   push(j*c,j);
 }
};
double leastPole,leastAccel;int straddle,steps;
bool step(Set&z,int s,double t,double h){
 Vec b=z.range(),tube=b;
 I time(t,t+h);
 auto dist=[&](Vec a,int j){return sq(a[0]+(s?I(1):sq(time))*(j-.5))+sq(a[1]);};
 double rr;
 for(int k=0;;k++){
   rr=min(dist(tube,0).l,dist(tube,1).l); if(rr<1e-7||k>=12)return false;
   Vec f=calc(s,time,tube,1,0,true);bool ok=true;
   for(int i=0;i<4;i++){
     I guess=b[i]+I(0,h)*f[i];
     if(guess.l<=tube[i].l||guess.r>=tube[i].r){
       ok=false;tube[i]=guess+pm(.16*(guess.r-guess.l)+1e-14);
     }
   }
   if(ok)break;
 }
 // Picard enclosure for the full fundamental matrix on the tube.
 Mat df=grad(calc(s,time,dual(tube),1,0,true)),F=Id;
 for(int k=0;;k++){
   if(k>=12)return false;
   Mat g=df*F;bool ok=true;
   for(int i=0;i<4;i++)for(int j=0;j<4;j++){
     I a=Id[i][j]+I(0,h)*g[i][j];
     if(a.l<=F[i][j].l||a.r>=F[i][j].r){
       ok=false;F[i][j]=a+pm(.2*(a.r-a.l)+1e-17);
     }
   }
   if(ok)break;
 }
 I pow=1;for(int i=0;i<nmax;i++)pow=pow*h;
 Jac rest=calc(s,time,dual(tube,F),nmax,0,true);
 for(auto &r:rest){
   r=r*D(pow);
   if(r.v.mag()>2e-16)return false;
   for(I a:r.g)if(a.mag()>1e-10)return false;
 }
 // All candidate zeros of physical Z dot Z' are transverse minima.
 auto [x,y,v,w]=tube;v=v+(2*s)*x; w=w+(2*s)*y;
 I dotp=x*v+y*w; double acc=1e50;
 if(dotp.l<=0&&dotp.r>=0){
   I a=sq(v)+sq(w);
   for(int j:{0,1}){
     I dx=x+(s?I(1):sq(time))*(j-.5),d=dist(tube,j);
     a=a-(x*dx+sq(y))*inv(d*rt(d));
   }
   if(a.l<=0)return false;
   acc=a.l;straddle++;
 }
 leastAccel=min(leastAccel,acc); leastPole=min(leastPole,rr);
 Vec p=calc(s,t,z.c,nmax-1,h,false);
 Jac d=calc(s,t,dual(b),nmax-1,h,false);
 for(int i=0;i<4;i++){p[i]=p[i]+rest[i].v;d[i]=d[i]+rest[i];}
 z.push(p,grad(d));steps++;return true;
}
void arc(Set&z,int s,double a,double b){
 double h=0.0625;
 while(a<b){
   h=min({2*h,.0625,b-a});
   while(!step(z,s,a,h)){
     h*=.5;
     if(h<0x1p-27){throw 1;}
   }
   a+=h;
 }
}
struct Test{double lo,hi,in,out;int o;};
Test tests[]={
 {-4.55855118,-4.55855088,2.875,7,1},
 {-2.186396495,-2.186396045,3.125,6.375,1},
 {-.16295239813,-.16295239574,3.5625,7.5,-1},
 {.25898721488,.25898721923,3.375,6.875,1}
};
bool check(int i,I u,int side){
 Test t=tests[i];leastPole=leastAccel=1e50;straddle=steps=0;
 Set z(u);arc(z,-1,0,t.in);z.switch_chart();arc(z,0,-1,0);
 auto j=z.range();I H=j[0]*j[3]-j[1]*j[2];
 arc(z,0,0,1);z.switch_chart();arc(z,1,0,t.out);
 auto [x,y,v,w]=z.range();auto d=z.q*z.t;
 I X=-x,V=-v,B=sq(w+y*.5)+sq(y)*I(.94999,.95001);
 I A=-t.o*d[0],C=-t.o*d[2],E=sq(d[3]+.5*d[1])+sq(d[1]);
 bool good=(i<2?H.l>.1:H.r<-.1)&&straddle&&X.l>1.1701&&X.r<1.2299&&V.mag()<.04599&&B.r<.00399&&
 A.l>100&&C.l>1.5*A.r&&E.r<sq(A*.599).l&&(!side||(side<0?(X.r<1.18999&&V.r<0):(X.l>1.20501&&V.l>0)));
 printf("%s c[%.17g,%.17g] side %d steps %d d2>=%.6g H[%.7g,%.7g] nz %d acc>=%.6g X[%.8g,%.8g] V[%.6g,%.6g] B<=%.6g dX[%.6g,%.6g] dV>=%.6g norm<=%.6g\n",good?"ok":"split",u.l,u.r,side,steps,leastPole,H.l,H.r,straddle,leastAccel,X.l,X.r,V.l,V.r,B.r,A.l,A.r,C.l,sqrt(E.r));
 return good;
}
void certify(int i,I u,int level){
 try{if(check(i,u,0))return;}catch(int){printf("refine %.17g %.17g\n",u.l,u.r);}
 assert(level>0);
 certify(i,{u.l,u.mid()},level-1);certify(i,{u.mid(),u.r},level-1);
}
int main(int argc,char**argv){
 setbuf(stdout,nullptr);
 assert(sizeof(double)==8&&fegetround()==FE_TONEAREST);
 volatile double sub=0x1p-1074;assert(sub+sub==0x1p-1073);
 series();
 for(int i=0;i<4;i++)if(argc==1||i==atoi(argv[1])){
   Test t=tests[i];
   if(argc>2){tests[i].out=atof(argv[2]);if(argc>3)tests[i].in=atof(argv[3]);}
   printf("panel %d times %.8g %.8g\n",i,tests[i].in,tests[i].out);
   bool a=check(i,t.lo,-t.o),b=check(i,t.hi,t.o);if(!a||!b)return 1;
   certify(i,{t.lo,t.hi},16);
   printf("panel %d certified\n",i);
 }
}
