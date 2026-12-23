// Interval Krawczyk proof of brake-to-brake orbits with masses (A,B,1) equal to opposite sides. See docs/THIN_PAIR_PROOF.md
// usage: thin_pair_mp center P B S BITS TOL ORDER          (Newton update of the centre, not a proof)
//        thin_pair_mp prove  P B S BITS TOL ORDER RP RB RS (proof)
#include <iostream>
#include <string>
#include <cstdlib>
#include <chrono>
#include "capd/capdlib.h"
#include "capd/mpcapdlib.h"
using namespace capd; using std::string; using std::cout; using std::endl;
typedef MpInterval I; typedef MpFloat R; typedef MpIVector V; typedef MpIMatrix Mx;
const int N=13; // wx wy zx zy h gx gy px py ell A B S
static void rep(string&s,const string&a,const string&b){size_t p=0;while((p=s.find(a,p))!=string::npos){s.replace(p,a.size(),b);p+=b.size();}}
static string field(){string s=
 "var:wx,wy,zx,zy,h,gx,gy,px,py,ell,A,B,S;fun:S*zx,S*zy,"
 "S*(0.5*h*wx+0.5*RR*B*(wx*FX+wy*FY)),S*(0.5*h*wy+0.5*RR*B*(wx*FY-wy*FX)),"
 "S*2*B*((wx*zx-wy*zy)*FX+(wx*zy+wy*zx)*FY),S*RR*px,S*RR*py,"
 "-S*RR*(1+B/(1+A))*(A*UX*C1+VX*C3),-S*RR*(1+B/(1+A))*(A*UY*C1+VY*C3),"
 "S*RR*B*(XX*FY-YY*FX),0*A,0*A,0*A;";
 rep(s,"FX","(VX*C3-UX*C1)");rep(s,"FY","(VY*C3-UY*C1)");
 rep(s,"C1","((UX^2+UY^2)^(-1.5))");rep(s,"C3","((VX^2+VY^2)^(-1.5))");
 rep(s,"UX","(gx+XX/(1+A))");rep(s,"UY","(gy+YY/(1+A))");rep(s,"VX","(gx-A*XX/(1+A))");rep(s,"VY","(gy-A*YY/(1+A))");
 rep(s,"XX","(wx^2-wy^2)");rep(s,"YY","(2*wx*wy)");rep(s,"RR","(wx^2+wy^2)");return s;}
static void init(const I&p,const I&B,const I&S,V&x,Mx&D){
 I one(1.),two(2.);I A=sqrt(one-(two*p-one)*B*B),M=one+A,gy=sqrt(one/(B*B)-p*p);
 x=V(N);x.clear();x[0]=one;x[4]=-M;x[5]=p-one/M;x[6]=gy;x[10]=A;x[11]=B;x[12]=S;
 D=Mx(N,3);D.clear();I Ap=-B*B/A,AB=-(two*p-one)*B/A;
 D(5,1)=-Ap;D(5,2)=-AB;D(6,1)=one+Ap/(M*M);D(6,2)=AB/(M*M);D(7,1)=-p/gy;D(7,2)=-one/(B*B*B*gy);D(11,1)=Ap;D(11,2)=AB;D(12,2)=one;D(13,3)=one;}
static double d(const R&x){return toDouble(x);}
static bool pos(const I&x){return x.leftBound()>R(0.);} static bool nz(const I&x){return pos(x)||x.rightBound()<R(0.);}
struct{double w=1e300,u=1e300,v=1e300;long pieces=0,byspin=0;bool ok=true;}sep;
template<class C>static void audit(const C&c,const R&a,const R&b,int depth){
 V x=c(I(a,b));I X=power(x[0],2)-power(x[1],2),Y=I(2.)*x[0]*x[1],M=I(1.)+x[10];
 I r=power(x[0],2)+power(x[1],2),u=power(x[5]+X/M,2)+power(x[6]+Y/M,2),v=power(x[5]-x[10]*X/M,2)+power(x[6]-x[10]*Y/M,2);
 if((pos(r)||nz(x[9]))&&pos(u)&&pos(v)){sep.pieces++;if(pos(r))sep.w=std::min(sep.w,d(r.leftBound()));else sep.byspin++;sep.u=std::min(sep.u,d(u.leftBound()));sep.v=std::min(sep.v,d(v.leftBound()));return;}
 if(!depth){sep.ok=false;return;}R m=(a+b)/R(2.);if(!(a<m&&m<b)){sep.ok=false;return;}audit(c,a,m,depth-1);audit(c,m,b,depth-1);}
