// Validated exclusion of zero-energy, zero-angular-momentum Lagrange->Lagrange
// connections on the triple-collision manifold of the tied Pythagorean masses
// (2u, 1-u^2, 1+u^2), for u in a closed interval.
// 1. Cone condition in the 4D reduced chart around the incoming Lagrange point
//    encloses the exit set of its unstable manifold: |xi_u|=eps, |xi_s|<=L eps.
// 2. Every point of that set is transported by the globally regularized (Heggie)
//    zero-energy flow until v>v_L on the whole enclosure. v is nondecreasing on the
//    collision manifold and equals v_L at every outgoing Lagrange point, so no
//    connection exists. Fail-closed: boxes are bisected, never skipped.
// Usage: lagconn U0 U1 EPS ORDER TOL MINW [thlo thhi in units of 2pi]
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <vector>
#include "capd/capdlib.h"
using namespace capd;
typedef interval Iv;
// forward dual numbers over intervals
template<int N> struct Du{Iv v;Iv d[N];Du(){v=Iv(0.);for(int i=0;i<N;i++)d[i]=Iv(0.);}Du(const Iv&x){v=x;for(int i=0;i<N;i++)d[i]=Iv(0.);}Du(double x){v=Iv(x);for(int i=0;i<N;i++)d[i]=Iv(0.);}};
#define T template<int N> 
T Du<N> operator+(const Du<N>&a,const Du<N>&b){Du<N> r;r.v=a.v+b.v;for(int i=0;i<N;i++)r.d[i]=a.d[i]+b.d[i];return r;}
T Du<N> operator-(const Du<N>&a,const Du<N>&b){Du<N> r;r.v=a.v-b.v;for(int i=0;i<N;i++)r.d[i]=a.d[i]-b.d[i];return r;}
T Du<N> operator*(const Du<N>&a,const Du<N>&b){Du<N> r;r.v=a.v*b.v;for(int i=0;i<N;i++)r.d[i]=a.d[i]*b.v+a.v*b.d[i];return r;}
T Du<N> operator/(const Du<N>&a,const Du<N>&b){Du<N> r;r.v=a.v/b.v;for(int i=0;i<N;i++)r.d[i]=(a.d[i]-r.v*b.d[i])/b.v;return r;}
T Du<N> operator*(double a,const Du<N>&b){return Du<N>(a)*b;}
T Du<N> operator+(double a,const Du<N>&b){return Du<N>(a)+b;}
T Du<N> operator-(double a,const Du<N>&b){return Du<N>(a)-b;}
T Du<N> operator-(const Du<N>&b){return Du<N>(0.)-b;}
T Du<N> Sq(const Du<N>&a){Du<N> r;r.v=sqr(a.v);for(int i=0;i<N;i++)r.d[i]=2.*a.v*a.d[i];return r;}
T Du<N> Sqrt(const Du<N>&a){if(!(a.v.leftBound()>0))throw std::runtime_error("sqrt");Du<N> r;r.v=sqrt(a.v);for(int i=0;i<N;i++)r.d[i]=a.d[i]/(2.*r.v);return r;}
struct J2{Iv v,g[5],h[5][5];J2(){z(Iv(0.));}J2(const Iv&x){z(x);}J2(double x){z(Iv(x));}void z(const Iv&x){v=x;for(int i=0;i<5;i++){g[i]=Iv(0.);for(int j=0;j<5;j++)h[i][j]=Iv(0.);}}};
#define F5 for(int i=0;i<5;i++)
#define F55 for(int i=0;i<5;i++)for(int j=0;j<5;j++)
static J2 operator+(const J2&a,const J2&b){J2 r;r.v=a.v+b.v;F5 r.g[i]=a.g[i]+b.g[i];F55 r.h[i][j]=a.h[i][j]+b.h[i][j];return r;}
static J2 operator-(const J2&a,const J2&b){J2 r;r.v=a.v-b.v;F5 r.g[i]=a.g[i]-b.g[i];F55 r.h[i][j]=a.h[i][j]-b.h[i][j];return r;}
static J2 operator*(const J2&a,const J2&b){J2 r;r.v=a.v*b.v;F5 r.g[i]=a.g[i]*b.v+a.v*b.g[i];F55 r.h[i][j]=a.h[i][j]*b.v+a.g[i]*b.g[j]+a.g[j]*b.g[i]+a.v*b.h[i][j];return r;}
static J2 cmp(const J2&a,const Iv&f0,const Iv&f1,const Iv&f2){J2 r;r.v=f0;F5 r.g[i]=f1*a.g[i];F55 r.h[i][j]=f1*a.h[i][j]+f2*a.g[i]*a.g[j];return r;}
static J2 operator/(const J2&a,const J2&b){if(b.v.contains(0.))throw std::runtime_error("div");Iv w=1./b.v;return a*cmp(b,w,-sqr(w),2.*w*sqr(w));}
static J2 operator*(double a,const J2&b){return J2(a)*b;}
static J2 operator+(double a,const J2&b){return J2(a)+b;}
static J2 operator-(double a,const J2&b){return J2(a)-b;}
static J2 operator-(const J2&b){return J2(0.)-b;}
static J2 Sq(const J2&a){return cmp(a,sqr(a.v),2.*a.v,Iv(2.));}
static J2 Sqrt(const J2&a){if(!(a.v.leftBound()>0))throw std::runtime_error("sqrt");Iv q=sqrt(a.v);return cmp(a,q,1./(2.*q),Iv(-1.)/(4.*q*a.v));}
template<class D> struct Cx{D x,y;Cx(){}Cx(const D&a,const D&b):x(a),y(b){}};
template<class D> Cx<D> operator+(const Cx<D>&a,const Cx<D>&b){return Cx<D>(a.x+b.x,a.y+b.y);}
template<class D> Cx<D> operator-(const Cx<D>&a,const Cx<D>&b){return Cx<D>(a.x-b.x,a.y-b.y);}
template<class D> Cx<D> operator*(const Cx<D>&a,const Cx<D>&b){return Cx<D>(a.x*b.x-a.y*b.y,a.x*b.y+a.y*b.x);}
template<class D> Cx<D> operator*(const D&a,const Cx<D>&b){return Cx<D>(a*b.x,a*b.y);}
template<class D> Cx<D> Cj(const Cx<D>&a){return Cx<D>(a.x,-a.y);}
template<class D> D N2(const Cx<D>&a){return Sq(a.x)+Sq(a.y);}
template<class D> struct Geo{D m[3];Cx<D> q[3],e[3];};
template<class D> Geo<D> geo(const D&u){Geo<D> g;D M=2.+2.*u;g.m[0]=(2.*u)/M;g.m[1]=(1.-u)/D(2.);g.m[2]=(1.+u*u)/M;
 D s3=D(sqrt(Iv(3.))/2.);Cx<D> p[3]={Cx<D>(D(0.),D(0.)),Cx<D>(D(1.),D(0.)),Cx<D>(D(.5),s3)};Cx<D> c(D(0.),D(0.));for(int i=0;i<3;i++)c=c+g.m[i]*p[i];
 D n(0.);for(int i=0;i<3;i++){p[i]=p[i]-c;n=n+g.m[i]*N2(p[i]);}n=D(1.)/Sqrt(n);for(int i=0;i<3;i++)g.q[i]=n*p[i];
 D k(0.);for(int i=0;i<3;i++){g.e[i]=(D(1.)/g.m[i])*Cj(g.q[(i+1)%3]-g.q[(i+2)%3]);k=k+g.m[i]*N2(g.e[i]);}k=D(1.)/Sqrt(k);for(int i=0;i<3;i++)g.e[i]=k*g.e[i];return g;}
