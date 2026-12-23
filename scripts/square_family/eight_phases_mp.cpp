// Interval certificate: the restricted incoming parabolic orbits with intercept chi=2 pi j/8 escape. See docs/SQUARE_FAMILY.md
// usage: eight_phases_mp J YAPPROX BITS TOL ORDER SMAX [DPHASE]   (DPHASE in turns: a deliberately shifted intercept, for controls)
#include <iostream>
#include <string>
#include <cstdlib>
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
using namespace capd; using std::cout; using std::endl;
typedef MpInterval I; typedef MpFloat R; typedef MpIVector V;
static double d(const R&x){return toDouble(x);}
static I sym(const I&e){return I(-e.rightBound(),e.rightBound());}
static I pw(const I&y,int half){I r(1.),q=sqrt(y);for(int i=0;i<half;i++)r=r*q;return r;} // y^(half/2)
static I q(int a,int b){return I((double)a)/I((double)b);}
// theta(y) on the incoming parabolic orbit, normalised by theta+y^{3/2}/3 -> 0; error bound proved in the note
static I theta(const I&y){I e=q(18,100)/pw(y,7)+q(2,100)/pw(y,8);
 return -pw(y,3)/I(3.)+q(5,128)/pw(y,1)+(q(75,163840)-q(945,819200))/pw(y,5)+sym(e);}
int main(int c,char**a){try{int j=atoi(a[1]);double ya=atof(a[2]);MpFloat::setDefaultPrecision(atoi(a[3]));double tol=atof(a[4]);int ord=atoi(a[5]);double smax=atof(a[6]);cout.precision(20);
 I two(2.),pi=I::pi();I chi=two*pi*q(j,8);if(c>7)chi=chi+two*pi*I(std::string(a[7]),std::string(a[7]));
 // start near a binary apocentre: choose integer k, then y0 (a point) so that Lambda=chi+4 theta(y0) is near 2 pi k
 double L=d((chi+I(4.)*theta(I(ya))).leftBound()),k=std::floor(L/(2*M_PI));double y=ya;for(int i=0;i<60;i++){double g=d((chi+I(4.)*theta(I(y))-two*pi*I(k)).mid().leftBound());y+=g/(2*std::sqrt(y));}
 I Y(y);I Lam=chi+I(4.)*theta(Y)-two*pi*I(k);
 // s+sin s=Lam, |s|<1: monotone, so check signs at the ends of a trial interval
 double m=d(Lam.mid().leftBound())/2,w=d(Lam.rightBound()-Lam.leftBound())+std::fabs(m)*m*m+1e-25;I lo(m-w),hi(m+w);
 if(!((lo+sin(lo)).rightBound()<Lam.leftBound()&&(hi+sin(hi)).leftBound()>Lam.rightBound())){cout<<"FAIL phase inversion"<<endl;return 2;}
 I s(lo.leftBound(),hi.rightBound());for(int i=0;i<8;i++){I mi=s.mid();I n=mi-(mi+sin(mi)-Lam)/(I(1.)+cos(s));I r;if(intersection(s,n,r))s=r;}
 // energy H=w^2/2-2/y at y0
 I ss=sin(s),G=q(3,32)*ss+q(3,64)*sin(two*s)-ss*ss*ss/I(48.);
 // H in [-1/(4y^3),0] exactly, since 0<=dH/dy<=(3/4)y^-4 and H(infinity)=0; iterate from that enclosure
 I H=I(-1.,0.)*q(1,4)/pw(Y,6);I v;for(int i=0;i<6;i++){v=sqrt(I(4.)/Y+two*H);H=-q(5,32)/pw(Y,6)-q(3,4)*G*v/pw(Y,8)+q(3,128)*q(63,64)/pw(Y,10)+sym(q(3,1)/pw(Y,12)+q(4,10)/pw(Y,13));}
 v=sqrt(I(4.)/Y+two*H);
 MpIMap f("var:p,z,w;fun:1,w*(1+cos(p))/4,-0.5*z*(1+cos(p))*((z^2+((1+cos(p))^2)/16)^(-1.5));");
 MpIOdeSolver S(f,ord);S.setAbsoluteTolerance(tol);S.setRelativeTolerance(tol);MpITimeMap T(S);T.stopAfterStep(true);
 V x(3);x[0]=s;x[1]=Y;x[2]=-v;cout<<"settings";for(int i=1;i<c;i++)cout<<" "<<a[i];cout<<" capd=731079217a"<<endl;cout<<"j="<<j<<" y0="<<y<<" phase_width="<<d((Lam.rightBound()-Lam.leftBound()))<<" s0="<<s<<" H0="<<H<<endl;
 MpC0Rect2Set set(x);I Tend(smax);long n=0;int turns=0,cross=0,sw=-1,sz=1;double mindist=1e300;
 do{T(Tend,set);n++;V u(set);V e=S.getCurve()(I(I(S.getCurve().getLeftDomain()).leftBound(),I(S.getCurve().getRightDomain()).rightBound()));
  I r=(I(1.)+cos(e[0]))/two,D=power(e[1],2)+r*r/I(4.);double dd=d(D.leftBound());if(!(dd>0))mindist=0;if(dd<mindist)mindist=dd;
  if(u[2].leftBound()>R(0.)&&sw<0){sw=1;turns+=(u[1].rightBound()<R(0.));}else if(u[2].rightBound()<R(0.)&&sw>0){sw=-1;turns+=(u[1].leftBound()>R(0.));}
  if(u[1].leftBound()>R(0.)&&sz<0){sz=1;cross++;}else if(u[1].rightBound()<R(0.)&&sz>0){sz=-1;cross++;}
  I az=u[1];bool side=false;if(u[1].leftBound()>R(0.)&&u[2].leftBound()>R(0.))side=true;if(u[1].rightBound()<R(0.)&&u[2].rightBound()<R(0.)&&cross>0){side=true;az=-u[1];}
  if(side&&cross>0){I E=power(u[2],2)/two-two/az;if(E.leftBound()>R(.01)&&az.leftBound()>R(2.)){cout<<"steps="<<n<<" crossings="<<cross<<" turns="<<turns<<" min_dist2>="<<mindist<<" z="<<u[1]<<" w="<<u[2]<<" H="<<E<<"\nPASS j="<<j<<(mindist>0?" regular":" NOT_REGULAR")<<" hyperbolic escape"<<endl;return mindist>0?0:2;}}
  if(d(u[1].rightBound()-u[1].leftBound())>1){cout<<"FAIL enclosure too wide after "<<n<<" steps, turns="<<turns<<endl;return 2;}
 }while(!T.completed());cout<<"FAIL no escape by SMAX"<<endl;return 2;
 }catch(std::exception&e){cout<<"FAIL exception "<<e.what()<<endl;return 3;}}
