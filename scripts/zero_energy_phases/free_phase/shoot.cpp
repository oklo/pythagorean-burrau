#define SOLVE
#include "full.cpp"
const int back=24;
struct Sample{
 double n;
 D phase[7];
 State values[7];
 int size=0;
 State start(D alpha){
  if(!size || !isfinite(hi(alpha)))abort();
  State y={};
  for(int j=0;j<size;j++){
   D t=1;
   for(int k=0;k<size;k++)if(j!=k)t=t*(alpha-phase[k])/(phase[j]-phase[k]);
   for(int k=0;k<9;k++)y[k]=y[k]+t*values[j][k];
  }
  return y;
 }
 void add(D alpha){
  phase[size]=alpha;values[size++]=approach(n,alpha,back);
 }
 Result run(D alpha,int trace=0,bool exact=false){
  Mass m(n,alpha);
  State y=exact?approach(n,alpha):start(alpha);
  if(!exact){
   D left=back*m.period;
   Series t;
   while(hi(left)>0){
    t.calc(y,m);D h=t.step(tol);if(hi(h)>=hi(left))h=left;
    y=t.eval(h);left=left-h;
   }
  }
  return follow(y,m,trace);
 }
};
D energy(State z,Mass m){
 D x=z[0]*z[0]-z[1]*z[1],y=2*z[0]*z[1];
 auto dist=[&](D c){
  D X=z[4]+c*x,Y=z[5]+c*y;
  return sqrt(X*X+Y*Y);
 };
 return z[8]+m.kappa*((z[6]*z[6]+z[7]*z[7])/2-m.N*(m.c3/dist(m.c1)+m.c1/dist(-m.c3)));
}
void report(double n,D alpha,Result a){
 Mass m(n,alpha);State z=a.z;assert(!a.code);
 D f=sqrt(Y(m.rest())*Y(m.rest())*Y(m.rest())*m.M/m.N)/2;
 D e=energy(z,m)-energy(m.rest(),m);
 D constraint=2*(z[2]*z[2]+z[3]*z[3])-m.M-z[8]*sep(z);
 D ang=2*(z[0]*z[3]-z[1]*z[2])+m.kappa*H(z);
 printf("final %.9f %.17g %+.17g %.17g %+.17g %.12g %.12g %.12g %.12g %.12g %.12g %.12g %.14g %.3g %.3g %.3g %.3g %.3g %.3g %d %d %.4g %d\n",
 n,hi(alpha),lo(alpha),hi(m.b),lo(m.b),a.ys,a.u,a.floor,a.Hmin/a.u,hi(sep(z)),-hi(shape(z,0)),hi(shape(z,1)),hi(H(z)),hi(rad(z)),hi(out(z)),hi(f-n-alpha),hi(e),hi(constraint),hi(ang),a.dips,peris,minH,steps);
 fflush(stdout);
}
int main(int argc,char** argv){
 double n=atof(argv[1]);
 if(argc>2)tol=atof(argv[2]);
 Sample s{n};
 printf("order %d tol %.1e\n",K,tol);
 if(argc>4){
  dense=true;D alpha=D(atof(argv[3]))+D(atof(argv[4]));Result a=s.run(alpha,0,true);
  report(n,alpha,a);return 0;
 }
 D mid=.4528-.4*hi(Mass(n,.45).b);
 s.add(mid-.001);s.add(mid);s.add(mid+.001);
 D l=.39,r=.49,h=0,d=0;
 for(int k=0;k<2;k++){
  for(int i=0;i<100;i++){
   D t=(l+r)/2;
   Result a=s.run(t);
   if(!a.code && fabs(hi(out(a.z)))<1e-5){
    D v=out(a.z);
    D w=(r-l)*.001;
    Result u=s.run(t+w),b=s.run(t-w);
    if(u.code||b.code)continue;
    d=(out(u.z)-out(b.z))/(2*w);
    for(int j=0;j<5;j++){
     t=t-v/d;a=s.run(t);assert(!a.code);v=out(a.z);
    }
    h=t;show(n,t,a);fflush(stdout);break;
   }
   if(a.code?a.code<0:hi(out(a.z))<0)l=t;else r=t;
  }
  assert(hi(h)>.4&&hi(d)>0);
  if(k==0){s.add(h);l=h-1e-8;r=h+1e-8;}
 }
 dense=true;for(int i=0;i<5;i++){
  Result a=s.run(h,0,true);show(n,h,a);assert(!a.code);
  if(fabs(hi(out(a.z)))<1e-10||i==4){report(n,h,a);break;}
  h=h-out(a.z)/d;
 }
}