// residual zero <=> w.z=0, ell=2 w x z=0, G.P=0 <=> z=0 and (zero angular momentum) P=0, given w,G nonzero
static V F(const V&x){V f(3);f[0]=x[0]*x[2]+x[1]*x[3];f[1]=x[9];f[2]=x[5]*x[7]+x[6]*x[8];return f;}
static Mx DF(const V&x,const Mx&W){Mx J(3,3);for(int j=1;j<=3;j++){J(1,j)=W(1,j)*x[2]+x[0]*W(3,j)+W(2,j)*x[3]+x[1]*W(4,j);J(2,j)=W(10,j);J(3,j)=W(6,j)*x[7]+x[5]*W(8,j)+W(7,j)*x[8]+x[6]*W(9,j);}return J;}
static Mx inv(const Mx&J){Mx m(3,3),c(3,3);for(int i=1;i<=3;i++)for(int j=1;j<=3;j++)m(i,j)=I(J(i,j).mid().leftBound());
 // adjugate formula, then collapse to points: C may be any point matrix
 I D=m(1,1)*(m(2,2)*m(3,3)-m(2,3)*m(3,2))-m(1,2)*(m(2,1)*m(3,3)-m(2,3)*m(3,1))+m(1,3)*(m(2,1)*m(3,2)-m(2,2)*m(3,1));
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){int a=(j+1)%3,b=(j+2)%3,e=(i+1)%3,f=(i+2)%3;I q=(m(a+1,e+1)*m(b+1,f+1)-m(a+1,f+1)*m(b+1,e+1))/D;c(i+1,j+1)=I(q.mid().leftBound());}return c;}
static void step(MpIOdeSolver&s,double tol){s.setAbsoluteTolerance(tol);s.setRelativeTolerance(tol);}
static V runC1(const V&x0,const Mx&D,double tol,int ord,bool aud,Mx&W,long&steps){
 MpIMap f(field());MpIOdeSolver s(f,ord);step(s,tol);MpITimeMap t(s);t.stopAfterStep(true);MpC1Rect2Set set(x0);steps=0;auto T0=std::chrono::steady_clock::now();
 bool endok=false;do{I tprev=set.getCurrentTime();t(I(1.),set);
  // the step that ends the run must contain the whole remaining time 1-tprev
  {I q=I(1.)-tprev,H=I(s.getStep()),T=set.getCurrentTime();endok=H.leftBound()<=q.leftBound()&&q.rightBound()<=H.rightBound()&&T.leftBound()<=R(1.)&&R(1.)<=T.rightBound();}if(aud){const auto&c=s.getCurve();// exact multiprecision endpoints: consecutive pieces share endpoints and the last is the end of the step
   R H=I(c.getRightDomain()).rightBound();if(H<I(s.getStep()).rightBound()||I(c.getLeftDomain()).leftBound()>R(0.))sep.ok=false;
   R lo(0.);for(int k=0;k<8;k++){R hi=k==7?H:H*R((k+1)/8.);audit(c,lo,hi,16);lo=hi;}}
  if(++steps%50==0){std::cerr<<steps<<" s="<<d(set.getCurrentTime().leftBound())<<" sec "<<std::chrono::duration<double>(std::chrono::steady_clock::now()-T0).count()<<endl;}
 }while(!t.completed());
 if(!endok)throw std::runtime_error("final step does not end at time 1");
 W=Mx(set)*D;return V(set);}
