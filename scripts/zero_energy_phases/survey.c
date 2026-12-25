// Sitnikov e=1 limit: z''=-2z/(z^2+r^2/4)^{3/2}, r=(1+cos s)/2, dtheta=(1+cos s)/4 ds ; phase chi: s+sin s = chi+4theta
// integrate in s (dtheta = r/2 ds); start at y=60 with series start. ordinary double, RK8-ish via DOP853-free: use RK4 with adaptive halving
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static void rhs(double s,const double*x,double*d){double r=.5*(1+cos(s)),q=x[0]*x[0]+r*r/4,g=.5*r;d[0]=g*x[1];d[1]=q>0?-2*x[0]/(q*sqrt(q))*g:0;}
static const double c[]={0,1./5,3./10,4./5,8./9,1,1};
static const double A[7][6]={{0},{1./5},{3./40,9./40},{44./45,-56./15,32./9},{19372./6561,-25360./2187,64448./6561,-212./729},{9017./3168,-355./33,46732./5247,49./176,-5103./18656},{35./384,0,500./1113,125./192,-2187./6784,11./84}};
static const double E[7]={71./57600,0,-71./16695,71./1920,-17253./339200,22./525,-1./40};
int main(int c0,char**a){long n=atol(a[1]);int maxp=atoi(a[2]);double tol=atof(a[3]);long id=atol(a[4]),np=atol(a[5]);
 for(long i=id;i<n;i+=np){double chi=2*M_PI*(i+.5)/n,y=60;
  // theta at y: -y^1.5/3 + 5/128 y^-.5
  double th=-pow(y,1.5)/3+5./128/sqrt(y),L=chi+4*th,s=L;for(int k=0;k<200;k++){double F=s+sin(s)-L,dF=1+cos(s);if(dF<1e-3)dF=1e-3;double ds=-F/dF;if(fabs(ds)>.5)ds=ds>0?.5:-.5;s+=ds;if(fabs(F)<1e-15)break;}
  double r=.5*(1+cos(s)),G=3./32*sin(s)+3./64*sin(2*s)-pow(sin(s),3)/48,H=-5./32*pow(y,-3)-.75*G*(2/sqrt(y))*pow(y,-4);
  double x[2]={-y,sqrt(2*(H+2/y))},h=.05;int p=0,res=0;double smax=s+4e6; double zmx=0;
  while(1){double k[7][2],t[2];for(int j=0;j<7;j++){for(int m=0;m<2;m++){t[m]=x[m];for(int l=0;l<j;l++)t[m]+=h*A[j][l]*k[l][m];}rhs(s+c[j]*h,t,k[j]);}
   double e=0;for(int m=0;m<2;m++){double q=0;for(int j=0;j<7;j++)q+=E[j]*k[j][m];q=fabs(h*q)/(tol*(1e-3+fabs(x[m])));if(q>e)e=q;}
   double f=e>0?.9*pow(e,-.2):5;if(f>5)f=5;if(f<.2)f=.2;
   if(e>1&&h>1e-12){h*=f;continue;}
   int cr=(x[0]<0)!=(t[0]<0);s+=h;x[0]=t[0];x[1]=t[1];h*=f;if(h>.5)h=.5;if(cr)p++;
   if(p>0&&x[0]*x[1]>0&&.5*x[1]*x[1]-2/fabs(x[0])>0){res=1;break;}
   if(p>maxp){res=2;break;} if(s>smax){res=3;break;}}
  printf("%.10f %d %d %.4g\n",chi/2/M_PI,res,p,s);}
}