// reduced field (zeta, omega) on the collision manifold, incoming branch v<0
template<class D> void red(const Geo<D>&g,const D X[4],D F[4]){Cx<D> z(X[0],X[1]),w(X[2],X[3]);D n=1.+N2(z);D rn=Sqrt(n);D S(0.);Cx<D> G(D(0.),D(0.));
 for(int i=0;i<3;i++){int j=(i+1)%3;Cx<D> b=g.e[j]-g.e[i],d=(g.q[j]-g.q[i])+z*b;D r2=N2(d),r=Sqrt(r2),mm=g.m[i]*g.m[j];S=S+mm/r;G=G+(mm/(r*r2))*(d*Cj(b));}
 D U=rn*S;Cx<D> gU=(S/rn)*z-rn*G;D v=-Sqrt(2.*U-N2(w)/Sq(n));Cx<D> wd=(D(2.)/n)*(Cj(z)*(w*w))-(0.5*v)*w+(n*n)*gU;F[0]=w.x;F[1]=w.y;F[2]=wd.x;F[3]=wd.y;}
// initial regularized state from (u, theta, s1, s2): 13 components
static double VV[4][4],VI[4][4],EPS,LC;
template<class D> void init(const D&u,const D&ct,const D&st,const D&s1,const D&s2,D Y[13]){Geo<D> g=geo(u);D xi[4]={D(EPS)*ct,D(EPS)*st,s1,s2},X[4];
 for(int i=0;i<4;i++){X[i]=D(0.);for(int k=0;k<4;k++)X[i]=X[i]+D(VV[i][k])*xi[k];}
 Cx<D> z(X[0],X[1]),w(X[2],X[3]);D n=1.+N2(z),rn=Sqrt(n);Cx<D> r[3],h[3];D S(0.);
 for(int i=0;i<3;i++){r[i]=(D(1.)/rn)*(g.q[i]+z*g.e[i]);h[i]=(D(1.)/(n*rn))*(w*(g.e[i]-Cj(z)*g.q[i]));}
 for(int i=0;i<3;i++){int j=(i+1)%3;S=S+g.m[i]*g.m[j]/Sqrt(N2(r[j]-r[i]));}
 D v=-Sqrt(2.*S-N2(w)/Sq(n));Cx<D> P[3];for(int i=0;i<3;i++)P[i]=g.m[i]*(v*r[i]+h[i]);
 for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;Cx<D> q=r[k]-r[j],p=(D(Iv(1.)/Iv(3.)))*(P[k]-P[j]);D a=Sqrt((Sqrt(N2(q))+q.x)/D(2.));Cx<D> Q(a,q.y/(2.*a));Cx<D> W=D(2.)*(Cj(Q)*p);Y[2*i]=Q.x;Y[2*i+1]=Q.y;Y[6+2*i]=W.x;Y[7+2*i]=W.y;}
 Y[12]=u;}
