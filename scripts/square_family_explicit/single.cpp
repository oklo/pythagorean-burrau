// One integer m from release. usage: single m [order tol smax]
#include "common.h"
int main(int c,char**a){double m=atof(a[1]);int ord=c>2?atoi(a[2]):20;double tol=c>3?atof(a[3]):1e-17,smax=c>4?atof(a[4]):1e7;cout.precision(10);
 I n=power(I(m),2),d=I(4.)*n*n+I(1.),b=I(4.)*n/d,A=(I(4.)*n*n-I(1.))/d,M=I(1.)+A;IMap f=mkfield(A);IVector x(10);x[1]=I(1.);x[4]=-M;x[5]=-A/M;x[6]=A/b;x[9]=b;
 C0Rect2Set s(x);Out o=run(f,s,ord,tol,smax,1.,c>5);cout<<(o.ok?"PASS":"FAIL")<<" m="<<(long)m<<" steps="<<o.n<<" margin="<<o.H<<" Z="<<o.z<<" min_dist2>="<<o.mind<<" why="<<o.why<<endl;return o.ok?0:2;}
