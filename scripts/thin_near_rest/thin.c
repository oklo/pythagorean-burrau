#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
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
int main(int c,char**a){double e0=atof(a[1]),e1=atof(a[2]);int ne=atoi(a[3]);int nmax=atoi(a[4]);double tol=1e-13;double gam=c>5?atof(a[5])*M_PI/180:M_PI/2;double tmx=c>6?atof(a[6]):50;
 for(int ie=0;ie<ne;ie++){double B=ne>1?e0+(e1-e0)*ie/(ne-1):e0;double cg=c>5?cos(gam):0;double A=B*cg+sqrt(1-B*B*(1-cg*cg)); // side opposite m1 = A, hyp-ish side 1 opposite m3, angle at body3
  m[0]=A;m[1]=B;m[2]=1;double S=1/B; // positions scaled by S
  C r[3];r[2]=0;r[0]=B*S;r[1]=A*S*(cg+I*sqrt(1-cg*cg)); // r31=B, r23=A
  U0=0;for(int i=0;i<3;i++){int j=(i+1)%3;U0+=m[i]*m[j]/cabs(r[i]-r[j]);}
  double y[N];for(int i=0;i<3;i++){C Q=csqrt(r[(i+2)%3]-r[(i+1)%3]);y[2*i]=creal(Q);y[2*i+1]=cimag(Q);}for(int i=6;i<13;i++)y[i]=0;
  double h=1e-3/(S*S);int n=0;G g=geom(y);double o[N];for(long k=0;k<4000000;k++){double er=step(y,h,o);if(!(er<=tol)){h*=fmax(.2,.9*pow(tol/(er+1e-300),.125));if(!(h>0))break;continue;}
   G q=geom(o);if(g.rhod>0&&q.rhod<=0&&o[12]>1e-6){ // refine
     double lo=0,hi=h,z[N];for(int it=0;it<45;it++){double md=.5*(lo+hi);step(y,md,z);G w=geom(z);if(w.rhod>0)lo=md;else hi=md;}step(y,hi,z);G w=geom(z);n++;
     printf("%.15g %d t=%.8g rho=%.6g K/U0= %.6e l13= %.6e x=%.5f xd=%.4g r12/r23= %.4g %.4g\n",B,n,z[12],w.rho,w.K/U0,w.l13,w.x,w.xd,z[4]*z[4]+z[5]*z[5],z[0]*z[0]+z[1]*z[1]);if(n>=nmax)break;}
   memcpy(y,o,sizeof o);g=q;h*=fmin(3,.9*pow(tol/(er+1e-300),.125));if(y[12]>tmx*pow(S,1.5)||g.rho>30*S){printf("%.15g 0 end t=%.6g rho=%.4g rhod=%.4g\n",B,y[12],g.rho,g.rhod);break;}}
 }}