struct NC{autodiff::Node x,y;};
using autodiff::Node;
static NC mulc(const NC&a,const NC&b){return NC{a.x*b.x+a.y*b.y,a.y*b.x-a.x*b.y};} // a*conj(b)
static NC mul(const NC&a,const NC&b){return NC{a.x*b.x-a.y*b.y,a.x*b.y+a.y*b.x};}
void vf(Node,Node in[],int,Node out[],int,Node[],int){NC Q[3],W[3];for(int i=0;i<3;i++){Q[i]=NC{in[2*i],in[2*i+1]};W[i]=NC{in[6+2*i],in[7+2*i]};}Node u=in[12];
 Node o=1.+u;Node im[3]={o/(8.*u),0.25/(1.-u),o/(4.*(1.+sqr(u)))}; // 1/(8 m_i)
 Node m0=u/o,m1=0.5*(1.-u),m2=0.5*(1.+sqr(u))/o;Node mm[3]={m1*m2,m2*m0,m0*m1};
 Node n[3],a2[3];NC A[3];for(int i=0;i<3;i++)n[i]=sqr(Q[i].x)+sqr(Q[i].y);
 for(int i=0;i<3;i++){int j=(i+1)%3,k=(i+2)%3;NC a=mulc(W[j],Q[k]),b=mulc(W[k],Q[j]);A[i]=NC{a.x-b.x,a.y-b.y};a2[i]=sqr(A[i].x)+sqr(A[i].y);}
 Node g4=0.25*(Q[0].x*W[0].x+Q[0].y*W[0].y+Q[1].x*W[1].x+Q[1].y*W[1].y+Q[2].x*W[2].x+Q[2].y*W[2].y); // v/2: quotient by scale
 // gradients assembled per index: contributions from i (own), and from the two others
 for(int l=0;l<3;l++){int i1=(l+2)%3,i2=(l+1)%3; // i1: l=j (i1+1=l), k=i2 ; i2: l=k (i2+2=l), j=i1... 
  // term i1: j=l,k=(i1+2)%3=i2 ; term i2: k=l, j=(i2+1)%3=i1
  Node c1=2.*im[i1]*n[i1],c2=2.*im[i2]*n[i2];
  NC wa=mul(A[i1],Q[i2]),wb=mul(A[i2],Q[i1]); // HW[l]= c1*A[i1]*Q[k=i2] - c2*A[i2]*Q[j=i1]
  out[2*l]=c1*wa.x-c2*wb.x-g4*Q[l].x;out[2*l+1]=c1*wa.y-c2*wb.y-g4*Q[l].y;
  NC qa=mulc(W[i2],A[i1]),qb=mulc(W[i1],A[i2]); // HQ[l]= -c1*conj(A[i1])*W[k=i2] + c2*conj(A[i2])*W[j=i1]
  Node d=2.*im[l]*a2[l]-2.*(mm[i1]*n[i2]+mm[i2]*n[i1]); 
  out[6+2*l]=c1*qa.x-c2*qb.x-d*Q[l].x;out[7+2*l]=c1*qa.y-c2*qb.y-d*Q[l].y;}
 out[12]=0.*u;}
