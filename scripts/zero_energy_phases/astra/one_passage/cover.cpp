// Interval cover of the incoming unstable semicircle. Order (x,v,y,w,D).
#define main unused_connection
#include "connection.cpp"
#undef main
#include <cstdlib>
#include <limits>
using I=Iv;
using B=array<I,5>;
using Mat=array<B,5>;
using Floats=array<double,5>;
using Basis=array<Floats,5>;
I sqx(I v){return square(v);}
I inv(I v){return inverse(v);}
I sqrt(I v){return root(v);}
struct J{
 I a; B d;
 explicit J(I x=0):a(x){}
 explicit J(double x):a(x){}
};
J operator+(const J&x,const J&y){
 J z(x.a+y.a);for(int i=0;i<5;i++)z.d[i]=x.d[i]+y.d[i];return z;
}
J operator-(const J&x,const J&y){
 J z(x.a-y.a);for(int i=0;i<5;i++)z.d[i]=x.d[i]-y.d[i];return z;
}
J operator-(const J&x){return J()-x;}
J operator*(const J&x,const J&y){
 J z(x.a*y.a);for(int i=0;i<5;i++)z.d[i]=x.a*y.d[i]+x.d[i]*y.a;return z;
}
J operator*(const J&x,I y){
 J z(x.a*y);for(int i=0;i<5;i++)z.d[i]=x.d[i]*y;return z;
}
J operator*(const J&x,double y){return x*I(y);}
J inv(const J&x){
 J z(inv(x.a));for(int i=0;i<5;i++)z.d[i]=-sqx(z.a)*x.d[i];return z;
}
J sqrt(const J&x){
 J z(root(x.a));for(int i=0;i<5;i++)z.d[i]=x.d[i]/(2*z.a);return z;
}
using JB=array<J,5>;
JB seed(B b){
 JB a;for(int i=0;i<5;i++){a[i]=J(b[i]);a[i].d[i]=1;}return a;
}
B val(const JB&a){B b;for(int i=0;i<5;i++)b[i]=a[i].a;return b;}
void show(B b){for(auto i:b)print(i);puts("");}
B grow(B a,double h){for(auto&v:a)v=v+spread(h*v.size()+1e-13);return a;}
bool ok(B x,double mx=1.e30){for(auto v:x)if(!(v.valid()&&v.size()<mx))return false;return true;}
// QR wrapping. First column follows largest initial error. Also carries derivative.
struct Frame{
 B c,e,tan;
 Basis L={};
 bool deriv;
 Frame(B b,B tangent,bool df):deriv(df){
  for(int i=0;i<5;i++){
   L[i][i]=1;c[i]=b[i].mid();e[i]=b[i]-c[i];tan[i]=tangent[i];
  }
  int j=0;for(int i=1;i<5;i++)if(e[i].size()>e[j].size())j=i;
  swap(L[0],L[j]);swap(e[0],e[j]);swap(tan[0],tan[j]);
 }
 B box(bool d=false)const{
  B y;if(!d)y=c;
  for(int i=0;i<5;i++)for(int j=0;j<5;j++)y[i]=y[i]+L[j][i]*(d?tan[j]:e[j]);
  return y;
 }
 bool update(B next,const JB&g){
  if(!ok(next))return false;
  Mat T;
  for(int j=0;j<5;j++)for(int i=0;i<5;i++){
   I a=g[i].d[0]*L[j][0];for(int k=1;k<5;k++)a=a+g[i].d[k]*L[j][k];
   T[j][i]=a;
  }
  for(int j=0;j<5;j++){
   Floats a;for(int i=0;i<5;i++)a[i]=T[j][i].mid();
   for(int l=0;l<=j;l++){
    if(l==j){double s=0;for(auto r:a)s+=r*r;
     if(!(s>1e-14 && s<1e30)){
      // Loss of rank at coordinate change. Fill in an orthogonal direction.
      if(!(s<=1e-14))return false;
      int k=0;double best=-1;
      for(int i=0;i<5;i++){double d=1;for(int m=0;m<j;m++)d-=L[m][i]*L[m][i];
        if(d>best){best=d;k=i;}}
      a={};a[k]=1;
      for(int m=0;m<j;m++)for(int i=0;i<5;i++)a[i]-=L[m][k]*L[m][i];
      s=0;for(auto r:a)s+=r*r;
      if(!(s>1e-10))return false;
     }
     s=sqrt(s);for(int i=0;i<5;i++)L[j][i]=a[i]/s;
    }else{
     double dot=0;for(int i=0;i<5;i++)dot+=a[i]*L[l][i];
     for(int i=0;i<5;i++)a[i]-=dot*L[l][i];
    }
   }
  }
  B nc,ne,nt;
  for(int i=0;i<5;i++){nc[i]=next[i].mid();next[i]=next[i]-nc[i];}
  double norm=0,me=0,mt=0;
  for(int i=0;i<5;i++){
   I sum=0;
   for(int k=0;k<5;k++)ne[i]=ne[i]+L[i][k]*next[k];
   for(int j=0;j<5;j++){
    I a=0,b=double(i==j);
    for(int k=0;k<5;k++){a=a+L[i][k]*T[j][k];b=b-I(L[i][k])*L[j][k];}
    sum=sum+b.size();
    ne[i]=ne[i]+a*e[j];if(deriv)nt[i]=nt[i]+a*tan[j];
   }
   norm=max(norm,sum.b);me=max(me,ne[i].size());mt=max(mt,nt[i].size());
  }
  if(!(norm<.00001))return false;
  for(int i=0;i<5;i++){e[i]=ne[i]+spread((I(2)*me*norm).b);if(deriv)tan[i]=nt[i]+spread((I(2)*mt*norm).b);}
  c=nc;return ok(e)&&(!deriv||ok(tan));
 }
};
const int K=14;
template<class T>using P=array<T,K+1>;
template<class T>T mul(const P<T>&a,const P<T>&b,int n){
 T r=a[0]*b[n];for(int j=1;j<=n;j++)r=r+a[j]*b[n-j];return r;
}
template<class T>void gravx(P<T>&g,P<T>&q,int n){
 if(!n){g[0]=inv(q[0]*sqrt(q[0]));return;}
 T r=g[0]*q[n]*(-1.5*n);
 for(int j=1;j<n;j++)r=r+g[n-j]*q[j]*(-.5*j-n);
 g[n]=r*inv(q[0]*n);
}
struct ModeX{
 int s; // -1,0,1 log or join
 int p; // +/-1 in LC centered at p/2
 I t;
 template<class T>array<T,5> jet(array<T,5> a,int nmax,I h,bool only=false)const{
  P<T>x,v,y,w,d,r,b,l,q,g,L,Q,G,f,k,A,B,C,H;
  x[0]=a[0];v[0]=a[1];y[0]=a[2];w[0]=a[3];d[0]=a[4];
  if(!s){r[0]=T(sqx(t));r[1]=T(2*t);r[2]=T(1.);}
  for(int n=0;n<nmax;n++){
   I u=inv(n+1);
   if(p){
    T xx=mul(x,x,n),yy=mul(y,y,n);
    r[n]=xx+yy;l[n]=xx-yy+T(n?0.:double(p));b[n]=mul(x,y,n)*2;
    q[n]=mul(l,l,n)+mul(b,b,n);gravx(g,q,n);
    // G0=|p_sh|^2+1/|p_sh+p/2|, p_sh=(l-p/2,b).
    A[n]=d[n]+q[n]-l[n]*p+T(n?0.:.25)+mul(q,g,n);
    f[n]=l[n]*2-T(n?0.:double(p))-mul(l,g,n);
    k[n]=b[n]*2-mul(b,g,n);
    B[n]=(mul(x,f,n)+mul(y,k,n))*.5-v[n]*s;
    C[n]=(mul(x,k,n)-mul(y,f,n))*.5-w[n]*s;
    v[n+1]=(mul(x,A,n)*.5+mul(r,B,n))*u;
    w[n+1]=(mul(y,A,n)*.5+mul(r,C,n))*u;
    x[n+1]=v[n]*u;y[n+1]=w[n]*u;
    d[n+1]=(mul(v,v,n)+mul(w,w,n))*(-4*s)*u;
   }else{
    T r2=s?T(n?0.:.5):r[n]*.5;
    l[n]=x[n]+r2;L[n]=x[n]-r2;
    T yy=mul(y,y,n);
    q[n]=mul(l,l,n)+yy;Q[n]=mul(L,L,n)+yy;
    gravx(g,q,n);gravx(G,Q,n);
    H[n]=g[n]+G[n];f[n]=-mul(l,g,n)-mul(L,G,n);k[n]=-mul(y,H,n);
    if(s){
     v[n+1]=(f[n]+x[n]*2-v[n]*s)*u;w[n+1]=(k[n]+y[n]*2-w[n]*s)*u;
     x[n+1]=v[n]*u;y[n+1]=w[n]*u;
    }else{
     v[n+1]=mul(f,r,n)*u;w[n+1]=mul(k,r,n)*u;
     x[n+1]=mul(v,r,n)*u;y[n+1]=mul(w,r,n)*u;
    }
    d[n+1]=T(0.);
   }
  }
  auto ev=[&](P<T>&a){T z=a[nmax];if(!only)for(int i=nmax-1;i>=0;i--)z=z*h+a[i];return z;};
  return {ev(x),ev(v),ev(y),ev(w),ev(d)};
 }
 bool regular(B a)const{
  if(!ok(a))return false;
  auto [x,v,y,w,d]=a;
  if(p){I l=x*x-y*y+p,b=2*x*y,q=l*l+b*b;return q.a>1e-10;}
  for(int i:{-1,1}){I l=x+(s?I(1):sqx(t))*(i*.5);if((l*l+y*y).a<1e-10)return false;}
  return true;
 }
};
long steps=0;
double tol=1e-11;
bool step(Frame& a,int s,int p,double t,double h,B& tube){
 ModeX start{s,p,t},range{s,p,{t,t+h}};
 B b=a.box();tube=b;
 for(int i=0;;i++){
  if(i>=9||!range.regular(tube))return false;
  B f=range.jet(tube,1,0,true);bool yes=true;
  for(int j=0;j<5;j++){
   I r=b[j]+I(0,h)*f[j];if(!(r.a>tube[j].a&&r.b<tube[j].b)){yes=false;tube[j]=r+spread((r.b-r.a)*.12+1e-14);}
  }
  if(yes)break;
 }
 I fac=1;for(int i=0;i<K;i++)fac=fac*h;
 B r=range.jet(tube,K,0,true);
 for(I& u:r){u=u*fac;if(!u.valid()||u.size()>tol)return false;}
 B center=start.jet(a.c,K-1,h);for(int i=0;i<5;i++)center[i]=center[i]+r[i];
 // derivative Taylor remainder, using an exponential majorant for variation on the tube
 JB f=range.jet(seed(tube),1,0,true);
 double norm=0;for(auto&x:f){I d=0;for(auto v:x.d)d=d+v.size();norm=max(norm,d.b);}
 I m=I(norm)*h;
 if(!(m.b<.94))return false;
 I shift=m/(1-m);
 int n=a.deriv?10:6;
 JB Jt=range.jet(seed(tube),n,0,true);
 I fac2=1;for(int i=0;i<n;i++)fac2=fac2*h;
 JB J0=start.jet(seed(b),n-1,h);
 double mx=0;
 for(int i=0;i<5;i++){
  I d=0;for(I v:Jt[i].d)d=d+v.size();
  for(int j=0;j<5;j++){
   I r=fac2*(Jt[i].d[j]+spread((shift*d).b));
   mx=max(mx,r.size());J0[i].d[j]=J0[i].d[j]+r;
  }
 }
 if(!(mx<(a.deriv?1e-7:2e-5)))return false;
 Frame tmp=a;if(!tmp.update(center,J0))return false;
 a=tmp;steps++;return true;
}
template<class T>array<T,5> change(array<T,5>a,int i,int mode,int branch){
 auto [x,v,y,w,d]=a;
 if(mode==0)return {x,v-x*2,y,w-y*2,d};
 if(mode<0){
  T r=x*x+y*y;
  return {x*x-y*y+T(i*.5),(x*v-y*w)*2*inv(r),x*y*2,(x*w+y*v)*2*inv(r),T(0.)};
 }
 T l=x-T(i*.5),q=x+T(i*.5),r=sqrt(l*l+y*y);
 d=(v*v+w*w)*.5-x*x-y*y-inv(r)-inv(sqrt(q*q+y*y));
 T z,b;
 if(branch>0){z=sqrt((r+l)*.5);b=y*.5*inv(z);}
 else{b=sqrt((r-l)*.5);z=y*.5*inv(b);}
 return {z,(z*v+b*w)*.5,b,(z*w-b*v)*.5,d};
}
bool convert(Frame& f,int i,int mode){
 B a=f.box();if(!ok(a))return false;
 auto [x,v,y,w,d]=a;int branch=0;
 if(mode<0){if((x*x+y*y).a<1.e-5)return false;}
 if(mode>0){
  I l=x-i*.5;
  for(int j:{-1,1})if(((x+j*.5)*(x+j*.5)+y*y).a<1.e-7)return false;
  branch=l.mid()>0?1:-1;
  if((l*l+y*y).a<=0||(sqrt(l*l+y*y)+l*branch).a<1e-6)return false;
 }
 return f.update(change(f.c,i,mode,branch),change(seed(a),i,mode,branch));
}
B init(I c,int side,bool deriv){
 I p=side?c/256:I(1./256),q=side?I(side/512.):c/4096;
 I P[N+1],Q[N+1];P[0]=Q[0]=1;
 for(int i=1;i<=N;i++){P[i]=P[i-1]*p;Q[i]=Q[i-1]*q;}
 B a;
 for(int n=N;n>0;n--)for(int i=0;i<=n;i++){
  int j=n-i;
  I z=P[i]*Q[j];
  if(deriv){
   if(side){if(!i)continue;z=P[i-1]*Q[j]*i/256;}
   else{if(!j)continue;z=P[i]*Q[j-1]*j/4096;}
  }
  I w=lx*i+ly*j;
  I xx=x.at(n,i)*z,yy=y.at(n,i)*z;
  a[0]=a[0]+xx;a[1]=a[1]+w*xx;a[2]=a[2]+yy;a[3]=a[3]+w*yy;
 }
 if(!deriv)a[2]=a[2]+ell;
 for(int i=0;i<4;i++)a[i]=a[i]+spread(deriv?2e-15:1e-18);
 return a;
}
I rad(B a,int s,int p){
 auto [x,v,y,w,d]=a;
 if(!p)return x*v+y*w+(2*s)*(sqx(x)+sqx(y));
 I r=sqx(x)+sqx(y),X=sqx(x)-sqx(y)+p*.5,Y=2*x*y;
 return X*(x*v-y*w)+Y*(x*w+y*v)+s*r*(sqx(X)+sqx(Y));
}
// sign of d(Z.V)/dt obtained in physical coordinates at unit scale
I acc(B a,int s,int p,I t){
 if(p){if((a[0]*a[0]+a[2]*a[2]).a<1.e-7)return -1;a=change(a,p,-1,0);}
 auto [x,v,y,w,d]=a;I r=s?I(1):sqx(t);
 I b=sqx(v+2*s*x)+sqx(w+2*s*y);
 for(double j:{.5,-.5}){
  I l=x+j*r,q=sqx(l)+sqx(y);
  if(q.a<=0)return -1;b=b-(x*l+sqx(y))/(q*sqrt(q));
 }
 return b;
}
bool verbose=false;
struct Result{
 char code='?';int n=0;
 B b,der;
 int dips=0;
 double margin=1,hj=0;
};
double joinlevel=3.5,mark=4.5;
Result run(I c,int side,bool df=false){
 Result z;
 Frame a(init(c,side,false),df?init(c,side,true):B{},df);
 int p=0;bool rising=false,clean=true;
 for(int s:{-1,0,1}){
  double t=s?0:-1,h=.03125;
  double lt=0;
  for(int k=0;;k++){
   B b=z.b=a.box();if(!ok(b)||k>1600)return z;
   auto [x,v,y,w,d]=b;
   I R=sqx(x)+sqx(y);
   if(verbose&&(k%10==0||s==0&&t==0)){printf("%d %d t %.9g ",s,p,t);show(b);}
   I r=rad(b,s,p);
   if(r.a>0)rising=true;
   if(r.b<0&&rising){z.code='d';return z;}
   if(s==1){
    if(!df&&!p&&R.a>1.44&&(x*v+y*w).a>0){z.code='e';return z;}
    if(!df&&p&&d.b< -3.47){z.code='l';return z;}
    if(!p){
     I d1=sqx(x-.5)+sqx(y),d2=sqx(x+.5)+sqx(y);
     if(!df&&d1.a>0&&d2.a>0&&((sqx(v)+sqx(w))*.5-R-inv(root(d1))-inv(root(d2))).b< -3.47){z.code='l';return z;}
    }
    if(df&&!p&&lt>=mark){
     z.code=clean&&rising?'T':'t';z.der=a.box(true);return z;
    }
   }
   if(s==0&&t==0){I H=x*w-y*v;z.hj=H.a>0?H.a:H.b<0?H.b:0;}
   if(s==0&&t==1)break;
   if(s){
    if(!p){
     if(s<0&&R.a>joinlevel*joinlevel)break;
     if(s>0&&t>12)return z;
     int i=x.mid()>0?1:-1;
     if((sqx(x-i*.5)+sqx(y)).mid()<.36*.36){
      if(!convert(a,i,1))return z;
      p=i;continue;
     }
    }else if(R.a>.48){
     if(!convert(a,p,-1))return z;
     p=0;continue;
    }
   }
   h=min(2*h,.125);
   if(!s)h=min(h,t<0?-t:1-t);
   if(s==1&&!p&&df&&lt<mark)h=min(h,mark-lt);
   B tube;
   for(;;h*=.5){
    if(h<1e-6)return z;
    if(!df){if(step(a,s,p,t,h,tube))break;}else{Frame tmp=a;if(step(tmp,s,p,t,h,tube)){I v=rad(tube,s,p);if(v.a<=0&&v.b>=0&&acc(tube,s,p,I(t,t+h)).a<=0&&h>1.e-4)continue;a=tmp;break;}}
   }
   if(df){
    I r=rad(tube,s,p);
    if(r.a<=0&&r.b>=0&&acc(tube,s,p,I(t,t+h)).a<=0){
     if(verbose&&clean){printf("ambiguous %d %d %.10g ",s,p,t);show(tube);}
     clean=false;
    }
    if(p)z.margin=min(z.margin,(sqx(tube[0])+sqx(tube[2])).a);
   }
   t+=h;if(s==1&&!p)lt+=h;
   z.n++;
  }
  if(!convert(a,0,0))return z;
 }
 return z;
}
long cells=0,countc[256]={},fails=0;
int limit=25;
void cover(I c,int side,int dep){
 tol=c.b-c.a<2e-6?1e-15:1e-11;Result z=run(c,side);
 if(z.code=='?'&&dep>0){
  cover({c.a,c.mid()},side,dep-1);
  cover({c.mid(),c.b},side,dep-1);
 }else{
  countc[z.code]++;cells++;
  if(z.code=='?'){
   fails++;if(fails<30||fails%100==0){printf("fail %d %.16g %.16g %d ",side,c.a,c.b,z.n);show(z.b);}
  }
  if(cells%200==0)printf("cells %ld at %d %.12g fails %ld steps %ld\n",cells,side,c.b,fails,steps);
 }
}
#ifndef PANEL
int main(int argc,char** argv){
 setbuf(stdout,nullptr);
 coefficients();
 int side=atoi(argv[1]);I c(atof(argv[2]),atof(argv[3]));
 limit=atoi(argv[4]);
 if(argc>5)joinlevel=atof(argv[5]);
 if(argc>6)mark=atof(argv[6]);
 if(limit<=0){
  verbose=limit<0;tol=1e-15;
  auto z=run(c,side,true);printf("%c steps %d margin %.9g H %.9g ",z.code,z.n,z.margin,z.hj);show(z.b);show(z.der);
 }else{
  cover(c,side,limit);assert(!fails);printf("total %ld fail %ld dips %ld escape %ld loss %ld steps %ld\n",cells,fails,countc['d'],countc['e'],countc['l'],steps);
 }
}
#endif
