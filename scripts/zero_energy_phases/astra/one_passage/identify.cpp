#define PANEL
#include "cover.cpp"
int main(){
 coefficients();tol=1e-15;
 I c(-2.18639650,-2.18639604);Frame f(init(c,0,false),B{},false);
 double t=0;bool past=false;double lo=1,hi=0;
 for(int i=0;i<2600;i++){
   B w;double h=1./1024;
   assert(step(f,-1,0,t,h,w));t+=h;
   assert(w[1].a>0);
   if(w[0].b>.29616290&&w[0].a<.29616292){lo=min(lo,w[2].a);hi=max(hi,w[2].b);}
   if(f.box()[0].a>.29616292){past=true;break;}
 }
 printf("at first x=.2961629096 y in [%.10g,%.10g]\n",lo,hi);assert(past&&lo>.51&&hi<.58);
 assert(convert(f,1,1));
 double top=1,bot=1;
 for(int i=0;i<2600;i++){
  B w;double h=1./1024;
  assert(step(f,-1,1,t,h,w));t+=h;
  auto b=f.box();
  top=min(top,(sqx(b[0])+sqx(b[2])).b);
  bot=min(bot,(sqx(w[0])+sqx(w[2])).a);
  if(i>500&&(sqx(b[0])+sqx(b[2])).a>.3)break;
 }
 printf("minimum distance on close arc in [%.10g,%.10g]\n",bot,top);
 assert(bot>.009&&top<.011);
}