static Iv lamL(const Iv&u){Geo<Du<1>> g=geo(Du<1>(u));Iv S(0.);for(int i=0;i<3;i++){int j=(i+1)%3;S+=g.m[i].v*g.m[j].v/sqrt(N2(g.q[j]-g.q[i]).v);}return S;}
static double fr(){return 0;}
int inv4(double a[4][4],double b[4][4]){double m[4][8];for(int i=0;i<4;i++)for(int j=0;j<8;j++)m[i][j]=j<4?a[i][j]:(j-4==i);for(int c=0;c<4;c++){int p=c;for(int i=c;i<4;i++)if(fabs(m[i][c])>fabs(m[p][c]))p=i;for(int j=0;j<8;j++)std::swap(m[c][j],m[p][j]);double d=m[c][c];for(int j=0;j<8;j++)m[c][j]/=d;for(int i=0;i<4;i++)if(i!=c){double f=m[i][c];for(int j=0;j<8;j++)m[i][j]-=f*m[c][j];}}for(int i=0;i<4;i++)for(int j=0;j<4;j++)b[i][j]=m[i][j+4];return 0;}
static bool cone(const Iv&U){ // choose frame at midpoint, verify, set LC
 typedef Du<4> D;double um=U.mid().leftBound();D X[4],F[4];for(int i=0;i<4;i++){X[i]=D(0.);X[i].d[i]=Iv(1.);}red(geo(D(Iv(um))),X,F);
 double H[2][2];for(int i=0;i<2;i++)for(int j=0;j<2;j++)H[i][j]=F[2+i].d[j].mid().leftBound();double c=F[2].d[2].mid().leftBound(); // w'=c w+H z ; lam^2-c lam-mu=0
 double tr=H[0][0]+H[1][1],dt=H[0][0]*H[1][1]-H[0][1]*H[1][0],ds=sqrt(tr*tr/4-dt);double mu[2]={tr/2+ds,tr/2-ds};
 for(int k=0;k<2;k++){double x=H[0][1],y=mu[k]-H[0][0];double n=hypot(x,y);x/=n;y/=n;double s=sqrt(c*c/4+mu[k]);double lu=c/2+s,ls=c/2-s;double a=1/sqrt(1+lu*lu),b=1/sqrt(1+ls*ls);
  VV[0][k]=a*x;VV[1][k]=a*y;VV[2][k]=a*lu*x;VV[3][k]=a*lu*y;VV[0][2+k]=b*x;VV[1][2+k]=b*y;VV[2][2+k]=b*ls*x;VV[3][2+k]=b*ls*y;}
 // rigorous inverse; Df(X,u)=Df(0,um)+int D(Df).(X,u-um) (mean value, second derivatives over the box)
 IMatrix V(4,4);for(int i=0;i<4;i++)for(int j=0;j<4;j++)V[i][j]=Iv(VV[i][j]);IMatrix Vi=matrixAlgorithms::gaussInverseMatrix(V);
 Iv E(-EPS,EPS);J2 Z[4],G[4],uu(U);uu.g[4]=Iv(1.);Iv Y[5];for(int i=0;i<4;i++){Iv s(0.);for(int k=0;k<4;k++)s+=V[i][k]*E;Y[i]=s;Z[i]=J2(s);Z[i].g[i]=Iv(1.);}Y[4]=U-Iv(um);red(geo(uu),Z,G);
 IMatrix J(4,4);for(int i=0;i<4;i++)for(int j=0;j<4;j++){J[i][j]=F[i].d[j];for(int l=0;l<5;l++)J[i][j]+=G[i].h[j][l]*Y[l];}IMatrix M=Vi*J*V;
 auto mg=[](const Iv&x){return std::max(fabs(x.leftBound()),fabs(x.rightBound()));};
 double up=1+1e-12;double ouu=.5*(mg(M[0][1])+mg(M[1][0]))*up,oss=.5*(mg(M[2][3])+mg(M[3][2]))*up;
 double au=std::min(M[0][0].leftBound(),M[1][1].leftBound())-ouu*up-1e-14,as=std::max(M[2][2].rightBound(),M[3][3].rightBound())+oss*up+1e-14;double cus=0,csu=0;
 for(int i=0;i<2;i++)for(int j=2;j<4;j++){cus+=mg(M[i][j])*mg(M[i][j]);csu+=mg(M[j][i])*mg(M[j][i]);}cus=sqrt(cus)*up+1e-14;csu=sqrt(csu)*up+1e-14;
 LC=1.3*csu/(-as);for(int it=0;it<1;it++){Iv L(LC),Au(au),As(as),Cu(cus),Cs(csu);bool ok=(As+Cs/L).rightBound()<0&&(L*As+Cs-L*Au+L*L*Cu).rightBound()<0&&(Au-Cu*L).leftBound()>0&&LC<1;
  if(!ok){if(getenv("DBG"))std::cerr<<"cone fail au="<<au<<" as="<<as<<" cus="<<cus<<" csu="<<csu<<" L="<<LC<<"\n";}return ok;}return false;}
