// Ordinary numerics. Mass-side right triangle a=2u,b=1-u^2,c=1+u^2 released from rest (G=1).
// Follows ejections: each time one body leaves (rho>RF*sma, outward) print the outer energy, pair data;
// if bound, continue through the far turn to the next ejection.   usage: edge RF NEVENTS TMAX u...
#include <cstdio>
#include <cstdlib>
#include <cmath>
#ifdef MP
#include <mpfr.h>
#define BITS 160
struct N{mpfr_t v;N(double x=0){mpfr_init2(v,BITS);mpfr_set_d(v,x,MPFR_RNDN);}N(const N&o){mpfr_init2(v,BITS);mpfr_set(v,o.v,MPFR_RNDN);}N&operator=(const N&o){mpfr_set(v,o.v,MPFR_RNDN);return*this;}~N(){mpfr_clear(v);}};
#define OP(o,f) inline N operator o(const N&a,const N&b){N r;f(r.v,a.v,b.v,MPFR_RNDN);return r;}
OP(+,mpfr_add)OP(-,mpfr_sub)OP(*,mpfr_mul)OP(/,mpfr_div)
inline N Sqrt(const N&a){N r;mpfr_sqrt(r.v,a.v,MPFR_RNDN);return r;}
inline double D(const N&a){return mpfr_get_d(a.v,MPFR_RNDN);}
inline N parse(const char*s){N r;mpfr_set_str(r.v,s,10,MPFR_RNDN);return r;}
inline void fma_(N&r,const N&a,const N&b){mpfr_fma(r.v,a.v,b.v,r.v,MPFR_RNDN);}
const int O=30;const double EPS=1e-34;
#else
typedef double N;inline N Sqrt(N a){return sqrt(a);}inline double D(N a){return a;}inline N parse(const char*s){return atof(s);}inline void fma_(N&r,N a,N b){r+=a*b;}
const int O=22;const double EPS=1e-17;
#endif
static N X[3][2][O+2],V[3][2][O+2],d[3][2][O+2],r2[3][O+2],q[3][O+2],g[3][2][O+2];
static const int PI_[3]={1,2,0},PJ[3]={2,0,1}; // pair k = (i,j), opposite body k
static N conv(const N*a,const N*b,int k){N r=0;for(int i=0;i<=k;i++)fma_(r,a[i],b[k-i]);return r;}
int main(int c,char**A){double RF=atof(A[1]);int NE=atoi(A[2]);double TM=atof(A[3]);
 for(int a=4;a<c;a++){N u=parse(A[a]);N m[3]={N(2)*u,N(1)-u*u,N(1)+u*u};double md[3]={D(m[0]),D(m[1]),D(m[2])},Mt=md[0]+md[1]+md[2];
  for(int i=0;i<3;i++)for(int x=0;x<2;x++){X[i][x][0]=0;V[i][x][0]=0;}X[1][0][0]=m[0];X[0][1][0]=m[1];
  double t=0,tpeak=0,rpeak=0;int ev=0;bool armed=true;int far=-1;bool turned=false;printf("%s",A[a]);long n;double mind=1e9,fars=0;
  for(n=0;n<4000000&&t<TM&&ev<NE;n++){
   for(int k=0;k<=O;k++){for(int p=0;p<3;p++){int i=PI_[p],j=PJ[p];for(int x=0;x<2;x++)d[p][x][k]=X[j][x][k]-X[i][x][k];r2[p][k]=conv(d[p][0],d[p][0],k)+conv(d[p][1],d[p][1],k);
     if(!k)q[p][0]=N(1)/(r2[p][0]*Sqrt(r2[p][0]));else{N s=0;for(int l=0;l<k;l++)fma_(s,N(-1.5*(k-l)-l)*r2[p][k-l],q[p][l]);q[p][k]=s/(N(k)*r2[p][0]);}
     for(int x=0;x<2;x++)g[p][x][k]=conv(d[p][x],q[p],k);}
    if(k<O)for(int i=0;i<3;i++)for(int x=0;x<2;x++){X[i][x][k+1]=V[i][x][k]/N(k+1);N s=0;for(int p=0;p<3;p++){if(PI_[p]==i)s=s+m[PJ[p]]*g[p][x][k];if(PJ[p]==i)s=s-m[PI_[p]]*g[p][x][k];}V[i][x][k+1]=s/N(k+1);}}
   double e=0;for(int i=0;i<3;i++)for(int x=0;x<2;x++)for(int k=O-1;k<=O;k++){double w=pow(fabs(D(X[i][x][k]))+1e-300,1./k);if(w>e)e=w;w=pow(fabs(D(V[i][x][k]))+1e-300,1./k);if(w>e)e=w;}
   double h=pow(EPS,1./O)/e;if(h>1)h=1;
   for(int i=0;i<3;i++)for(int x=0;x<2;x++){N s=X[i][x][O],w=V[i][x][O];for(int k=O-1;k>=0;k--){s=s*N(h)+X[i][x][k];w=w*N(h)+V[i][x][k];}X[i][x][0]=s;V[i][x][0]=w;}
   t+=h;for(int p=0;p<3;p++)if(D(r2[p][0])<mind)mind=D(r2[p][0]);
   // hierarchy: k = body opposite the closest pair
   double P[3][2],W[3][2],R[3];for(int i=0;i<3;i++)for(int x=0;x<2;x++){P[i][x]=D(X[i][x][0]);W[i][x]=D(V[i][x][0]);}
   for(int p=0;p<3;p++)R[p]=hypot(P[PJ[p]][0]-P[PI_[p]][0],P[PJ[p]][1]-P[PI_[p]][1]);int k=R[0]<R[1]?(R[0]<R[2]?0:2):(R[1]<R[2]?1:2);
   int i=PI_[k],j=PJ[k];double mm=md[i]+md[j],dx=P[j][0]-P[i][0],dy=P[j][1]-P[i][1],vx=W[j][0]-W[i][0],vy=W[j][1]-W[i][1],r=R[k],Eb=.5*(vx*vx+vy*vy)-mm/r,sma=Eb<0?-mm/2/Eb:1e9,hb=dx*vy-dy*vx;
   double rx=P[k][0]-(md[i]*P[i][0]+md[j]*P[j][0])/mm,ry=P[k][1]-(md[i]*P[i][1]+md[j]*P[j][1])/mm,sx=W[k][0]-(md[i]*W[i][0]+md[j]*W[j][0])/mm,sy=W[k][1]-(md[i]*W[i][1]+md[j]*W[j][1])/mm,rho=hypot(rx,ry),rd=(rx*sx+ry*sy)/rho,Ho=.5*(sx*sx+sy*sy)-Mt/rho;
   if(far>=0){if(!turned&&rd<0){turned=true;tpeak=t;rpeak=rho;printf(" | turn t=%.8g rho=%.6g h=%.8g",t,rho,hb);}if(rho<4*sma){armed=true;far=-1;}}
   if(armed&&Eb<0&&rho>RF*sma&&rd>0){ev++;armed=false;far=k;turned=false;double ecc=sqrt(fabs(1-hb*hb/(mm*sma)));printf(" | ev%d t=%.6f body%d Hout=%.10g sma=%.7g h=%.8g ecc=%.5f Lout=%.6g",ev,t,k+1,Ho,sma,hb,ecc,rx*sy-ry*sx);if(Ho>0){printf(" ESC");break;}}
  }
  double K=0,U=0;for(int p=0;p<3;p++)U+=md[PI_[p]]*md[PJ[p]]/sqrt(D(r2[p][0]));
  printf(" | steps=%ld t=%.6g mind=%.3g\n",n,t,sqrt(mind));fflush(stdout);}}
