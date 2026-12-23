#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
// Traces curves of periodic candidates (B,k,angle) and solves for mass=side candidates (B,angle).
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

static int nn;
// residual (xd,l) at p=(B,k,gamma)
static int F(const double*p,double*f,T*ref,T*out){T w=run(p[0],p[2],p[1]);if(w.n<=nn||(ref&&!near_(ref,&w,nn)))return 0;f[0]=w.xd[nn];f[1]=w.l[nn];if(out)*out=w;return 1;}
static int jac(const double*p,double J[2][3],T*c){for(int j=0;j<3;j++){double h=1e-8,a[3],b[3],u[2],v[2];memcpy(a,p,24);memcpy(b,p,24);a[j]+=h;b[j]-=h;if(!F(a,u,c,0)||!F(b,v,c,0))return 0;J[0][j]=(u[0]-v[0])/2/h;J[1][j]=(u[1]-v[1])/2/h;}return 1;}
static int tang(double J[2][3],double*t){t[0]=J[0][1]*J[1][2]-J[0][2]*J[1][1];t[1]=J[0][2]*J[1][0]-J[0][0]*J[1][2];t[2]=J[0][0]*J[1][1]-J[0][1]*J[1][0];double n=sqrt(t[0]*t[0]+t[1]*t[1]+t[2]*t[2]);if(!(n>0))return 0;for(int j=0;j<3;j++)t[j]/=n;return 1;}
// Newton corrections orthogonal to t (t = unit vector; use e_k or e_gamma to hold one parameter)
static int corr(double*p,const double*t,T*c,double J[2][3]){double f[2];double pr=1e99;for(int it=0;it<12;it++){if(!F(p,f,it?c:0,c))return 0;double r=fabs(f[0])+fabs(f[1]);if(!jac(p,J,c))return 0;if(r<1e-9||(r<1e-7&&r>.5*pr))return 1;pr=r;
  double M[3][4]={{J[0][0],J[0][1],J[0][2],-f[0]},{J[1][0],J[1][1],J[1][2],-f[1]},{t[0],t[1],t[2],0}};
  for(int i=0;i<3;i++){int q=i;for(int j=i;j<3;j++)if(fabs(M[j][i])>fabs(M[q][i]))q=j;if(M[q][i]==0)return 0;for(int l=0;l<4;l++){double x=M[i][l];M[i][l]=M[q][l];M[q][l]=x;}for(int j=0;j<3;j++)if(j!=i){double z=M[j][i]/M[i][i];for(int l=0;l<4;l++)M[j][l]-=z*M[i][l];}}
  double s=1;for(int j=0;j<3;j++){double d=fabs(M[j][3]/M[j][j]);if(d*s>.03)s=.03/d;}for(int j=0;j<3;j++)p[j]+=s*M[j][3]/M[j][j];if(!(p[0]>.02&&p[0]<.9))return 0;}return 0;}
// stdin lines: angle k B turn.  mode T span(deg) : trace.  mode G : hold k, solve (B,angle)
int main(int c,char**a){double gd,k,B;int n;char m0=a[1][0];double span=c>2?atof(a[2])*M_PI/180:0;TMX=16;
 while(scanf("%lf %lf %lf %d",&gd,&k,&B,&n)==4){nn=n-1;double p[3]={B,k,gd*M_PI/180},J[2][3],t[3];T w;double ek[3]={0,1,0},eg[3]={0,0,1};
  if(m0=='G'){if(corr(p,ek,&w,J)&&tang(J,t))printf("G %.17g %.17g %.17g %d t=%.12g K=%.3e l=%.2e dkdg= %.8g\n",p[0],p[1],p[2]*180/M_PI,n,w.t[nn],w.K[nn],w.l[nn],t[1]/t[2]);continue;}
  if(!corr(p,eg,&w,J)||!tang(J,t))continue;double p0[3],t0[3];memcpy(p0,p,24);memcpy(t0,t,24);printf("P %.6g %.15g %.15g %d dkdg= %.8g dBdg= %.8g\n",gd,p[1],p[0],n,t[1]/t[2],t[0]/t[2]);
  for(int dir=-1;dir<=1;dir+=2){memcpy(p,p0,24);for(int j=0;j<3;j++)t[j]=t0[j]*(t0[2]>0?dir:-dir);double ds=2e-4;int st=0;for(;st<400;st++){double q[3],u[3],JJ[2][3];for(int j=0;j<3;j++)q[j]=p[j]+ds*t[j];
     int ok=corr(q,t,&w,JJ)&&tang(JJ,u);double dt=0,ch=0;if(ok){dt=u[0]*t[0]+u[1]*t[1]+u[2]*t[2];if(dt<0){for(int j=0;j<3;j++)u[j]=-u[j];dt=-dt;}for(int j=0;j<3;j++)ch+=pow(q[j]-p[j]-ds*t[j],2);ok=dt>.97&&sqrt(ch)<.5*ds;}
     if(!ok){ds/=2;if(ds<1e-7)break;continue;}
     if(t[2]*u[2]<0)printf("X gfold %.10g %.10g %.10g %d\n",(p[2]+(q[2]-p[2])*t[2]/(t[2]-u[2]))*180/M_PI,q[1],q[0],n);
     if(t[1]*u[1]<0)printf("X kext %.10g %.10g %.10g %d\n",(p[2]+(q[2]-p[2])*fabs(t[1])/(fabs(t[1])+fabs(u[1])))*180/M_PI,q[1],q[0],n);
     if((p[1]-1)*(q[1]-1)<0)printf("X k1 %.10g 1 %.10g %d\n",(p[2]+(q[2]-p[2])*(1-p[1])/(q[1]-p[1]))*180/M_PI,q[0],n);
     memcpy(p,q,24);memcpy(t,u,24);if(dt>.998&&ds<4e-3)ds*=1.6;if(fabs(p[2]-gd*M_PI/180)>span||fabs(p[1]-1)>.5)break;}
   printf("Z %d %.8g %.8g %.8g %s\n",dir,p[2]*180/M_PI,p[1],p[0],ds<1e-7?"stall":"end");}
  fflush(stdout);}
}
