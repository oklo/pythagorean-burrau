// Full, finite-mass Jacobi integration. A numerical experiment, no intervals.
// Double-double operations; use -DQUICK to explore in binary64.
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <cassert>
using namespace std;
#ifdef QUICK
using D=double;
double lo(D){return 0;}
double hi(D a){return a;}
const D PI=M_PI;
#else
struct D{double x,y; D(double a=0,double b=0):x(a),y(b){}};
const D PI(M_PI,1.22464679914735320717e-16);
double lo(D a){return a.y;}
double hi(D a){return a.x;}
inline D norm(double a,double b){double t=a+b;return {t,b-(t-a)};}
inline D operator+(D a,D b){
 double t=a.x+b.x,w=t-a.x;
 double z=((a.x-(t-w))+(b.x-w))+(a.y+b.y);
 return norm(t,z);
}
inline D operator-(D a){return {-a.x,-a.y};}
inline D operator-(D a,D b){return a+(-b);}
inline D operator*(D a,D b){
 double t=a.x*b.x;
 return norm(t,fma(a.x,b.x,-t)+(a.y*b.x+a.x*b.y));
}
inline D operator/(D a,D b){
 D t=a.x/b.x;
 D u=hi(a-t*b)/b.x;
 return t+u+hi((a-t*b)-u*b)/b.x;
}
inline D sqrt(D a){D t=sqrt(a.x);return t+(a-t*t)/(2*t);}
#endif
#ifndef ORDER
#define ORDER 28
#endif
const int K=ORDER;
using State=array<D,9>; // U,S=U_s,Z,V,e (consecutive xy pairs)
struct Poly{D t[K+1];D& operator[](int n){return t[n];}};
inline D prod(Poly& a,Poly& b,int k){
 D y=0;
 for(int j=0;j<=k;j++)y=y+a[j]*b[k-j];
 return y;
}
struct Pole{
 Poly x,y,d,g;
 void force(int k,D X,D Y,D& fx,D& fy){
  x[k]=X;y[k]=Y;
  d[k]=prod(x,x,k)+prod(y,y,k);
  if(k==0)g[0]=1/(d[0]*sqrt(d[0]));
  else {
   D w=0;
   for(int j=1;j<=k;j++)w=w+(2*k+j)*(d[j]*g[k-j]);
   g[k]=-w/(2*k*d[0]);
  }
  fx=prod(x,g,k);fy=prod(y,g,k);
 }
};
struct Mass{
 D A,b,M,N,c1,c3,kappa,period;
 double shift=0,th0=0; Mass(double n,D alpha){ shift=n-floor(n); th0=-M_PI*shift; if(shift&&shift!=.5)for(int i=0;i<200;i++){double g=th0+sin(2*th0)/2+M_PI*shift,dg=1+cos(2*th0);double nt=th0-g/dg; if(!(nt<=0&&nt>=-M_PI))nt=th0-.3*g; if(fabs(nt-th0)<1e-16)break; th0=nt;} 
  D f=n+alpha;
  b=pow(2*hi(f),-2./3);
  for(int it=0;it<10;it++){
   A=sqrt(1-b*b);M=1+A;N=M+b;c1=1/M;c3=A/M;
   D w=(A/b)*(A/b)+c3*c3;
   if(it<9){
    D da=-b/A,dw=-2*A/(b*b*b*A)+2*c3*da/(M*M);
    D F2=w*sqrt(w)*M/(4*N);
    b=b-(F2-f*f)/(F2*(1.5*dw/w+da/M-(da+1)/N));
   }
  }
  kappa=b*M*M/(A*N);period=PI/sqrt(M/2);
 }
 State rest()const{return {1,0,0,0,c3,-A/b,0,0,-M};}
};
struct Series{
 Poly a[9],r,hx,hy,px,py,fx,fy,dx,dy;
 Pole left,right;
 void calc(State y,const Mass& m){
  for(int j=0;j<9;j++)a[j][0]=y[j];
  auto& [u,v,s,t,x,z,p,q,e]=a;
  for(int i=0;i<K;i++){
   D l=prod(u,u,i),g=prod(v,v,i),R=l-g,I=2*prod(u,v,i);
   r[i]=l+g;
   D ax,ay,bx,by;
   left.force(i,x[i]+m.c1*R,z[i]+m.c1*I,ax,ay);
   right.force(i,x[i]-m.c3*R,z[i]-m.c3*I,bx,by);
   px[i]=m.b*(bx-ax);py[i]=m.b*(by-ay);
   fx[i]=-m.N*(m.c3*ax+m.c1*bx);fy[i]=-m.N*(m.c3*ay+m.c1*by);
   hx[i]=prod(u,px,i)+prod(v,py,i); hy[i]=prod(u,py,i)-prod(v,px,i);
   D dt=1/D(i+1);
   u[i+1]=dt*s[i];v[i+1]=dt*t[i];
   s[i+1]=dt*.5*(prod(e,u,i)+prod(r,hx,i));
   t[i+1]=dt*.5*(prod(e,v,i)+prod(r,hy,i));
   x[i+1]=dt*prod(r,p,i);z[i+1]=dt*prod(r,q,i);
   p[i+1]=dt*prod(r,fx,i);q[i+1]=dt*prod(r,fy,i);
   e[i+1]=2*dt*(prod(s,hx,i)+prod(t,hy,i));
  }
 }
 State eval(D h){
  State z;
  for(int j=0;j<9;j++){D v=a[j][K];for(int i=K;i>0;i--)v=v*h+a[j][i-1];z[j]=v;}
  return z;
 }
 double step(double tol){
  double h=1.35;
  for(int i=K-2;i<=K;i++){
   double mx=0;
   for(int j=0;j<9;j++)mx=max(mx,fabs(hi(a[j][i])));
   h=min(h,pow(tol/mx,1./i));
  }
  return h;
 }
};
D rad(const State& z){return z[0]*z[2]+z[1]*z[3];}
D sep(const State& z){return z[0]*z[0]+z[1]*z[1];}
D out(const State& z){return z[4]*z[6]+z[5]*z[7];}
D H(const State& z){return z[4]*z[7]-z[5]*z[6];}
D Y(const State& z){return sqrt(z[4]*z[4]+z[5]*z[5]);}
D shape(State z,int a){
 D x=z[0]*z[0]-z[1]*z[1],y=2*z[0]*z[1];
 return (a?y*z[4]-x*z[5]:x*z[4]+y*z[5])/(sep(z)*sep(z));
}
D cut(const State& z){return shape(z,0)-.2961629096;}
double tol=1e-27;
int steps=0,peris=0;double minH;
State approach(double n,D alpha,int back=0){
 Mass m(n,alpha);
 State y=m.rest();
 // Free starting phase of the pair: light at rest, pair on the same radial ellipse, a fraction "shift" of a cycle before apocentre.
 {double th=m.th0; y[0]=cos(th); y[2]=-sqrt(m.M/2)*D(sin(th)); D c=y[0]; y[2]=(th<0?1:-1)*sqrt(m.M/2*(1-c*c)); if(m.shift==0)y[2]=0;}
 Series t;
 peris=0;minH=1;D target=(floor(n)-back)*m.period-D(m.th0/M_PI)*m.period;
 for(;hi(target)>0;){
  t.calc(y,m);D h=t.step(tol);if(hi(h)>=hi(target))h=target;
  State z=t.eval(h);
  if(hi(rad(y))<0&&hi(rad(z))>=0){peris++; minH=min(minH,hi(H(z)));}
  assert(hi(out(z))<0);
  y=z;target=target-h;steps++;
 }
 return y;
}
State event(Series& q,D h,D(*test)(const State&)){
 D l=0,r=h;bool p=hi(test(q.eval(0)))>0;
 for(int i=0;i<104;i++){
  D t=(l+r)/2;if((hi(test(q.eval(t)))>0)==p)l=t;else r=t;
 }
 return q.eval((l+r)/2);
}
struct Result{
 int code=0,dips=0;
 double ys=0,floor=0,Hmin=0,u=0;
 State z;
};
#ifdef CLOSE
const double earlyCut=.42;
#else
const double earlyCut=.55;
#endif
bool dense=false;
Result follow(State y,const Mass& m,int trace=0){
 Series q;
 Result a;
 double dmin=1e20,drel=1e20; int turns=0;
 bool falling=false,up=false;
 for(int j=0;j<2000;j++){
  a.z=y;
  double x=hi(shape(y,0)),v=hi(shape(y,1)),r=hi(sep(y));
  if(trace)printf("%4d %.8g %.8g p %.9g %.9g H %.9g out %.7g\n",j,r,hi(Y(y)),x,v,hi(H(y)),hi(out(y)));
  if(!up){
   if(hi(rad(y))<0)falling=true;
   if(falling && !a.u && r<.14 && (v<earlyCut||v>1.4)){a.code=v<earlyCut?-1:1;return a;}
  }else if(a.u && sqrt(r)>1.5*a.u && (x>-.65||x< -1.8)){
   a.code=x>-.65?-2:2;return a;
  }
  q.calc(y,m);D h=q.step(tol);State w=q.eval(h);steps++;
  if(!up&&falling&&!a.u&&hi(cut(y))<=0&&hi(cut(w))>0){
   State f=event(q,h,cut);a.u=sqrt(hi(sep(f)));a.ys=hi(shape(f,1));
   #ifdef CLOSE
   if(a.ys<.51||a.ys>.58){a.z=f;a.code=a.ys<.51?-1:1;return a;}
#else
   if(a.ys<.885||a.ys>.898){a.z=f;a.code=a.ys<.885?-1:1;return a;}
#endif
  }
  if(dense){
   State prev=y;
   for(int i=1;i<=64;i++){
    State f=q.eval(h*(i/64.));
    double v=hi(shape(f,1)),x=hi(shape(f,0));
    double r=hi(sep(f)),d=hypot(v,min(abs(x+hi(m.c1)),abs(x-hi(m.c3))));
    dmin=min(dmin,r*d);drel=min(drel,d);
    turns+=hi(out(prev))<0&&hi(out(f))>0;
    prev=f;
   }
  }
  if(hi(out(y))<0&&hi(out(w))>0)a.dips++;
  if(falling&&!up&&hi(rad(w))>=0){
   up=true;State f=event(q,h,rad);a.floor=hi(sep(f));a.Hmin=hi(H(f));
  }else if(up&&hi(rad(w))<=0){
   a.z=event(q,h,rad);
   if(dense)printf("sampled min light-heavy %.10g min ratio to |R| %.10g dense dips %d\n",dmin,drel,turns);
   return a;
  }
  y=w;
 }
 a.code=9;return a;
}
void show(double n,D alpha,Result a){
 Mass m(n,alpha);State z=a.z;
 printf("%.7f %.17g %+.7e b=%.13g code=%d dips=%d y=%.8g u=%.7g r=%.9g X=%.9g y=%.9g F=%+.12g H=%+.11g steps=%d\n",n,hi(alpha),lo(alpha),hi(m.b),a.code,a.dips,a.ys,a.u,hi(sep(z)),-hi(shape(z,0)),hi(shape(z,1)),hi(out(z)),hi(H(z)),steps);
}
#ifndef SOLVE
int main(int argc,char** argv){
 int n=atoi(argv[1]);D alpha=atof(argv[2]);
 Mass m(n,alpha);
 State y=approach(n,alpha);
 show(n,alpha,follow(y,m,argc>3));
}
#endif