int main(int c,char**a){
 try{string mode=a[1];int bits=atoi(a[5]);double tol=atof(a[6]);int ord=atoi(a[7]);MpFloat::setDefaultPrecision(bits);cout.precision(28);
 cout<<"ARGS";for(int i=1;i<c;i++)cout<<' '<<a[i];cout<<"\nSOURCE_SHA256 "<<SRC_SHA<<" CAPD 731079217a9254ea2948d742df2b170895effe7f"<<endl;
 V p0(3),P(3);for(int i=0;i<3;i++)p0[i]=I(string(a[2+i]),string(a[2+i]));P=p0;
 V x;Mx D,W;long n;
 if(mode=="center"){init(p0[0],p0[1],p0[2],x,D);V y=runC1(x,D,tol,ord,false,W,n);V f=F(y);Mx J=DF(y,W),C=inv(J);V q=p0-C*f;
  cout<<"steps "<<n<<" F="<<f<<"\nJ="<<J<<"\nCENTER";for(int i=0;i<3;i++)cout<<" "<<q[i].mid().leftBound();cout<<"\nwidth";for(int i=0;i<3;i++)cout<<" "<<d(q[i].rightBound()-q[i].leftBound());cout<<endl;return 0;}
 for(int i=0;i<3;i++){double r=atof(a[8+i]);P[i]=p0[i]+I(-r,r);}
 init(p0[0],p0[1],p0[2],x,D);MpIMap f0(field());MpIOdeSolver s0(f0,ord);step(s0,tol);MpITimeMap t0(s0);MpC0Rect2Set z(x);V y0=t0(I(1.),z),F0=F(y0);
 init(P[0],P[1],P[2],x,D);V y=runC1(x,D,tol,ord,true,W,n);Mx J=DF(y,W),C=inv(J),E=Mx::Identity(3)-C*J;V dP=P-p0;V dK=-(C*F0)+E*dP;V K=p0+dK;
 bool in=true;for(int i=0;i<3;i++)in=in&&K[i].leftBound()>P[i].leftBound()&&K[i].rightBound()<P[i].rightBound();
 cout<<"F(center)="<<F0<<"\nJ="<<J<<"\nsteps="<<n<<" pieces="<<sep.pieces<<" by_spin="<<sep.byspin<<" noncollision="<<sep.ok<<" end_time_checked=1 min r31=|w|^2>="<<sep.w<<" min r12^2>="<<sep.u<<" min r23^2>="<<sep.v<<"\nP="<<P<<"\nK="<<K<<"\nK-p0="<<dK<<endl;
 I A=sqrt(I(1.)-(I(2.)*K[0]-I(1.))*power(K[1],2)),cosg=(I(1.)-K[0])*K[1]/A,def=I(2.)*(I(1.)-K[0])*power(K[1],2),iso=K[0]-I(.5);
 I g2=power(y[5],2)+power(y[6],2),w2=power(y[0],2)+power(y[1],2);
 cout<<"A="<<A<<"\nB="<<K[1]<<"\ncos(angle3)="<<cosg<<"\nA^2+B^2-1="<<def<<"\n|G_end|^2="<<g2<<" |w_end|^2="<<w2<<endl;
 bool ok=in&&sep.ok&&pos(g2)&&pos(w2)&&nz(def)&&nz(iso)&&nz(A-K[1])&&nz(I(1.)-K[1]);
 cout<<(ok?"PASS":"FAIL")<<" krawczyk_inclusion="<<in<<" side="<<(pos(def)?"ACUTE":nz(def)?"OBTUSE":"UNDECIDED")<<" nonisosceles="<<nz(iso)<<endl;return ok?0:2;
 }catch(std::exception&e){cout<<"FAIL exception "<<e.what()<<endl;return 3;}}
