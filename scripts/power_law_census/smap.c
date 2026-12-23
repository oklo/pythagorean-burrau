#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
// The map S: masses -> launch shape of a periodic candidate, followed from the k=1.0202574 orbit.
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
static double M1,M2;
// launch: r13=B, r23=A1, angle gam at body 3, masses (M1,M2,1)
static double A1;static T run(double B,double gam,double kk){T R;R.n=0;NT++;double cg=fabs(gam-M_PI/2)<1e-14?0:cos(gam);double A=A1;(void)kk;m[0]=M1;m[1]=M2;m[2]=1;double S=1/B;C r[3];r[2]=0;r[0]=1;r[1]=A*S*(cg+I*sqrt(1-cg*cg));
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

static int solve(double*B,double*g,T*w){for(int it=0;it<15;it++){*w=run(*B,*g,0);if(w->n<2)return 0;double f=w->xd[1],e=w->l[1];if(fabs(f)+fabs(e)<1e-10)return 1;double h=1e-7;T p=run(*B+h,*g,0),q=run(*B-h,*g,0),u=run(*B,*g+h,0),v=run(*B,*g-h,0);if(p.n<2||q.n<2||u.n<2||v.n<2)return 0;
 double a=(p.xd[1]-q.xd[1])/2/h,b=(u.xd[1]-v.xd[1])/2/h,c=(p.l[1]-q.l[1])/2/h,d=(u.l[1]-v.l[1])/2/h,D=a*d-b*c;*B-=(f*d-b*e)/D;*g-=(a*e-c*f)/D;}return fabs(w->xd[1])+fabs(w->l[1])<1e-8;}
static double Bq,g;static int go(double x,double y,T*w){double x0=M1,y0=M2;int n=40;for(int i=1;i<=n;i++){M1=x0+(x-x0)*i/n;M2=y0+(y-y0)*i/n;double b=Bq,gg=g;if(!solve(&b,&gg,w)||fabs(b-Bq)>.05||fabs(gg-g)>.1)return 0;Bq=b;g=gg;}return 1;}
int main(void){double k=1.020257361969;Bq=.5380793073959;A1=sqrt(1-Bq*Bq);g=M_PI/2;double B0=Bq;M1=pow(A1,k);M2=pow(Bq,k);double x0=M1,y0=M2;T w;printf("start %d angle %.7f K %.1e\n",solve(&Bq,&g,&w),g*180/M_PI,w.K[1]);
 double L[]={.5313982,.5380793,.50,.45,.40,.35,.55,.58,.60,.65,.69};for(int i=0;i<11;i++){double b=L[i];M1=x0;M2=y0;Bq=B0;g=M_PI/2;int ok=go(sqrt(1-b*b),b,&w);if(!ok){printf("m2 %.4f lost\n",b);continue;}double c=sqrt(Bq*Bq+A1*A1-2*Bq*A1*cos(g));
  printf("Pythagorean masses (%.5f,%.5f,1): launch angle %.5f  sides (%.5f,%.5f,1)  K/U0 %.1e t %.4f\n",M1,b,g*180/M_PI,A1/c,Bq/c,w.K[1],w.t[1]);}}
