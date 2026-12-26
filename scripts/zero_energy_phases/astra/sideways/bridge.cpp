#define LIB
#include "proof.cpp"
// Incoming unstable chart.
const int K=49;
struct Series{I a[K+1][K+1];I& operator()(int i,int j){return a[i][j];}};
Series X,Y,H[2],Q[2];
I ax=(1+rt(7))/2,ay=(1+rt(19))/2,ell=rt(3)/2;
void chart(){
 X(1,0)=Y(0,1)=1;
 for(int n=1;n<=K;n++)for(int i=0;i<=n;i++){
  int j=n-i;I a=0,b=0;
  for(int m:{0,1}){
   I off=m-.5,q=0,h=0,u=0,v=0;
   auto& g=H[m];auto& f=Q[m];
   for(int k=0;k<=i;k++)for(int l=0;l<=j;l++)if(k+l&&k+l<n){
    q=q+X(k,l)*X(i-k,j-l)+Y(k,l)*Y(i-k,j-l);
    h=h-(n+.5*(k+l))*f(k,l)*g(i-k,j-l);
    u=u+X(k,l)*g(i-k,j-l);v=v+Y(k,l)*g(i-k,j-l);
   }
   h=h/n-1.5*q;
   a=a-u-off*h;b=b-v-ell*h;
   f(i,j)=q;g(i,j)=h;
  }
  if(n>=2){
   I w=ax*i+ay*j;
   X(i,j)=a/(w*w-w-1.5);Y(i,j)=b/(w*w-w-4.5);
  }
  for(int m:{0,1}){
   I q=2*((m-.5)*X(i,j)+ell*Y(i,j));
   Q[m](i,j)=Q[m](i,j)+q;H[m](i,j)=H[m](i,j)-1.5*q;
  }
 }
}
B init(I c){
 assert(c.l>0&&c.h<.3);
 I p[K+1],q[K+1];p[0]=q[0]=1;for(int i=1;i<=K;i++){p[i]=p[i-1]/128;q[i]=q[i-1]*c/1000;}
 B b={0,0,0,0};
 for(int n=K;n;n--)for(int i=0;i<=n;i++){
  int j=n-i;I w=ax*i+ay*j,x=X(i,j)*p[i]*q[j],y=Y(i,j)*p[i]*q[j];
  b[0]=b[0]+x;b[1]=b[1]+y;b[2]=b[2]+w*x;b[3]=b[3]+w*y;
 }
 b[1]=b[1]+ell;
 for(I& a:b)a=a+pm(1e-16);
 return b;
}
using Mat=array<B,4>; // columns
B times(const Mat& a,B b){
 B out={0,0,0,0};
 for(int i=0;i<4;i++)for(int j=0;j<4;j++)out[i]=out[i]+a[j][i]*b[j];
 return out;
}
Mat product(Mat a,Mat b){for(B& v:b)v=times(a,v);return b;}
I dot(B a,B b){
 I v=0;for(int i=0;i<4;i++)v=v+a[i]*b[i];return v;
}
Mat identity(){Mat m={};for(int j=0;j<4;j++)m[j][j]=1;return m;}
struct Frame{
 B c,e;Mat A;
 Frame(B b){
  A=identity();swap(A[0],A[1]);
  for(int i=0;i<4;i++){c[i]=b[i].m();e[i]=pm(b[i]-c[i]);}swap(e[0],e[1]);
 }
 B box(){B v=times(A,e);for(int i=0;i<4;i++)v[i]=v[i]+c[i];return v;}
 void update(Mat G,B center){
  Mat m=product(G,A);
  for(int i=0;i<4;i++){
   B w=m[i];for(I& x:w)x=x.m();
   for(int j=0;j<i;j++){
    double d=dot(w,A[j]).m();
    for(int k=0;k<4;k++)w[k]=w[k].l-d*A[j][k].l;
   }
   double z=sqrt(dot(w,w).m());assert(z>1e-6);
   for(int k=0;k<4;k++)A[i][k]=w[k].l/z;
  }
  B err;
  for(int i=0;i<4;i++){c[i]=center[i].m();err[i]=center[i]-c[i];}
  // multiply by transpose, invert Gram by Neumann
  I d=0;B f;
  for(int i=0;i<4;i++){
   I g=0;f[i]=dot(A[i],err);
   for(int j=0;j<4;j++){
    g=g+pm(dot(A[i],A[j])-double(i==j));
    f[i]=f[i]+dot(A[i],m[j])*e[j];
   }
   d=hull(d,g);
  }
  assert(d.h<1e-6);double mx=0;for(auto x:f)mx=max(mx,x.a());
  for(int i=0;i<4;i++)e[i]=pm(f[i])+pm(mx*d/(1-d));
 }
};
struct J{
 P x,y,u,v;
 void set(B a){x[0]=a[0];y[0]=a[1];u[0]=a[2];v[0]=a[3];}
 B at(int n){return {x[n],y[n],u[n],v[n]};}
 B value(I h,int m){B a=at(m);for(int n=m-1;n>=0;n--){B b=at(n);for(int j=0;j<4;j++)a[j]=b[j]+h*a[j];}return a;}
};
struct Model{
 int s; // -1 incoming +1 outgoing 0 central
 P r={};
 Model(int S,I t):s(S){
  r[0]=s?I(1):sq(t);r[1]=s?I(0):2*t;r[2]=s?0:1;
 }
 J jet(B b,int D,Mat* grad=nullptr,I h=0){
  J j;j.set(b);P L[2],Q1[2],G[2],fx,fy;
  P A,Bb,C,Z[2],w[2],T[2],F[2];
  for(int n=0;n<D;n++){
   fx[n]=fy[n]=0;
   A[n]=Bb[n]=C[n]=0;
   I y2=n?mul(j.y,j.y,n):sq(j.y[0]);
   for(int m:{0,1}){
    P &l=L[m],&q=Q1[m],&g=G[m];
    l[n]=j.x[n]+(m-.5)*r[n];I z=n?mul(l,l,n):sq(l[0]);q[n]=z+y2;
    power(g,q,n,-1.5);
    fx[n]=fx[n]-mul(l,g,n);fy[n]=fy[n]-mul(j.y,g,n);
    if(grad){
     power(w[m],q,n,-2.5);Z[m][n]=z;T[m][n]=mul(l,j.y,n);F[m][n]=y2;
     A[n]=A[n]-g[n]+3*mul(Z[m],w[m],n);
     Bb[n]=Bb[n]+3*mul(T[m],w[m],n);
     C[n]=C[n]-g[n]+3*mul(F[m],w[m],n);
    }
   }
   push(j,n,fx,fy);
  }
  if(grad){
   for(int k=0;k<4;k++){
    J g;g.set(identity()[k]);
    for(int n=0;n<D;n++){
     fx[n]=mul(A,g.x,n)+mul(Bb,g.y,n);
     fy[n]=mul(Bb,g.x,n)+mul(C,g.y,n);
     push(g,n,fx,fy);
    }
    (*grad)[k]=g.value(h,D);
   }
  }
  return j;
 }
 void push(J& j,int n,P fx,P fy){
  j.x[n+1]=mul(r,j.u,n)/(n+1);j.y[n+1]=mul(r,j.v,n)/(n+1);
  j.u[n+1]=(mul(r,fx,n)+(s?2*j.x[n]-s*j.u[n]:I(0)))/(n+1);
  j.v[n+1]=(mul(r,fy,n)+(s?2*j.y[n]-s*j.v[n]:I(0)))/(n+1);
 }
 bool field(B a,B& d){
  I x=a[0],y=a[1],u=a[2],v=a[3],fx=0,fy=0;
  for(double p:{-.5,.5}){
   I l=x+p*r[0],q=sq(l)+sq(y);
   if(q.l<1e-7)return false;
   I g=inv(q*rt(q));fx=fx-l*g;fy=fy-y*g;
  }
  d={r[0]*u,r[0]*v,r[0]*fx+(s?2*x-s*u:I(0)),r[0]*fy+(s?2*y-s*v:I(0))};
  return true;
 }
};
bool step(Frame& a,int s,double t,double h,int& dips){
 B y=a.box(),e=y,d;
 Model range(s,I(t,t+h)),start(s,t);
 bool good=false;
 for(int i=0;i<8;i++){
  if(!range.field(e,d))return false;
  good=true;
  for(int j=0;j<4;j++){
   I b=y[j]+I(0,h)*d[j];
   if(b.l<=e[j].l||b.h>=e[j].h){
    e[j]=b+pm(.2*h*d[j].a()+1e-14);good=false;
   }
  }
  if(good)break;
 }
 if(!good)return false;
 if((sq(e[0])+sq(e[1])).l<1.e-4)return false;
 if(s==0 && t<=0 && t+h>=0 && (e[0]*e[3]-e[1]*e[2]).h>=-.5)return false;
 B rem=range.jet(e,N).at(N);I f=1;for(int j=0;j<N;j++)f=f*h;
 for(I& i:rem){i=i*f;if(!(i.a()<1e-14))return false;}
 I dy=e[0]*e[2]+e[1]*e[3]+(2*s)*(sq(e[0])+sq(e[1]));
 int flag=dips;
 if(dy.h<0){if(flag)return false;}
 else if(dy.l>0){flag=2;}
 else if(s==0){
  I der=e[0]*d[2]+e[1]*d[3]+e[2]*d[0]+e[3]*d[1];
  if(der.l<=0)return false;
  if(!flag)flag=1;
 }else return false;
 Mat G;start.jet(y,N-1,&G,h);
 B z=start.jet(a.c,N-1).value(h,N-1);
 for(int i=0;i<4;i++)z[i]=z[i]+rem[i];
 a.update(G,z);dips=flag;
 return true;
}
bool flow(I c,B& b,int trace=0,double end=4.5){
 Frame a(init(c));int dips=0;
 for(int s=-1;s<=1;s++){
  double t=s<0?-2:s?0:-1,h=.015625,T=s<0?0:s?end:1;
  for(;t<T;){
   h=min({T-t,2*h,.0625});
   for(;!step(a,s,t,h,dips);h/=2)if(h<1e-6){
    if(trace){printf("failed s %d t %g ",s,t);show(a.box());}return false;
   }
   t+=h;
   if(trace>1&&(t*4==floor(t*4))) {printf("s %d t %g ",s,t);show(a.box());}
  }
  if(trace){printf("s %d ",s);show(a.box());}
  if(s<1){
   Mat m=identity();m[0][2]=m[1][3]=-2;
   a.update(m,times(m,a.c));
  }
 }
 assert(dips==2);b=a.box();return true;
}
int cnt=0;
B all;
void slab(I q){
 B b;
 if(flow(q,b)&&b[0].l>-1.229&&b[0].h<-1.171&&b[2].a()<.12&&
    (sq(b[3]+.5*b[1])+.95*sq(b[1])).h<.01099){
  for(int i=0;i<4;i++)all[i]=cnt?hull(all[i],b[i]):b[i];
  cnt++;return;
 }
 assert(q.h-q.l>1.e-14);
 slab({q.l,q.m()});slab({q.m(),q.h});
}
int main(){
 chart();
 I range(.175147105,.17514725);
 printf("shoot %.17g %.17g\n",range.l,range.h);
 B b;assert(flow(range.l,b,1));assert(b[0].l>-1.179&&b[2].l>.04);
 assert(flow(range.h,b,1));assert(b[0].h<-1.211&&b[2].h<-.04);
 slab(range);printf("slabs %d, hull ",cnt);show(all);
}
