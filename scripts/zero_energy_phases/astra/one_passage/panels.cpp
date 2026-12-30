#define PANEL
#include "cover.cpp"
#undef main
struct Cut{double a,b,c,l,r,end;int sign;};
Cut cuts[]={
 {-4.6,-4.5,-4.55855102,1.60e-7,1.40e-7,7,1},
 {-2.22,-2.15,-2.18639626,2.35e-7,2.15e-7,6.5,1},
 {-.19,-.15,-.162952397,1.13e-9,1.26e-9,7.5,-1},
 {.24,.28,.25898721712,2.24e-9,2.11e-9,6.5,1}
};
int np=0;
void panel(I c,int sign,int endpoint=0){
 auto z=run(c,0,true);
 auto [x,v,y,w,d]=z.b;
 auto [a,b,u,t,e]=z.der;
 I E=sqx(w+.5*y)+I(.95,above(.95))*sqx(y);
 I dx=-a*sign,dv=-b*sign;
 bool good=z.code=='T'&&z.margin>1.e-4&&abs(z.hj)>.1&&x.a> -1.2299&&x.b< -1.1701&&v.size()<.046&&E.b<.00399&&dx.a>100&&dv.a>1.5*dx.b&&
    (sqx(.5*u+t)+sqx(u)).b<sqx(.6*dx).a;
 if(!endpoint&&!good&&c.b-c.a>2e-13){
  panel({c.a,c.mid()},sign);
  panel({c.mid(),c.b},sign);
  return;
 }
 if(endpoint<0)good=good&&x.a> -1.18999&&v.a>0;
 if(endpoint>0)good=good&&x.b< -1.20501&&v.b<0;
 printf("interval %.17g %.17g end %d code %c margin %.9g H %.7g E %.7g ",c.a,c.b,endpoint,z.code,z.margin,z.hj,E.b);show(z.b);
 show(z.der);
 assert(good);np++;
}
int main(int argc,char**argv){
 setbuf(stdout,nullptr);
 coefficients();joinlevel=2;
 Cut k=cuts[atoi(argv[1])];
 I c(k.c-k.l,k.c+k.r);mark=k.end;
 printf("bracket %.17g %.17g\n",c.a,c.b);
 if(argc==2){
  tol=1e-15;
  panel(c.a,k.sign,-k.sign);
  panel(c.b,k.sign,k.sign);
  panel(c,k.sign);
  printf("panels %d steps %ld\n",np,steps);
 }else{
  cover(atoi(argv[2])?I(c.b,k.b):I(k.a,c.a),0,40);
  assert(!fails);
  printf("total %ld fail %ld dips %ld escape %ld loss %ld steps %ld\n",cells,fails,countc['d'],countc['e'],countc['l'],steps);
 }
}
