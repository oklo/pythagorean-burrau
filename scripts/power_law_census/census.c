#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
// Census of radial-timing solutions, and 2D Newton for periodic candidates with masses side^k.
// Integrator taken from scripts/thin_near_rest/thin.c.
#define N 13
static double m[3],U0;
typedef double _Complex C;
#include <complex.h>
static void f(const double*y,double*d){C Q[3],W[3];for(int i=0;i<3;i++){Q[i]=y[2*i]+I*y[2*i+1];W[i]=y[6+2*i]+I*y[7+2*i];}
 double n[3];C A[3];double a2[3];for(int i=0;i<3;i++)n[i]=creal(Q[i]*conj(Q[i]));
 for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;A[i]=W[j]*conj(Q[k])-W[k]*conj(Q[j]);a2[i]=creal(A[i]*conj(A[i]));}
 C HQ[3]={0},HW[3]={0}; // gradients (d/dRe + i d/dIm)
 for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;double c=1/(8*m[i]);
  HQ[i]+=2*c*a2[i]*Q[i];
  // |A|^2 , A=Wj*conj(Qk)-Wk*conj(Qj): grad_Wj=2*A*Qk ; grad_Wk=-2*A*Qj ; grad_Qk=2*conj(A)*Wj ; grad_Qj=-2*conj(A)*Wk
  HW[j]+=2*c*n[i]*A[i]*Q[k];HW[k]-=2*c*n[i]*A[i]*Q[j];HQ[k]+=2*c*n[i]*conj(A[i])*W[j];HQ[j]-=2*c*n[i]*conj(A[i])*W[k];
  double mm=m[j]*m[k];HQ[i]+=2*U0*n[j]*n[k]*Q[i];HQ[j]-=2*mm*n[k]*Q[j];HQ[k]-=2*mm*n[j]*Q[k];}
 for(int i=0;i<3;i++){d[2*i]=creal(HW[i]);d[2*i+1]=cimag(HW[i]);d[6+2*i]=-creal(HQ[i]);d[7+2*i]=-cimag(HQ[i]);}d[12]=n[0]*n[1]*n[2];}
static double inertia(const double*y){double t=0;double M=m[0]+m[1]+m[2];for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;double n=y[2*i]*y[2*i]+y[2*i+1]*y[2*i+1];t+=m[j]*m[k]*n*n;}return t/M;}
static double vof(const double*y){double t=0;for(int i=0;i<3;i++)t+=y[2*i]*y[6+2*i]+y[2*i+1]*y[7+2*i];return .5*t/sqrt(sqrt(inertia(y)));}
// Gragg-free: use RKF78
static const double RK[13][12]={{0},{2./27},{1./36,1./12},{1./24,0,1./8},{5./12,0,-25./16,25./16},{1./20,0,0,1./4,1./5},{-25./108,0,0,125./108,-65./27,125./54},{31./300,0,0,0,61./225,-2./9,13./900},{2,0,0,-53./6,704./45,-107./9,67./90,3},{-91./108,0,0,23./108,-976./135,311./54,-19./60,17./6,-1./12},{2383./4100,0,0,-341./164,4496./1025,-301./82,2133./4100,45./82,45./164,18./41},{3./205,0,0,0,0,-6./41,-3./205,-3./41,3./41,6./41,0},{-1777./4100,0,0,-341./164,4496./1025,-289./82,2193./4100,51./82,33./164,12./41,0,1}};
static const double B[13]={0,0,0,0,0,34./105,9./35,9./35,9./280,9./280,0,41./840,41./840};
static double step(const double*y,double h,double*o){double k[13][N],t[N];double e=0,sq=0,sw=0;for(int n=0;n<6;n++){sq+=y[n]*y[n];sw+=y[6+n]*y[6+n];}sq=sqrt(sq);sw=sqrt(sw);for(int i=0;i<13;i++){for(int n=0;n<N;n++){double q=0;for(int j=0;j<i;j++)q+=RK[i][j]*k[j][n];t[n]=y[n]+h*q;}f(t,k[i]);}
 for(int n=0;n<N;n++){double q=0;for(int i=0;i<13;i++)q+=B[i]*k[i][n];o[n]=y[n]+h*q;double er=fabs(h*41./840*(k[0][n]+k[10][n]-k[11][n]-k[12][n]));er/=(n<6?sq:n<12?sw:1);if(er>e)e=er;}return e;}

