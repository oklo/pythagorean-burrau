// Independent interval flow. Each sign/symbol carries its own four-vector.
// Rebox only local arithmetic / curvature errors, never rotate or invert bases.
#include <array>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
using namespace std;
static inline double above(double x){
 if(x==0)return 0x1p-1074;
 uint64_t b;memcpy(&b,&x,8);
 b+= x>0?1:-1;
 memcpy(&x,&b,8);
 return x;
}
struct Iv{
 double a,b;
 Iv(double v=0):a(v),b(v){}
 Iv(double u,double v):a(u),b(v){}
 double size()const{return max(-a,b);}
 double mid()const{return a+(b-a)*.5;}
 bool valid()const{return a<=b && size()<1e80;}
};
Iv spread(double x){assert(x>=0);return Iv(-x,x);}
Iv operator-(Iv x){return Iv(-x.b,-x.a);}
Iv operator+(Iv x,Iv y){return Iv(-above(-x.a-y.a),above(x.b+y.b));}
Iv operator-(Iv x,Iv y){return x+(-y);}
Iv unite(Iv x,Iv y){return Iv(min(x.a,y.a),max(x.b,y.b));}
Iv operator*(Iv x,Iv y){
 double m=x.a*y.a,n=x.a*y.b,o=x.b*y.a,p=x.b*y.b;
 return Iv(-above(max(max(-m,-n),max(-o,-p))),above(max(max(m,n),max(o,p))));
}
Iv square(Iv x){
 Iv t=x*x;
 return Iv(max(0.,t.a),t.b);
}
Iv inverse(Iv x){assert(x.a>0);return Iv(-above(-1/x.b),above(1/x.a));}
Iv root(Iv x){assert(x.a>0);return Iv(-above(-sqrt(x.a)),above(sqrt(x.b)));}
Iv operator/(Iv x,Iv y){return x*inverse(y);}
void print(Iv x){printf(" [%.12g,%.12g]",x.a,x.b);}
using Box=array<Iv,4>;
void print(Box x){for(auto v:x)print(v);puts("");}
struct AD{
 Iv v;Box d;
 AD(Iv t=0):v(t){}
 explicit AD(double t):v(t){}
};
AD operator+(AD x,AD y){
 AD w(x.v+y.v);for(int i=0;i<4;i++)w.d[i]=x.d[i]+y.d[i];return w;
}
AD operator-(AD x,AD y){
 AD w(x.v-y.v);for(int i=0;i<4;i++)w.d[i]=x.d[i]-y.d[i];return w;
}
AD operator*(AD x,AD y){
 AD w(x.v*y.v);for(int i=0;i<4;i++)w.d[i]=x.d[i]*y.v+x.v*y.d[i];return w;
}
AD operator*(AD x,Iv t){
 AD w(x.v*t);for(int i=0;i<4;i++)w.d[i]=x.d[i]*t;return w;
}
AD inverse(AD x){
 AD w(inverse(x.v));for(int i=0;i<4;i++)w.d[i]=-square(w.v)*x.d[i];return w;
}
AD root(AD x){
 AD w(root(x.v));for(int i=0;i<4;i++)w.d[i]=x.d[i]/(2*w.v);return w;
}
const int deg=16;
template<class T> using List=array<T,deg+2>;
template<class T,class V> T conv(List<T>& x,List<V>& y,int n){
 T val=x[n]*y[0];for(int i=1;i<=n;i++)val=val+x[n-i]*y[i];return val;
}
template<class T> T recip(List<T>& x,List<T>& y,int n){
 if(!n)return inverse(x[0]);
 T sum=x[n]*y[0]; for(int i=1;i<n;i++)sum=sum+x[i]*y[n-i];
 return (T(0)-sum)*y[0];
}
template<class T> struct Gravity {
 List<T> d,w,t,g;
 T factor(T squared,int k){
  d[k]=squared;
  if(!k)w[0]=root(squared);
  else {
   T c=squared;
   for(int i=1;i<k;i++)c=c-w[i]*w[k-i];
   w[k]=c*inverse(w[0])*Iv(.5);
  }
  t[k]=conv(d,w,k);
  return g[k]=recip(t,g,k);
 }
};
enum Mode{Tail,Core,Launch,In,Join,Out};
struct Clock{
 Mode mode; Iv q,r,s; // r and dr at initial point, or over entire step
};
template<class T> array<T,4> poly(Clock c,array<T,4> x,Iv h,int order,bool last=false){
 List<T> y,v,z,u,a,b,f,g,p,m,d,di;
 y[0]=x[0];v[0]=x[1];z[0]=x[2];u[0]=x[3];
 List<Iv> r,rr;
 r[0]=c.r;r[1]=c.s;
 Gravity<T> l,k;
 for(int j=0;j<order;j++){
  Iv step=inverse(j+1);
  if(j>=2)r[j]=c.mode<In?(Iv(j==2?2:0)-4*c.q*r[j-2])/(j*(j-1)):Iv(c.mode==Join&&j==2);
  if(c.mode<In){
   rr[j]=conv(r,r,j);
   d[j]=conv(y,y,j);
   T force=l.factor(d[j]+T(rr[j]*.25),j);
   a[j]=conv(l.g,r,j)*Iv(-2);
   v[j+1]=conv(a,y,j)*step;
   if(c.mode!=Launch){
    di[j]=recip(l.d,di,j);
    g[j]=conv(l.g,di,j);
    f[j]=conv(g,rr,j)*Iv(1.5);
    b[j]=conv(f,r,j);
    if(c.mode==Core){
     p[j]=a[j]+b[j];u[j+1]=conv(p,z,j)*step;
    }else{
     p[j]=conv(d,b,j);u[j+1]=conv(p,z,j)*step;
     m[j]=recip(d,m,j);
    }
   }
  }else{
   a[j]=y[j]+T(r[j]*.5);b[j]=y[j]-T(r[j]*.5);
   T yy=conv(z,z,j);
   l.factor(conv(a,a,j)+yy,j);k.factor(conv(b,b,j)+yy,j);
   f[j]=T(0)-conv(a,l.g,j)-conv(b,k.g,j);
   p[j]=l.g[j]+k.g[j];
   g[j]=T(0)-conv(z,p,j);
   if(c.mode!=Join){
    Iv drag=c.mode==In?1:-1;
    f[j]=f[j]+y[j]*Iv(2)+v[j]*drag;
    g[j]=g[j]+z[j]*Iv(2)+u[j]*drag;
   }
   v[j+1]=conv(f,r,j)*step;u[j+1]=conv(g,r,j)*step;
  }
  y[j+1]=conv(v,r,j)*step;
  if(c.mode==Tail){
   // z'=u*r/y^2
   k.g[j]=conv(m,r,j);z[j+1]=conv(k.g,u,j)*step;
  }else if(c.mode!=Launch)z[j+1]=conv(u,r,j)*step;
 }
 auto value=[&](List<T>& a){
  T q=a[order];if(!last)for(int i=order-1;i>=0;i--)q=a[i]+q*h;return q;
 };
 return {value(y),value(v),value(z),value(u)};
}
bool tube(Box x,Clock c,Iv h,Box& w){
 w=x;
 for(int j=0;j<12;j++){
  Iv y=w[0],z=w[2];
  if(c.mode<In){
   if((square(y)+.25*square(c.r)).a<1e-10 || (c.mode==Tail&&y.b>=0))return false;
  }else for(double p:{-.5,.5})if((square(y+p*c.r)+square(z)).a<1e-9)return false;
  Box field=poly<Iv>(c,w,0,1,true);
  bool ok=true;
  for(int i=0;i<4;i++){
   Iv t=x[i]+Iv(0,h.b)*field[i];
   if(!t.valid())return false;
   if(t.a<=w[i].a||t.b>=w[i].b){
    w[i]=t+spread((t.b-t.a)*.08+1e-17);ok=false;
   }
  }
  if(ok)return true;
 }
 return false;
}
struct Cloud{
 Box center;
 vector<array<double,4>> arrows;
 Cloud(Box init,bool plain=false){
  if(plain)center=init;
  else absorb(init);
 }
 Box hull()const{
  Box w=center;
  for(auto x:arrows)for(int i=0;i<4;i++)w[i]=w[i]+spread(abs(x[i]));
  return w;
 }
 void absorb(Box x){
  for(int i=0;i<4;i++){
   center[i]=x[i].mid();
   array<double,4> e={};e[i]=(x[i]-center[i]).size();arrows.push_back(e);
  }
 }
 void map(array<Box,4> jac,Box next){
  for(auto& e:arrows){
   array<double,4> v;
   for(int i=0;i<4;i++){
    Iv t=jac[i][0]*e[0];for(int j=1;j<4;j++)t=t+jac[i][j]*e[j];
    v[i]=t.mid();next[i]=next[i]+spread((t-v[i]).size());
   }
   e=v;
  }
  absorb(next);
 }
 bool advance(Clock begin,Clock range,Iv h,double tol,Box& w){
  Box x=hull();
  if(!tube(x,range,h,w))return false;
  Box high=poly<Iv>(range,w,0,deg+1,true);
  Iv mul=1;for(int i=0;i<=deg;i++)mul=mul*h;
  for(auto& q:high){
   q=q*mul;if(!q.valid()||q.size()>tol)return false;
  }
  Box next=poly<Iv>(begin,center,h,deg);
  for(int i=0;i<4;i++){next[i]=next[i]+high[i];if(!next[i].valid())return false;}
  if(arrows.empty())center=next;
  else{
   array<AD,4> in;
   for(int i=0;i<4;i++){in[i]=x[i];in[i].d[i]=1;}
   auto y=poly<AD>(begin,in,h,deg);
   map({y[0].d,y[1].d,y[2].d,y[3].d},next);
  }
  return true;
 }
};
