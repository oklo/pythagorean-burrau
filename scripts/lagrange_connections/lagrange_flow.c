// Zero-energy, zero-L collision-manifold flow from Lagrange (v<0). s'=w, w'=gradU-(v/2)w-|w|^2 s, v'=|w|^2/2 ; time d tau = Ũ^{-3/2} d sigma
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define N 12
static double m[3];
static double pot(const double*s,double*g){double U=0;for(int i=0;i<6;i++)g[i]=0;
 for(int i=0;i<3;i++)for(int j=i+1;j<3;j++){double dx=s[2*j]-s[2*i],dy=s[2*j+1]-s[2*i+1];double r2=dx*dx+dy*dy,r=sqrt(r2),k=m[i]*m[j]/r;U+=k;k/=r2;
  g[2*i]+=k*dx/m[i];g[2*i+1]+=k*dy/m[i];g[2*j]-=k*dx/m[j];g[2*j+1]-=k*dy/m[j];}
 return U;}
static double ip(const double*a,const double*b){double t=0;for(int i=0;i<3;i++)t+=m[i]*(a[2*i]*b[2*i]+a[2*i+1]*b[2*i+1]);return t;}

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
  double mm=m[j]*m[k];HQ[j]-=2*mm*n[k]*Q[j];HQ[k]-=2*mm*n[j]*Q[k];}
 for(int i=0;i<3;i++){d[2*i]=creal(HW[i]);d[2*i+1]=cimag(HW[i]);d[6+2*i]=-creal(HQ[i]);d[7+2*i]=-cimag(HQ[i]);}}
static double inertia(const double*y){double t=0;double M=m[0]+m[1]+m[2];for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;double n=y[2*i]*y[2*i]+y[2*i+1]*y[2*i+1];t+=m[j]*m[k]*n*n;}return t/M;}
static double vof(const double*y){double t=0;for(int i=0;i<3;i++)t+=y[2*i]*y[6+2*i]+y[2*i+1]*y[7+2*i];return .5*t/sqrt(sqrt(inertia(y)));}
// Gragg-free: use RKF78
static const double RK[13][12]={{0},{2./27},{1./36,1./12},{1./24,0,1./8},{5./12,0,-25./16,25./16},{1./20,0,0,1./4,1./5},{-25./108,0,0,125./108,-65./27,125./54},{31./300,0,0,0,61./225,-2./9,13./900},{2,0,0,-53./6,704./45,-107./9,67./90,3},{-91./108,0,0,23./108,-976./135,311./54,-19./60,17./6,-1./12},{2383./4100,0,0,-341./164,4496./1025,-301./82,2133./4100,45./82,45./164,18./41},{3./205,0,0,0,0,-6./41,-3./205,-3./41,3./41,6./41,0},{-1777./4100,0,0,-341./164,4496./1025,-289./82,2193./4100,51./82,33./164,12./41,0,1}};
static const double B[13]={0,0,0,0,0,34./105,9./35,9./35,9./280,9./280,0,41./840,41./840};
static double step(const double*y,double h,double*o){double k[13][N],t[N];double e=0,sq=0,sw=0;for(int n=0;n<6;n++){sq+=y[n]*y[n];sw+=y[6+n]*y[6+n];}sq=sqrt(sq);sw=sqrt(sw);for(int i=0;i<13;i++){for(int n=0;n<N;n++){double q=0;for(int j=0;j<i;j++)q+=RK[i][j]*k[j][n];t[n]=y[n]+h*q;}f(t,k[i]);}
 for(int n=0;n<N;n++){double q=0;for(int i=0;i<13;i++)q+=B[i]*k[i][n];o[n]=y[n]+h*q;double er=fabs(h*41./840*(k[0][n]+k[10][n]-k[11][n]-k[12][n]));er/=(n<6?sq:sw);if(er>e)e=er;}return e;}
