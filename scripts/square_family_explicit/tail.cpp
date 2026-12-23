// All m in [m1,m2] (m2=0: infinity) with 4m^3-m = j mod 8: escape of the triple (4m^4-1,4m^2,4m^4+1).
// usage: tail j m1 m2 K nS [order [tol]]; nS=0 chooses pieces of width DS (environment, default 7e-4); VB=1 prints each piece
#include "common.h"
static I sym(double e){return I(-e,e);}
static double Up(const I&x){return x.rightBound();}
int main(int c,char**a){int j=atoi(a[1]);double m1=atof(a[2]),m2=atof(a[3]),Kd=atof(a[4]);int nS=atoi(a[5]);bool vb=getenv("VB");int ORD=c>6?atoi(a[6]):12;double TOL=c>7?atof(a[7]):1e-10;cout.precision(10);cout<<"args";for(int i=1;i<c;i++)cout<<" "<<a[i];cout<<" DS="<<(getenv("DS")?getenv("DS"):"7e-4")<<" capd=731079217a"<<endl;
 I one(1.),two(2.),K(Kd),pi=I::pi();
 I xh=one/power(I(m1),2),xl=m2>0?one/power(I(m2),2):I(0.);I x(L(xl),Rr(xh));double x0=Rr(xh);
 I x2=power(x,2),b=I(4.)*x/(I(4.)+x2),A=(I(4.)-x2)/(I(4.)+x2),M=I(8.)/(I(4.)+x2),N=(I(8.)+I(4.)*x)/(I(4.)+x2);
 if(L(b)<0)b=I(0.,Rr(b));double B=Rr(b);I iY0=I(8.)*x/((I(4.)-x2)*sqrt(I(4.)+x2));if(L(iY0)<0)iY0=I(0.,Rr(iY0)); // 1/Y0
 I kap=K*iY0;if(!(Rr(kap)<.8)){cout<<"FAIL K too large"<<endl;return 2;}
 I w0=sqrt(M/two),aa=A/power(M,2),r2N=sqrt(two*N);double Bk=B; // B*log(1/kappa) is increasing in B for kappa<1/e
 I xs(x0),lkB; // bound of B*log(Y0/K)
 {I bb=I(4.)*xs/(I(4.)+power(xs,2)),iy=I(8.)*xs/((I(4.)-power(xs,2))*sqrt(I(4.)+power(xs,2))),kk=K*iy; if(!(Rr(kk)<.36)){cout<<"FAIL kappa>1/e"<<endl;return 2;} lkB=I(Bk)*log(one/kk)*I(1.001);} // 1.001 covers b/(iY0) varying by O(x^2); checked below
 if(!(x0*x0<1e-3)){cout<<"FAIL m1 too small"<<endl;return 2;}
 // bootstrap: guess then verify
 double E=5*B/std::pow(Kd,1.5),Psi=B,del=20*B,lam=1.01;bool ok=false;I al,be,ga,alh,beh,Ce,Cf,extra;
 for(int it=0;it<80;it++){ // once verified, retighten: every accepted (E,del,Psi,lam) is itself a verified strict bound
I Ei(E),rho=power(one+Ei,2),T=two*Ei*sqrt(rho)+rho*I(Psi),la(lam),de(del);
  I q=rho/(M*K);I er=power(I(B),2)*power(rho,3)/(power(M,2)*K)+I(5.)*power(rho/M,4)/(power(K,2)*power(one-q,2));
  al=I(1.5)*aa*power(rho,2)+er;be=I(4.5)*aa*power(T,2)+er;ga=I(3.)*aa*rho*T+er;
  extra=I(16.)/I(3.)*N*power(ga*la,2)/power(K,2);alh=al+extra;beh=be+extra;
  I w2=aa*power(rho,2)/two+I(1.5)*aa*power(T,2)+er;double mx=std::max(Up(al/I(3.)),Up(w2));
  Ce=power(M,2)/A*(I(2.*1.0000001)*I(mx)+I(32.)/I(9.)*power(ga*la,2)/power(K,2));
  I Gh=sqrt(power(rho,2)+I(3.)*power(T,2))+I(3.)*power(I(B)*rho/M,2)/K+I(8.)*power(rho/M,3)/(power(K,2)*power(one-q,2));
  Cf=sqrt(rho)*(Ce+rho*Gh)/two;I k15=one/(K*sqrt(K));
  I I3=k15*(two*kap+two/I(3.))/r2N; // integral of Y^-3 dY/v0 from Y=K
  I cc=one/w0+I(4.)*de;I pre=Cf/w0;
  double E2=Up(I(B)*pre*(two*la*I3+cc/power(K,3)));
  I intI3=la/(two*N)*(I(B)*I(4.)/I(3.)+two/I(3.)*lkB); // B * integral of I3 dtheta
  I intE=pre*(two*la*intI3+cc*la*I(B)*I3);
  double de2=Up((two+Ei)*(two*intE+cc*Ei));
  double Ps2=Up(I(B)/M+two/I(3.)*ga*la*la/power(K,2));
  I sg=alh/power(K,2);if(!(Up(sg)<.5)){cout<<"FAIL slow"<<endl;return 2;}double la2=Up(one/sqrt(one-sg));
  ok=E2<E&&de2<del&&Ps2<Psi&&la2<lam;if(ok&&it>=40)break;
  double sl=1.001;E=E2*sl;del=de2*sl;Psi=Ps2*sl;lam=1+(la2-1)*sl+1e-15;}
 if(!ok){cout<<"FAIL bootstrap"<<endl;return 2;}
 // side conditions used in the proof: be<=al, 3T^2<=rho^2, q<1, kappa<.024
 {I rh=power(one+I(E),2),T=two*I(E)*sqrt(rh)+rh*I(Psi);if(!(Up(be)<=L(al)&&Up(I(3.)*power(T,2))<=1&&Up(rh/(M*K))<.1&&(m1<26||Rr(kap)<.024))){cout<<"FAIL side condition"<<endl;return 2;}}
 // state at Y=K
 I ga_=ga,la(lam),g=sqrt((one-kap)/K);I s0=sqrt(iY0);
 // Mean-value form: r^2 -> 5/8 plus an exact derivative. x1 = Y1/Y0 splits the leg; above Y1 only 0<=r^2<=rho^2 is used.
 I x1=I(9.)/I(10.);I rho=power(one+I(E),2),mu=sqrt(one+beh/power(K,2)),G0=I(.2189)/(two*w0),cc=one/w0+I(4.)*I(del),eps=two*I(E)+power(I(E),2),el=I(3.)*power(rho,2)+I(5.)/I(8.);
 auto f3=[&](I w){return I(3.)*atan(w)+w/(one+power(w,2));};
 I kmax(Rr(kap));I wl=sqrt((one-kmax)/kmax);I brK=two*g+s0*I(L(f3(wl)),Up(I(1.5)*pi)); // integral over [K,Y0] of (Y^-2+Y^-1/Y0+Y0^-2)/v0, times sqrt(2N)
 I w1=sqrt((one-x1)/x1);I brT=s0*(two*w1+f3(w1));I brM=brK-brT;
 auto p5=[&](I x){I z=one-x;return power(x,4)+I(4.)/I(3.)*z*power(x,3)+I(6.)/I(5.)*power(z,2)*power(x,2)+I(4.)/I(7.)*power(z,3)*x+power(z,4)/I(9.);};
 // J[h] = K^2 * integral_K^{Y1} Y^-3 h(Y/Y0) dY for increasing h, upper Riemann sum in tau=(K/Y)^2 at the largest kappa
 auto Jsum=[&](int kind){const int n=4000;double tot=0;I acc(0.);double kx=Rr(kmax);for(int i=0;i<n;i++){I tl=I((double)i)/I((double)n),tr=I(i+1.)/I((double)n);I x=i? I(kx)/sqrt(I(L(tl))):x1;if(!i||Up(x)>Up(x1))x=x1;I h=(kind?p5(I(Up(x))):one)/(one-I(Up(x)));acc=acc+h/I((double)n);}return I(Up(acc))/two;};
 // p5(x)/(1-x) is increasing: (1-x)^k factors combine as p5=2w-polynomial/(...)>0 increasing in x (checked in note)
 I Ja=Jsum(0),Jb=Jsum(1);
 I nu=one+al/power(K,2)+I(32.)/I(9.)*N*power(ga*la,2)/power(K,2)+I(8.)*power(mu,2);
 I k2=one/power(K,2),k4=power(k2,2),aN=aa*N;
 // time excess, |oscillating part|
 I osc=I(1.5)*aN*power(la,3)*( G0*mu*Ja*k2/(two*N) + G0*N*nu*la*two*Jb*k2/power(two*N,2) + el*eps*( mu*la/(I(3.)*N)*brM/r2N + cc*mu*Ja*k2/(two*N) ) )
      + power(la,3)*(be/I(6.)*brM+extra*g)/r2N;
 double oscU=Up(osc);
 I excess=I(5.)/I(32.)*aa*brM/r2N*I(L(one-two*beh/power(K,2)),Up(power(la,3)))+I(-oscU,oscU)+I(-Up((be/I(6.)*brT+extra*g)/r2N),Up((al/I(6.)*brT+extra*g)*power(la,3)/r2N));
 // energy at K
 I v0K=r2N*g;
 I Idd=N*nu*la*two*g*k4*I(Up(p5(I(0.,Rr(kap)))))/r2N;
 I oscH=I(1.5)*aN*(G0*mu*v0K*k4+G0*Idd+el*eps*(two*mu*la/I(3.)*k2/K+cc*mu*v0K*k4))+N*be/I(3.)*k2/K+extra*N*g*g*k2;
 I H2=-I(5.)/I(8.)*aN*(one-power(kap,3))*k2/K+two*sym(Up(oscH)); // 2(H-H0)
 // clock F-J/8 = m^3/2 (g-1+x/4), g=G^{3/4}(1+x/2)^{-1/2}
 I m3x2=sqrt(x); // m^3 x^2 = sqrt(x)
 I t=x2/I(4.);double tt=Up(t);
 I c1=I(3.)/I(32.)*I(L(one/(power(one+I(x0)/two,2)*sqrt(one+I(x0)/two))),1.); // (1+x/2)^{-1/2}=1-x/4+c1 x^2
 I c2=I(L(-(I(.75)*(one/I(4.)+I(tt)/I(4.))+power(I(tt)+power(I(tt),2),2)/(I(tt)*I(4.)))),L(-I(3.)/I(16.)*I(1.)));c2=I(L(c2),Rr(-I(3.)/I(16.))); // G^{3/4}=1+c2 x^2
 I dF=m3x2/two*(c1+c2*(one+I(-x0,0.)/I(4.)+c1*x2));
 I fall=K*sqrt(K)*(two/I(3.)+kap/I(5.)+I(3.)/I(28.)*power(kap,2)*I(1.,Up(one/(power(one-kap,2)*sqrt(one-kap)))))/r2N;
 I n4=sqrt(I(8.)*M);
 I Lam=two*pi*(I((double)j)/I(8.)+dF)-n4*fall+n4*(excess+sym(del));
 I ecc=I(B)*Ce/power(K,3);
 I vr=sqrt(power(v0K,2)+H2-I(0.,Up(extra*two*N*g*g*k2)));
 // direction of Z: Z=|Z|(sin psi,cos psi), psi=-atan(b/M)+(drift), |drift|<=dps
 double dps=Up(two/I(3.)*ga*la*la/power(K,2));I psi=-atan(b/M)+sym(dps),sp=sin(psi),cp=cos(psi);
 I vt=N*ga*la*(two*kap+two/I(3.))/(r2N*sqrt(K)*K*K);
 cout<<"j="<<j<<" m1="<<m1<<" m2="<<m2<<" K="<<Kd<<" B<="<<B<<" E="<<E<<" delta="<<del<<" Psi="<<Psi<<" excess="<<excess<<" osc="<<oscU<<" vr="<<vr<<" dF="<<dF<<" phase="<<Lam<<" width="<<Rr(Lam)-L(Lam)<<endl;
 // Linear dependence of (X,Vx,Vy) on b is carried exactly; residuals are enclosed on 400 subintervals of x.
 double bl=L(b),bh=Rr(b),bm=.5*(bl+bh);I res[3];double sl[3]={0,0,0};
 {auto at=[&](I xx,I*o){I z=power(xx,2);if(L(z)<0)z=I(0.,Rr(z));I bb=I(4.)*xx/(I(4.)+z),MM_=I(8.)/(I(4.)+z),NN=MM_+bb,iy=I(8.)*xx/((I(4.)-z)*sqrt(I(4.)+z)),kk=K*iy;I AA_=(I(4.)-z)/(I(4.)+z);
   I h2=-I(5.)/I(8.)*AA_/power(MM_,2)*NN*(one-power(kk,3))*k2/K+two*sym(Up(oscH));
   I vv=sqrt(two*NN*(one-kk)/K+h2-I(0.,Up(extra*two*N*g*g*k2)));I ps=-atan(bb/MM_)+sym(dps),s_=sin(ps),c_=cos(ps),tv=sym(Up(vt));
   o[0]=K*s_;o[1]=-vv*s_+tv*c_;o[2]=-vv*c_-tv*s_;o[3]=bb;};
  double XL=L(x),XH=Rr(x);const int nb=XH>XL?400:1;I o1[4],o2[4];at(I(XL),o1);at(I(XH),o2);
  if(bh>bl)for(int k=0;k<3;k++)sl[k]=(o2[k].mid().leftBound()-o1[k].mid().leftBound())/(bh-bl);
  std::vector<double> xe(nb+1);for(int i=0;i<=nb;i++)xe[i]=i==0?XL:i==nb?XH:XL+(XH-XL)*i/nb;
  for(int i=0;i<nb;i++){double p=xe[i],q=xe[i+1];I o[4];at(I(p,q),o);for(int k=0;k<3;k++){I t=o[k]-I(sl[k])*(o[3]-I(bm));if(i==0)res[k]=t;else res[k]=intervalHull(res[k],t);}}}
 // S range with S+sin S covering Lam (monotone)
 auto h=[](double s){I S(s);return S+sin(S);};
 double lo=L(Lam),hi=Rr(Lam);for(int i=0;i<200;i++)lo-=.5*std::max(-.5,std::min(.5,(Rr(h(lo))-L(Lam))))+1e-13;for(int i=0;i<200;i++)hi+=.5*std::max(-.5,std::min(.5,Rr(Lam)-L(h(hi))))+1e-13;
 for(int i=0;i<1000&&!(Rr(h(lo))<=L(Lam));i++)lo-=1e-4;for(int i=0;i<1000&&!(L(h(hi))>=Rr(Lam));i++)hi+=1e-4;
 if(!(Rr(h(lo))<=L(Lam)&&L(h(hi))>=Rr(Lam))){cout<<"FAIL phase inversion"<<endl;return 2;}
 if(nS<=0)nS=std::max(8,(int)std::ceil((hi-lo)/atof(getenv("DS")?getenv("DS"):"7e-4")));
 IMap f=mkfield(A);double worst=1e300,md=1e300;long steps=0;int bad=0;
 std::vector<double> ed(nS+1);for(int i=0;i<=nS;i++)ed[i]=i==0?lo:i==nS?hi:lo+(hi-lo)*i/nS; // shared endpoints
 for(int i=0;i<nS;i++){double s1=ed[i],s2=ed[i+1];double sm=.5*(s1+s2),sr=2*std::max(Up(I(s2)-I(sm)),Up(I(sm)-I(s1)))*1.0000001;
  I hs=I(sm)/two;I D(-sr/4,sr/4);I dall=hs+D; // u=i cos(S/2), p=-i w0 sin(S/2)
  IVector c0(10),r(10);IMatrix C(10,10);C.setToIdentity();
  I cu=cos(hs),su=sin(hs);I q2=power(I(sr)/I(4.),2)/two;double qq=Up(q2);
  c0[1]=cu;c0[3]=-w0*su;c0[4]=-M;c0[6]=K;c0[8]=-vr;c0[9]=b;
  C[1][0]=-su;C[3][0]=-w0*cu;C[0][0]=I(0.);  // column 0: phase; the u-box goes to column 2
  C[2][0]=I(0.);C[2][1]=I(1.);C[1][1]=I(0.);C[0][2]=I(1.);C[2][2]=I(0.);
  // columns: 0 phase, 1 -> p_x, 2 -> u_x, 3 -> p_y, and u_y remainder handled through c0 below
  c0[1]=c0[1]+sym(Up(I(E)+I(qq)));r[0]=D;r[1]=sym(Up(w0*I(E)));r[2]=sym(E);r[3]=sym(Up(w0*I(E)+w0*I(qq)));
  c0[4]=c0[4]+sym(Up(ecc));c0[5]=res[0];c0[6]=K*cp;
  c0[7]=res[1];c0[8]=res[2];C[5][9]=I(sl[0]);C[7][9]=I(sl[1]);C[8][9]=I(sl[2]);
  IVector mid(10);for(int k=0;k<10;k++){mid[k]=I(k==9?bm:c0[k].mid().leftBound());I rr=c0[k]-mid[k];if(k==0||k==2)continue;if(k==1){continue;}if(k==3){r[3]=r[3]+rr;continue;}r[k]=r[k]+rr;}
  // u_y remainder: put it in a doubleton's second part by an extra box
  IVector box(10);box[1]=c0[1]-mid[1];
  C0Rect2Set set(mid,C,r,IMatrix::Identity(10),box);
  Out o=run(f,set,ORD,TOL,400,3.,false);steps+=o.n;
  if(!o.ok){bad++;cout<<"  piece "<<i<<" ["<<s1<<","<<s2<<"] FAIL why="<<o.why<<" steps="<<o.n<<" min_dist2="<<o.mind<<endl;if(!vb)break;}
  else{if(vb)cout<<"  piece "<<i<<" ok H="<<o.H<<" Z="<<o.z<<" d2="<<o.mind<<endl;worst=std::min(worst,o.H);md=std::min(md,o.mind);}}
 cout<<(bad?"FAIL":"PASS")<<" j="<<j<<" m in ["<<m1<<","<<(m2>0?std::to_string((long)m2):"inf")<<"] pieces="<<nS<<" least_delta="<<worst<<" min_dist2>="<<md<<" steps="<<steps<<endl;return bad?2:0;}