// thin right (or general) triangle: sides: 1 opposite m1=A,... masses A,B,1 ; length unit scaled by 1/B ; prints outer maxima of body 2
typedef struct{double rho,rhod,l13,K,x,xd,z;}G;
static G geom(const double*y){C Q[3],W[3],q[3],p[3],P[3];double n[3];G g;for(int i=0;i<3;i++){Q[i]=y[2*i]+I*y[2*i+1];W[i]=y[6+2*i]+I*y[7+2*i];n[i]=creal(Q[i]*conj(Q[i]));q[i]=Q[i]*Q[i];p[i]=W[i]/(2*conj(Q[i]));}
 for(int i=0;i<3;i++)P[i]=p[(i+1)%3]-p[(i+2)%3];
 // q[1]=r1-r3 (index1: r_{0}-r_{2}) ; vectors
 C X=-q[1],V=P[2]/m[2]-P[0]/m[0];double M=m[0]+m[2];// r2-r1=q[2], r2-r3=-q[0]
 C Y=(m[0]*q[2]-m[2]*q[0])/M,Yd=P[1]/m[1]*(1+m[1]/M);
 g.rho=cabs(Y);g.rhod=creal(conj(Y)*Yd)/g.rho;g.l13=cimag(conj(X)*V);g.x=cabs(X);g.xd=creal(conj(X)*V)/g.x;g.z=0;
 double K=0;for(int i=0;i<3;i++)K+=creal(P[i]*conj(P[i]))/(2*m[i]);g.K=K;return g;}

static double TOL=1e-13,TMX=12;
typedef struct{int n;double t[6],rho[6],K[6],l[6],xd[6],x[6];}T;
static long NT=0;
static T run(double B,double gam,double kk){T R;R.n=0;NT++;double cg=fabs(gam-M_PI/2)<1e-14?0:cos(gam);double A=B*cg+sqrt(1-B*B*(1-cg*cg));
 m[0]=pow(A,kk);m[1]=pow(B,kk);m[2]=1;double S=1/B;C r[3];r[2]=0;r[0]=1;r[1]=A*S*(cg+I*sqrt(1-cg*cg));
 U0=0;for(int i=0;i<3;i++){int j=(i+1)%3;U0+=m[i]*m[j]/cabs(r[i]-r[j]);}
 double y[N],o[N];for(int i=0;i<3;i++){C Q=csqrt(r[(i+2)%3]-r[(i+1)%3]);y[2*i]=creal(Q);y[2*i+1]=cimag(Q);}for(int i=6;i<13;i++)y[i]=0;
 double h=1e-3/(S*S);G g=geom(y);for(long k=0;k<400000;k++){double er=step(y,h,o);if(!(er<=TOL)){h*=fmax(.2,.9*pow(TOL/(er+1e-300),.125));if(!(h>1e-300))break;continue;}
  G q=geom(o);if(g.rhod>0&&q.rhod<=0&&o[12]>1e-6){double lo=0,hi=h,z[N],flo=g.rhod,fhi=q.rhod;G w=q;memcpy(z,o,sizeof o);int side=0;
    for(int it=0;it<60&&hi-lo>1e-15*h;it++){double md=(it%8==7)?.5*(lo+hi):(lo*fhi-hi*flo)/(fhi-flo);if(!(md>lo&&md<hi))md=.5*(lo+hi);step(y,md,z);w=geom(z);if(fabs(w.rhod)<1e-15)break;
     if(w.rhod>0){lo=md;flo=w.rhod;if(side==1)fhi/=2;side=1;}else{hi=md;fhi=w.rhod;if(side==-1)flo/=2;side=-1;}}
    int n=R.n++;R.t[n]=z[12];R.rho[n]=w.rho;R.K[n]=w.K/U0;R.l[n]=w.l13;R.xd[n]=w.xd;R.x[n]=w.x;if(R.n>=6)break;}
  memcpy(y,o,sizeof o);g=q;h*=fmin(3,.9*pow(TOL/(er+1e-300),.125));if(y[12]>TMX*pow(S,1.5)||g.rho>30*S)break;}
 return R;}
