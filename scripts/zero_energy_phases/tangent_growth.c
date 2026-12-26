// restricted problem with tangent along the arrival curve; usage: tangent_growth n tol id stride mincrossings
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
static void rhs(double s,const double*x,double*d){double r=.5*(1+cos(s)),q=x[0]*x[0]+r*r/4,g=.5*r,q5=q*q*sqrt(q);
 d[0]=g*x[1];d[1]=-2*x[0]*q/q5*g;double fz=-2*(r*r/4-2*x[0]*x[0])/q5;for(int k=0;k<2;k++){d[2+2*k]=g*x[3+2*k];d[3+2*k]=g*fz*x[2+2*k];}}
static const double c[]={0,1./5,3./10,4./5,8./9,1,1};
static const double A[7][6]={{0},{1./5},{3./40,9./40},{44./45,-56./15,32./9},{19372./6561,-25360./2187,64448./6561,-212./729},{9017./3168,-355./33,46732./5247,49./176,-5103./18656},{35./384,0,500./1113,125./192,-2187./6784,11./84}};
static const double E[7]={71./57600,0,-71./16695,71./1920,-17253./339200,22./525,-1./40};
int main(int c0,char**a){long n=atol(a[1]);double tol=atof(a[2]);long id=atol(a[3]),np=atol(a[4]);int minp=atoi(a[5]);
 static char buf[1<<20];
 for(long i=id;i<n;i+=np){double al=(i+.5)/n;int CY=32;double w=pow(1.5*M_PI*(CY+al),2./3),cc=5./64;
  double x[6]={-w-cc/w,2/sqrt(w)*(1-cc/w/w),-2/sqrt(w),-2/(w*w),0,1},s=-2*M_PI*CY,h=.05;int p=0,res=0;int bl=0;double zmax=0,lg=0;
  double smax=4e5;
  while(1){double k[7][6],t[6];for(int j=0;j<7;j++){for(int m=0;m<6;m++){t[m]=x[m];for(int l=0;l<j;l++)t[m]+=h*A[j][l]*k[l][m];}rhs(s+c[j]*h,t,k[j]);}
   double e=0,S1=hypot(x[2],x[3]),S2=hypot(x[4],x[5]);for(int m=0;m<6;m++){double q=0;for(int j=0;j<7;j++)q+=E[j]*k[j][m];double sc=m<2?1e-3+fabs(x[m]):m<4?S1:S2;q=fabs(h*q)/(tol*sc);if(q>e)e=q;}
   double f=e>0?.9*pow(e,-.2):5;if(f>5)f=5;if(f<.2)f=.2;if(!(e<=1)&&h>1e-12){h*=f;continue;}
   int cr=(x[0]<0)!=(t[0]<0);double fr=fabs(x[0])/(fabs(x[0])+fabs(t[0]));if(fabs(t[0])>zmax)zmax=fabs(t[0]);
   if(cr){p++;double v=x[1]+fr*(t[1]-x[1]),sg=v>0?1:-1;double dz=x[2]+fr*(t[2]-x[2]),dv=x[3]+fr*(t[3]-x[3]);double sc=s+fr*h,r=.5*(1+cos(sc));
     // section coordinates: dt=-dz/v ; dv (force vanishes at z=0); fold by symmetry
     if(bl<(1<<20)-200)bl+=sprintf(buf+bl,"X %.9f %d ph %.4f v %.4f dt %.4e dv %.4e zmax %.3g r %.3g\n",al,p,fmod(sc/2/M_PI+1000,1),fabs(v),-dz/v*exp(0),dv*sg,zmax,r);zmax=0;}
   s+=h;memcpy(x,t,sizeof x);h*=f;if(h>.5)h=.5;
   if(p>0&&x[0]*x[1]>0&&.5*x[1]*x[1]-2/fabs(x[0])>0){res=1;break;}
   if(p>=400){res=2;break;}if(s>smax){res=3;break;}}
  if(p>=minp){buf[bl]=0;fputs(buf,stdout);printf("E %.9f %d %d\n",al,p,res);}bl=0;}
}
