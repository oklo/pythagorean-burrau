// Interval certificate for the class 8|m (intercept 0). See docs/SQUARE_FAMILY.md, Section 5.
// usage: phase0_mp YLO YHI WLO WHI BITS TOL ORDER SMAX   (box at a binary apocentre s=0, from phase0_enclose.py)
#include <iostream>
#include <string>
#include <cstdlib>
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
using namespace capd; using std::cout; using std::endl;
typedef MpInterval I; typedef MpFloat R; typedef MpIVector V;
static double d(const R&x){return toDouble(x);}
int main(int c,char**a){try{const char*j="0";MpFloat::setDefaultPrecision(atoi(a[5]));double tol=atof(a[6]);int ord=atoi(a[7]);double smax=atof(a[8]);cout.precision(20);
 I two(2.),s(0.),Y{std::string(a[1]),std::string(a[2])},v=-I(std::string(a[3]),std::string(a[4]));
 MpIMap f("var:p,z,w;fun:1,w*(1+cos(p))/4,-0.5*z*(1+cos(p))*((z^2+((1+cos(p))^2)/16)^(-1.5));");
 MpIOdeSolver S(f,ord);S.setAbsoluteTolerance(tol);S.setRelativeTolerance(tol);MpITimeMap T(S);T.stopAfterStep(true);
 V x(3);x[0]=s;x[1]=Y;x[2]=-v;cout<<"settings";for(int i=1;i<c;i++)cout<<" "<<a[i];cout<<" capd=731079217a"<<endl;cout<<"j=0 s0=0 y0="<<Y<<" width_y="<<d(Y.rightBound()-Y.leftBound())<<" w0="<<-v<<" width_w="<<d(v.rightBound()-v.leftBound())<<endl;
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