static int near_(T*a,T*b,int n){return n<a->n&&n<b->n&&fabs(a->t[n]-b->t[n])<.05*a->t[n]&&fabs(a->rho[n]-b->rho[n])<.1*a->rho[n];}
// Newton on (xd,l)(B,k) at turn n
static int newton(double*B,double*k,double g,int n,T*out){double b=*B,kk=*k;T c=run(b,g,kk);double best=1e9;for(int it=0;it<14;it++){if(c.n<=n)return 0;double F0=c.xd[n],F1=c.l[n],r=fabs(F0)+fabs(F1);if(r<1e-10){*B=b;*k=kk;*out=c;return 1;}
  double hb=1e-8,hk=1e-8;T p=run(b+hb,g,kk),q=run(b-hb,g,kk),u=run(b,g,kk+hk),v=run(b,g,kk-hk);if(!near_(&c,&p,n)||!near_(&c,&q,n)||!near_(&c,&u,n)||!near_(&c,&v,n))return 0;
  double a=(p.xd[n]-q.xd[n])/2/hb,b1=(u.xd[n]-v.xd[n])/2/hk,c1=(p.l[n]-q.l[n])/2/hb,d=(u.l[n]-v.l[n])/2/hk,D=a*d-b1*c1;if(D==0||D!=D)return 0;
  double db=-(F0*d-b1*F1)/D,dk=-(a*F1-c1*F0)/D,s=1;int ok=0;for(int j=0;j<12;j++,s/=2){if(fabs(s*db)>.02||fabs(s*dk)>.1)continue;T w=run(b+s*db,g,kk+s*dk);if(near_(&c,&w,n)&&fabs(w.xd[n])+fabs(w.l[n])<r*(1-.1*s)){b+=s*db;kk+=s*dk;c=w;ok=1;break;}}if(!ok){if(r<1e-8){*B=b;*k=kk;*out=c;return 1;}return 0;}}
 return 0;}
// Neighbouring launches count as resolved at turn n when the turn moves by little on the inner-pair clock.
static int fine_(T*a,T*b,int n){return n<a->n&&n<b->n&&fabs(a->t[n]-b->t[n])<.2&&fabs(a->rho[n]-b->rho[n])<.1*a->rho[n]&&(a->K[n]>4||b->K[n]>4||fabs(a->x[n]-b->x[n])<.3);}
static double g,k0,LOST[6],ALL[6];static int nw=1,DEP=8,cand,res,jump,conv;
static void root(double Bp,double Bq,T*P,T*Q,int n){cand++;double lo=Bp,hi=Bq,fl=P->xd[n],fh=Q->xd[n];T w=*P;int side=0,bad=0;double md=lo;
 for(int it=0;it<70;it++){md=(it%4==3)?.5*(lo+hi):(lo*fh-hi*fl)/(fh-fl);if(!(md>lo&&md<hi))md=.5*(lo+hi);w=run(md,g,k0);if(w.n<=n){bad=1;break;}if(fabs(w.xd[n])<1e-10||hi-lo<4e-16)break;
  if(w.xd[n]*fl>0){lo=md;fl=w.xd[n];if(side==1)fh/=2;side=1;}else{hi=md;fh=w.xd[n];if(side==-1)fl/=2;side=-1;}}
 if(bad||fabs(w.xd[n])>1e-6){jump++;return;}res++;double s=(w.l[n]>0?1:-1)*sqrt(w.K[n]);double B2=md,k2=k0;T z;int ok=nw&&fabs(s)<.3?newton(&B2,&k2,g,n,&z):0;conv+=ok;
 printf("S %.6g %.6g %.16g %d %.9g %.6e %.6e %d",g*180/M_PI,k0,md,n+1,w.t[n],s,w.l[n],ok);if(ok)printf(" %.16g %.16g %.3e",B2,k2,z.K[n]);printf("\n");}
// from: first turn index still to be settled on this interval
static void seg(double Bp,double Bq,T*P,T*Q,int from,int dep){int n=from;for(;n<6;n++){if(n>=P->n&&n>=Q->n)return;if(!fine_(P,Q,n))break;if(P->xd[n]*Q->xd[n]<0)root(Bp,Bq,P,Q,n);}
 if(n==6)return;if(!dep){for(;n<6;n++)LOST[n]+=Bq-Bp;return;}double c=.5*(Bp+Bq);T M=run(c,g,k0);seg(Bp,c,P,&M,n,dep-1);seg(c,Bq,&M,Q,n,dep-1);}
// args: b0 b1 ngrid angle k [tol] [newton?] [depth]
int main(int c,char**a){double b0=atof(a[1]),b1=atof(a[2]);int ne=atoi(a[3]);double gd=atof(a[4]);k0=atof(a[5]);g=gd*M_PI/180;if(c>6)TOL=atof(a[6]);if(c>7)nw=atoi(a[7]);if(c>8)DEP=atoi(a[8]);
 T P=run(b0,g,k0);for(int i=1;i<ne;i++){double Bp=b0+(b1-b0)*(i-1)/(ne-1),B=b0+(b1-b0)*i/(ne-1);T Q=run(B,g,k0);seg(Bp,B,&P,&Q,0,DEP);P=Q;}
 printf("E %.6g %.6g %g %g cand %d res %d jump %d conv %d traj %ld lost",gd,k0,b0,b1,cand,res,jump,conv,NT);for(int n=0;n<6;n++)printf(" %.4e",LOST[n]);printf("\n");}