static double area(const double*s){return .5*((s[2]-s[0])*(s[5]-s[1])-(s[3]-s[1])*(s[4]-s[0]));}
static int mid(const double*s){for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;double d=(s[2*j]-s[2*i])*(s[2*k]-s[2*i])+(s[2*j+1]-s[2*i+1])*(s[2*k+1]-s[2*i+1]);if(d<0)return i+1;}return 0;}
typedef struct{double th,F0,F1,P;int ns,z,ok;char w[24];}S;
static S*A;static int nA=0;
int main(int c,char**a){double u=atof(a[1]);A=malloc(sizeof(S)*400000);int nth=atoi(a[2]);double t0=c>3?atof(a[3]):0,t1=c>4?atof(a[4]):2*M_PI;double eps=c>5?atof(a[5]):1e-3;double tol=c>6?atof(a[6]):1e-13;
 m[0]=2*u;m[1]=1-u*u;m[2]=1+u*u;double M=m[0]+m[1]+m[2];for(int i=0;i<3;i++)m[i]/=M;
 double q[6]={0,0,1,0,.5,sqrt(3)/2};double cx=0,cy=0;for(int i=0;i<3;i++){cx+=m[i]*q[2*i];cy+=m[i]*q[2*i+1];}for(int i=0;i<3;i++){q[2*i]-=cx;q[2*i+1]-=cy;}
 double R=sqrt(ip(q,q));for(int i=0;i<6;i++)q[i]/=R;double g[6];double UL=pot(q,g),vL=sqrt(2*UL);
 // shape tangent basis: orth to q, rotation, translations. Complex: Hermitian orth complement of q in COM space: 1 complex dim: e, ie
 double e[2][6];{ // vector orthogonal: conj cross: p_i = conj((q_j-q_k))/m_i
  double cq[6];for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;cq[2*i]=(q[2*j]-q[2*k])/m[i];cq[2*i+1]=-(q[2*j+1]-q[2*k+1])/m[i];}
  double n=sqrt(ip(cq,cq));for(int i=0;i<6;i++)e[0][i]=cq[i]/n;for(int i=0;i<3;i++){e[1][2*i]=-e[0][2*i+1];e[1][2*i+1]=e[0][2*i];}}
 double H[2][2];for(int b=0;b<2;b++){double qp[6],qm[6],gp[6],gm[6],d=1e-5;for(int s=0;s<2;s++){double*z=s?qm:qp;for(int i=0;i<6;i++)z[i]=(q[i]+(s?-d:d)*e[b][i])/sqrt(1+d*d);double*G=s?gm:gp;double U=pot(z,G);for(int i=0;i<6;i++)G[i]+=U*z[i];}
  for(int k=0;k<2;k++){double df[6];for(int i=0;i<6;i++)df[i]=(gp[i]-gm[i])/(2*d);H[k][b]=ip(df,e[k]);}}
 double tr=H[0][0]+H[1][1],dt=H[0][0]*H[1][1]-H[0][1]*H[1][0],ds=sqrt(tr*tr/4-dt),mu[2]={tr/2+ds,tr/2-ds};double E[2][6],lam[2];
 for(int k=0;k<2;k++){double x=H[0][1],y=mu[k]-H[0][0];if(fabs(x)<1e-9&&fabs(y)<1e-9){x=mu[k]-H[1][1];y=H[1][0];}double n=hypot(x,y);x/=n;y/=n;for(int i=0;i<6;i++)E[k][i]=x*e[0][i]+y*e[1][i];lam[k]=vL/4+sqrt(vL*vL/16+mu[k]);}
 if(getenv("DBG"))fprintf(stderr,"u=%g UL=%.8f vL=%.8f mu=%.6f %.6f lam=%.6f %.6f\n",u,UL,vL,mu[0],mu[1],lam[0],lam[1]);

 double stk[4096];int sp=0;double wmin=c>8?atof(a[8]):1e-7;
 // process: initial grid ascending, with interval refinement through explicit stack
 for(int n=nth;n>=0;n--)stk[sp++]=t0+(t1-t0)*n/nth;
 while(sp>0){double th=stk[sp-1];double rh=pow(eps,1/lam[1]);double x[2]={eps*0+pow(rh,lam[0])*cos(th),eps*sin(th)};double z[13],y[N];

  for(int i=0;i<6;i++){z[i]=q[i]+x[0]*E[0][i]+x[1]*E[1][i];z[6+i]=lam[0]*x[0]*E[0][i]+lam[1]*x[1]*E[1][i];}
  double nn=sqrt(ip(z,z));for(int i=0;i<6;i++)z[i]/=nn;double pr=ip(z,z+6);double Jy[6];for(int i=0;i<6;i++)z[6+i]-=pr*z[i];for(int i=0;i<3;i++){Jy[2*i]=-z[2*i+1];Jy[2*i+1]=z[2*i];}pr=ip(Jy,z+6);for(int i=0;i<6;i++)z[6+i]-=pr*Jy[i];
  double U=pot(z,g);double v0=-sqrt(2*U-ip(z+6,z+6));
  // physical: r=1, positions z, velocities v0*z+w ; relative q_i=r_k-r_j ; need p_i with P1=p2-p3 etc, sum p =0 gauge
  C r_[3],Pm[3],qq[3],pp[3];for(int i=0;i<3;i++){r_[i]=z[2*i]+I*z[2*i+1];Pm[i]=m[i]*((v0*z[2*i]+z[6+2*i])+I*(v0*z[2*i+1]+z[7+2*i]));}
  for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;qq[i]=r_[k]-r_[j];pp[i]=(Pm[k]-Pm[j])/3;}
  // check: P_i = p_j-p_k -> (P_i-P_k)/3-(P_j-P_i)/3=(2P_i-P_j-P_k)/3=P_i ok
  for(int i=0;i<3;i++){C Q=csqrt(qq[i]);C W=2*conj(Q)*pp[i];y[2*i]=creal(Q);y[2*i+1]=cimag(Q);y[6+2*i]=creal(W);y[7+2*i]=cimag(W);}
  double kap=c>7?atof(a[7]):0.99;double h=1e-2;int ns=0;char word[80]="-";int k;int ok=0;double vt=kap*vL;double o[N];double vy=vof(y);
  for(k=0;k<100000;k++){double er=step(y,h,o);if(!(er<=tol)){h*=fmax(.2,.9*pow(tol/(er+1e-300),.125));if(!(h>0))break;continue;}
   double vo=vof(o);
   if(vo>vt){if(vo-vt<1e-13){memcpy(y,o,sizeof o);ok=1;break;} h*=fmin(.97,fmax(.02,(vt-vy)/(vo-vy)));if(vt-vy<1e-13){ok=1;break;}continue;}
   double ry[6],ro[6];for(int i=0;i<3;i++){int j=(i+1)%3;C a1=conj(y[2*i]+I*y[2*i+1])*(y[2*j]+I*y[2*j+1]),a2=conj(o[2*i]+I*o[2*i+1])*(o[2*j]+I*o[2*j+1]);ry[2*i]=creal(a1);ry[2*i+1]=cimag(a1);ro[2*i]=creal(a2);ro[2*i+1]=cimag(a2);}
   // syzygy when q1 x q2 changes sign: real or imag part of conj(Q1)Q2 zero ; count each
   for(int e_=0;e_<2;e_++)if(ry[e_]*ro[e_]<0){double n[3];for(int i=0;i<3;i++)n[i]=o[2*i]*o[2*i]+o[2*i+1]*o[2*i+1];int mx=n[0]>n[1]?(n[0]>n[2]?0:2):(n[1]>n[2]?1:2);if(ns<70){word[ns]='1'+mx;word[ns+1]=0;}ns++;}
   memcpy(y,o,sizeof o);vy=vo;h*=fmin(3,.9*pow(tol/(er+1e-300),.125));
   if(vt-vy<1e-13){ok=1;break;}}
  {double r2=inertia(y),r=sqrt(r2);C Q,W;double v=vof(y);for(int i=0;i<3;i++){Q=y[2*i]+I*y[2*i+1];W=y[6+2*i]+I*y[7+2*i];qq[i]=Q*Q;pp[i]=W/(2*conj(Q));}
   for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;Pm[i]=pp[j]-pp[k];r_[i]=(m[j]*(-qq[k])+m[k]*qq[j])*1.0; /* r_i - com = -(sum m_l (r_l-r_i)); r_j-r_i=q_k ; r_k-r_i=-q_j */ }
   for(int i=0;i<3;i++){z[2*i]=creal(r_[i])/r;z[2*i+1]=cimag(r_[i])/r;C wv=Pm[i]/m[i]*sqrt(r);z[6+2*i]=creal(wv)-v*z[2*i];z[7+2*i]=cimag(wv)-v*z[2*i+1];}z[12]=v;}
  double ar=area(z);if(ar<0)for(int i=0;i<3;i++){z[2*i+1]*=-1;z[7+2*i]*=-1;}
  if(getenv("DBG"))fprintf(stderr,"I=%.3e norm=%.12f Eerr=%.2e v=%.6f k=%d\n",inertia(y),ip(z,z),(z[12]*z[12]+ip(z+6,z+6))/2/pot(z,g)-1,z[12],k);
  double Jq[6],Je[6];for(int i=0;i<3;i++){Jq[2*i]=-q[2*i+1];Jq[2*i+1]=q[2*i];}
  double cr=ip(q,z),ci=ip(Jq,z),dr=ip(q,z+6),di=ip(Jq,z+6),er=ip(e[0],z),ei=ip(e[1],z),fr=ip(e[0],z+6),fi=ip(e[1],z+6);
  double n2=cr*cr+ci*ci;double zr=(er*cr+ei*ci)/n2,zi=(ei*cr-er*ci)/n2;double tr1=fr-(zr*dr-zi*di),ti=fi-(zr*di+zi*dr);double wr=(tr1*cr+ti*ci)/n2,wi=(ti*cr-tr1*ci)/n2;
  double F[2],P[2];for(int k2=0;k2<2;k2++){double a0=ip(E[k2],e[0]),a1=ip(E[k2],e[1]);double x_=a0*zr+a1*zi,p_=a0*wr+a1*wi;double sq=sqrt(vL*vL/16+mu[k2]),lm=-vL/4-sq;F[k2]=(p_-lm*x_)/(2*sq);P[k2]=(p_-(-vL/4+sq)*x_)/(-2*sq);}
  S r;r.th=th;r.F0=F[0];r.F1=F[1];r.P=hypot(P[0],P[1]);r.ns=ns;r.z=ar>0?1:-1;r.ok=ok;strncpy(r.w,word,23);r.w[23]=0;
  if(nA&&nA<399990){S*p=&A[nA-1];double dF=hypot(p->F0-r.F0,p->F1-r.F1),mn=fmin(hypot(p->F0,p->F1),hypot(r.F0,r.F1));
   if(r.th-p->th>wmin&&(p->z!=r.z||dF>0.15*(0.15+mn))&&sp<4090){stk[sp++]=0.5*(p->th+r.th);continue;}}
  A[nA++]=r;sp--;}
 for(int n=1;n<nA-1;n++){S*p=A+n-1,*q=A+n,*r=A+n+1;double f0=hypot(p->F0,p->F1),f1=hypot(q->F0,q->F1),f2=hypot(r->F0,r->F1);
  if(f1<0.6&&(p->z!=q->z||f1<=f0)&&(r->z!=q->z||f1<f2)){double sg;S*x=q,*y2=r;if(r->z!=q->z){x=p;y2=q;}sg=x->F0*y2->F1-x->F1*y2->F0;
   printf("%.17g %.15g %+.6g %d %d %s %d edge%d%d %.3g\n",u,q->th,sg>0?f1:-f1,nA,q->ns,q->w,q->z,p->z!=q->z,r->z!=q->z,q->P);}}
}