struct Box{double u0,u1,t0,t1;int dep;};
int main(int c,char**a){std::cout<<std::setprecision(17);double U0=atof(a[1]),U1=atof(a[2]);EPS=atof(a[3]);int ord=atoi(a[4]);double tol=atof(a[5]),minw=atof(a[6]);double T0=c>7?atof(a[7]):0,T1=c>8?atof(a[8]):1;
 double maxL=0;
 IMap f(vf,13,13,0);IOdeSolver solver(f,ord);solver.setAbsoluteTolerance(tol);solver.setRelativeTolerance(tol);
 std::vector<Box> st;int n0=16;for(int i=n0-1;i>=0;i--)st.push_back(Box{U0,U1,T0+(T1-T0)*i/n0,T0+(T1-T0)*(i+1)/n0,0});long pass=0,fail=0,tries=0;double steps=0,mindu=1,mindt=1;Iv pi2=2.*Iv::pi();
 while(!st.empty()){Box b=st.back();st.pop_back();tries++;bool ok=false;
  try{typedef Du<4> D;if(!cone(Iv(b.u0,b.u1)))throw std::runtime_error("cone");maxL=std::max(maxL,LC);double dl=LC*EPS*(1+1e-12);Iv B[4]={Iv(b.u0,b.u1),Iv(b.t0,b.t1),Iv(-dl,dl),Iv(-dl,dl)};D Ym[13],Yb[13];Iv m[4];
   for(int pass2=0;pass2<2;pass2++){D x[4];for(int i=0;i<4;i++){Iv md=B[i].mid();md=Iv(md.leftBound());m[i]=md;x[i]=D(pass2?B[i]:md);x[i].d[i]=Iv(1.);}
    D ct,sn;Iv th=x[1].v*pi2;ct.v=cos(th);sn.v=sin(th);ct.d[1]=-sn.v*pi2;sn.d[1]=ct.v*pi2;init(x[0],ct,sn,x[2],x[3],pass2?Yb:Ym);}
   IVector x0(13),r0(13),r(13);IMatrix C(13,13),Bm=IMatrix::Identity(13);
   for(int i=0;i<13;i++){x0[i]=Iv(Ym[i].v.mid().leftBound());r[i]=Ym[i].v-x0[i];for(int j=0;j<13;j++)C[i][j]=Iv(0.);
    for(int j=0;j<4;j++){Iv cm(Yb[i].d[j].mid().leftBound());C[i][j]=cm;r[i]+=(Yb[i].d[j]-cm)*(B[j]-m[j]);}}
   for(int j=0;j<13;j++)r0[j]=j<4?B[j]-m[j]:Iv(0.);
   C0TripletonSet s(x0,C,r0,Bm,r);Iv u(b.u0,b.u1);Iv vL=sqrt(2.*lamL(u));Geo<Du<1>> g=geo(Du<1>(u));
   for(int k=0;k<3000;k++){s.move(solver);steps++;IVector y(s);double wd=0;for(int i=0;i<12;i++)wd=std::max(wd,diam(y[i]).rightBound());if(getenv("DBG")&&(k%20==0||!(wd<.5)))std::cerr<<"k="<<k<<" L="<<LC<<" t="<<s.getCurrentTime().leftBound()<<" wd="<<wd<<" G/2="<<.5*(y[0]*y[6]+y[1]*y[7]+y[2]*y[8]+y[3]*y[9]+y[4]*y[10]+y[5]*y[11])<<std::endl;if(!(wd<.5))break;
    Iv I(0.),G(0.);for(int i=0;i<3;i++){Iv n=sqr(y[2*i])+sqr(y[2*i+1]);I+=g.m[(i+1)%3].v*g.m[(i+2)%3].v*sqr(n);G+=y[2*i]*y[6+2*i]+y[2*i+1]*y[7+2*i];}
    if(I.leftBound()>0&&G.leftBound()>0){Iv v=G/(2.*sqrt(sqrt(I)));if(v.leftBound()>vL.rightBound()){ok=true;break;}}}
  }catch(std::exception&e){ok=false;}
  if(getenv("DBG"))std::cerr<<"box "<<b.u1-b.u0<<" "<<b.t1-b.t0<<(ok?" OK":" no")<<std::endl;
  if(ok){pass++;mindu=std::min(mindu,b.u1-b.u0);mindt=std::min(mindt,b.t1-b.t0);}
  else{double du=b.u1-b.u0,dt=(b.t1-b.t0)*6.283;if(std::max(du,dt)<minw){fail++;std::cout<<"UNRESOLVED u="<<b.u0<<" "<<b.u1<<" th/2pi="<<b.t0<<" "<<b.t1<<"\n";if(fail>20){std::cout<<"FAIL too many\n";return 1;}continue;}
   Box p=b,q=b;p.dep=q.dep=b.dep+1;if(dt>4*du){p.t1=q.t0=.5*(b.t0+b.t1);}else{p.u1=q.u0=.5*(b.u0+b.u1);}st.push_back(q);st.push_back(p);}
 }
 std::cout<<(fail?"FAIL":"PASS_NO_LAGRANGE_CONNECTION")<<" u=["<<U0<<","<<U1<<"] th=["<<T0<<","<<T1<<"] boxes="<<pass<<" tries="<<tries<<" steps="<<steps<<" maxL="<<maxL<<" min_du="<<mindu<<" min_dth/2pi="<<mindt<<"\n";return fail!=0;}
