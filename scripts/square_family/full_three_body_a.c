// Full three-body run for the triple (a^2-1,2a,a^2+1); usage: TOL a ... Pair {1,3} in Levi-Civita form with its energy as a variable, body 2 in Jacobi form.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#undef I
#define J _Complex_I
typedef double _Complex C;
#define N 9
static double A,Bm,M,mu;
static const double RK[13][12]={{0},{2./27},{1./36,1./12},{1./24,0,1./8},{5./12,0,-25./16,25./16},{1./20,0,0,1./4,1./5},{-25./108,0,0,125./108,-65./27,125./54},{31./300,0,0,0,61./225,-2./9,13./900},{2,0,0,-53./6,704./45,-107./9,67./90,3},{-91./108,0,0,23./108,-976./135,311./54,-19./60,17./6,-1./12},{2383./4100,0,0,-341./164,4496./1025,-301./82,2133./4100,45./82,45./164,18./41},{3./205,0,0,0,0,-6./41,-3./205,-3./41,3./41,6./41,0},{-1777./4100,0,0,-341./164,4496./1025,-289./82,2193./4100,51./82,33./164,12./41,0,1}};
static const double B[13]={0,0,0,0,0,34./105,9./35,9./35,9./280,9./280,0,41./840,41./840};

static C Phi(C z){double r=cabs(z);return z/(r*r*r);}
// y: w(2) w'(2) E Y(2) V(2)
static void f(const double*y,double*d){C w=y[0]+J*y[1],p=y[2]+J*y[3],Y=y[5]+J*y[6],V=y[7]+J*y[8];double E=y[4],r=creal(w*conj(w));C X=w*w; // X=r1-r3, Y=r2-cm
 C d3=Y+(A/M)*X,d1=Y-(1/M)*X; // r2-r3, r2-r1
 C f1=Phi(d1),f3=Phi(d3);C P=Bm*(f1-f3);C w2=.5*E*w+.5*r*conj(w)*P;C Xs=2*w*p;double Es=creal(conj(Xs)*P);C Ac=-(1+Bm/M)*(A*f1+f3);
 d[0]=creal(p);d[1]=cimag(p);d[2]=creal(w2);d[3]=cimag(w2);d[4]=Es;d[5]=r*creal(V);d[6]=r*cimag(V);d[7]=r*creal(Ac);d[8]=r*cimag(Ac);}
static double cmp[N];
static double step(const double*y,double h,double*inc){double k[13][N],t[N],e=0;for(int i=0;i<13;i++){for(int n=0;n<N;n++){double q=0;for(int j=0;j<i;j++)q+=RK[i][j]*k[j][n];t[n]=y[n]+h*q;}f(t,k[i]);}
 double aY=hypot(y[5],y[6]),aV=hypot(y[7],y[8])+1e-3;for(int n=0;n<N;n++){double q=0;for(int i=0;i<13;i++)q+=B[i]*k[i][n];inc[n]=h*q;double er=fabs(h*41./840*(k[0][n]+k[10][n]-k[11][n]-k[12][n]));er/=(n<5?1:n<7?aY:aV);if(er>e)e=er;}return e;}
int main(int c,char**a){double tol=atof(a[1]);for(int q=2;q<c;q++){double aa=atof(a[q]),mm=aa,n=aa/2,D=4*n*n+1;A=(4*n*n-1)/D;Bm=4*n/D;double S=1/Bm;M=1+A;
 double y[N]={1,0,0,0,-M,-A/M,A*S,0,0};for(int i=0;i<N;i++)cmp[i]=0;double h=.05,inc[N];int nt=0;double pr=-1;printf("tol %.0e a=%.0f turns",tol,mm);int ok=0;double rm=1e9;
 for(long k=0;k<60000000;k++){double er=step(y,h,inc);if(!(er<=tol)){h*=fmax(.2,.9*pow(tol/(er+1e-300),.125));if(!(h>1e-300))break;continue;}
  for(int i=0;i<N;i++){double z=inc[i]-cmp[i],t=y[i]+z;cmp[i]=(t-y[i])-z;y[i]=t;}h*=fmin(3,.9*pow(tol/(er+1e-300),.125));
  double R=hypot(y[5],y[6]),rd=(y[5]*y[7]+y[6]*y[8])/R;if(R<rm)rm=R;if(pr>0&&rd<=0&&rm<S/2){printf(" %.4f",R);if(++nt>=12)break;}pr=rd;double H=.5*rd*rd-(M+Bm)/R;if(rm<3&&rd>0&&H>.005&&R>12){printf(" ESCAPE H=%.4f",H);ok=1;break;}}
 printf("%s\n",ok?"":" undecided");fflush(stdout);}}
