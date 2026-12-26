#define LIB
#include "proof.cpp"
using Matrix=array<B,4>;
Matrix gradient(B y,Rdata rd,I h){
 Jet a;
 const int D=N-1;
 a.make(y,rd,0,D);
 P Z,d,q,g,f,w,A,C,H,p,o;
 P &r=a.r;
 for(int i=0;i<D;i++){
  Z[i]=i?mul(a.z,a.z,i):sq(a.z[0]);d[i]=i?mul(r,r,i):sq(r[0]);q[i]=Z[i]+.25*d[i];
  power(g,q,i,-1.5);power(f,q,i,-2.5);power(w,q,i,-1);
  A[i]=-2*g[i]+6*mul(Z,f,i);
  C[i]=-2*g[i]+1.5*mul(d,f,i);
  o[i]=mul(w,f,i);p[i]=6*f[i]-7.5*mul(d,o,i);
  H[i]=mul(a.z,a.x,i);
 }
 P ax,cx,bx,t;
 for(int i=0;i<D;i++){ax[i]=mul(A,r,i);cx[i]=mul(C,r,i);t[i]=mul(H,p,i);bx[i]=mul(t,r,i);}
 Matrix G;
 for(int j=0;j<4;j++){
  Jet b;
  b.z[0]=(j==0);b.v[0]=(j==1);b.x[0]=(j==2);b.u[0]=(j==3);
  for(int i=0;i<D;i++){
   b.z[i+1]=j<2?mul(r,b.v,i)/(i+1):I(0);
   b.v[i+1]=j<2?mul(ax,b.z,i)/(i+1):I(0);
   b.x[i+1]=mul(r,b.u,i)/(i+1);
   b.u[i+1]=(mul(cx,b.x,i)+(j<2?mul(bx,b.z,i):I(0)))/(i+1);
  }
  G[j]=b.value(h,D);
 }
 return G;
}
B act(Matrix G,B d){B p;for(int i=0;i<4;i++){
 p[i]=0;
 for(int j=0;j<4;j++)p[i]=p[i]+G[j][i]*d[j];
}return p;}
struct Set{
 B c,d,e; // c+d*t+R*e
 B R;
 Set(B a,B slope={0,0,0,0}){
  R={1,0,1,0};for(int i=0;i<4;i++){c[i]=a[i].m();d[i]=slope[i].m();e[i]=pm(a[i]-c[i])+pm(slope[i]-d[i]);}
 }
 B box(){
  B y;for(int i:{0,2}){
   y[i]=c[i]+pm(d[i])+R[i]*e[i]-R[i+1]*e[i+1];
   y[i+1]=c[i+1]+pm(d[i+1])+R[i+1]*e[i]+R[i]*e[i+1];
  }return y;
 }
 bool step(int id,int k,B& tubeout,double tol=1e-11){
  I h=pi*k/grid;Rdata rd=binary(id),f=tubeR(rd,h);
  B y=box(),w;
  for(auto a:y)if(!a.ok()||a.h-a.l>20)return false;
  if(!tube(y,w,h,f,0))return false;
  tubeout=w;
  Jet j;j.make(w,f,0,N);B rem=j.at(N);I fac=1;for(int i=0;i<N;i++)fac=fac*h;
  for(int i=0;i<4;i++){rem[i]=rem[i]*fac;if(!(rem[i].a()<tol))return false;}
  j.make(c,rd,0,N-1);B a=j.value(h,N-1);
  Matrix G=gradient(y,rd,h);
  B b=act(G,d),u;
  for(int i=0;i<4;i++){
   c[i]=a[i].m();d[i]=b[i].m();u[i]=a[i]-c[i]+rem[i]+pm(b[i]-d[i]);
  }
  B l={R[0],R[1],0,0},r={-R[1],R[0],0,0};
  B col[4]={act(G,l),act(G,r),G[2],G[3]};
  for(int i=2;i<4;i++){
   col[2][i]=G[2][i]*R[2]+G[3][i]*R[3];
   col[3][i]=G[3][i]*R[2]-G[2][i]*R[3];
  }
  B ne;
  for(int i:{0,2}){
   double x=col[i][i].m(),y0=col[i][i+1].m(),s=hypot(x,y0);
   if(!(s>1e-5&&s<1e5))return false;
   I p=R[i]=x/s,q0=R[i+1]=y0/s,det=sq(p)+sq(q0);
   I e0=p*u[i]+q0*u[i+1],e1=p*u[i+1]-q0*u[i];
   for(int t=0;t<i+2;t++){
    e0=e0+(p*col[t][i]+q0*col[t][i+1])*e[t];
    e1=e1+(p*col[t][i+1]-q0*col[t][i])*e[t];
   }
   ne[i]=pm(e0/det);ne[i+1]=pm(e1/det);
  }
  e=ne;return true;
 }
 int pos=-grid;
 bool go(int end,int direction=0){
  int k=32;
  while(pos<end){
   k=min({k*2,64,end-pos});Set a=*this;B t;
   for(;;k/=2){
    if(!k)return false;
    *this=a;
    if(step(pos,k,t))break;
   }
   if(direction&&t[1].l<=0)return false;
   pos+=k;
  }return true;
 }
};
B cart(B y){
 I x=-y[0]*y[2],u=-y[1]*y[2]+y[3]/(-y[0]);
 return {y[0],y[1],x,u};
}
#ifndef MAIN
int main(){
 for(double a:{-.08,-.07392,.0,.055,.095,.12,.195,.26,.30}){
  B y=start(a);Set s(cart(y));printf("%.8g\n",a);
  for(int i=0;i<4;i++){
   if(!s.go(i*grid)){puts("fail");break;}y=s.box();show(y);
   if(y[0].l>0){show(y[0]*y[3]-y[1]*y[2]);puts("");}
  }
 }
}
#endif
