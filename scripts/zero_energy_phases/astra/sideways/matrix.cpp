#define MAIN
#include "center.cpp"
int main(int argc,char** argv){
 int m=argc>1?atoi(argv[1]):256;
 double mid=-.0739096,h=1e-5;
 for(int i=0;i<6;i++){
  B y=start(mid,0,m);Set a(cart(y));assert(a.go(0,1));B b=a.box();
  printf("trial %.12g ",mid);show(b);
  if(!i)mid+=b[0].m()/4.81;
  else {
   if(i==1)h=.65*(b[0].h-b[0].l)/4.7;
   if(i==2)break;
  }
 }
 double l=mid-h,r=mid+h;
 for(double a:{l,r}){
  Set s(cart(start(a,0,m)));assert(s.go(0,1));B b=s.box();printf("edge %.12g ",a);show(b);assert(a==l?b[0].l>0:b[0].h<0);
 }
 B cols[2];
 for(int j:{0,1}){
  B a=start(l,j,m),b=start(r,j,m);
  for(int i=0;i<4;i++)a[i]=hull(a[i],b[i]);
  Set s(cart(a));assert(s.go(0,1));cols[j]=s.box();show(s.box());
 }
 I a=cols[0][2],b=cols[1][2],c=cols[0][3],d=cols[1][3];
 I x=a*d+b*c,y=2*b*d,z=2*a*c;
 printf("M ");show(x);show(y);show(z);puts("");
 assert(x.l>0&&x.h<.01&&y.l>2&&z.h<-.44);
 if(m==384)assert(x.l>.0068391&&x.h<.0070919&&y.l>2.243181&&y.h<2.243619&&z.l>-.445809&&z.h<-.445661);
}
