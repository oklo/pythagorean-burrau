#define MAIN
#include "center.cpp"
int cnt[8],leaves;
double worst=-1e10;
int test(Set s){
 for(int k=1;k<=3;k++){
  if(!s.go(k*grid))return 0;
  B y=s.box();I z=y[0],v=y[1],x=y[2],u=y[3];
  if(z.h<0||v.h<0)return k;
  if(z.l>2){
   I L=z*u-x*v;
   I bound=L+.76*(max(0.,x.h)/(sq(z)*rt(z)));
   if(bound.h<0){worst=max(worst,bound.h);return k+3;}
  }
  if(v.l<=0&&(u.l<=0&&u.h>=0))return 0;
 }
 return 0;
}
const int den=256;
map<int,B> table;
B point(int i){
 if(!table.count(i))table[i]=start((double)i/den);
 return table[i];
}
// z,v,rho,L convex
Set initial(int i,double a,double b){
 B y=point(i),l=point(i-1),r=point(i+1);
 B c,d;
 I t=(I(a)+b)/2,h=(I(b)-a)/2;
 for(int j=0;j<4;j++){
  I m=hull(y[j]-l[j],r[j]-y[j]);
  c[j]=y[j]+m*t;d[j]=m*h;
 }
 I z=c[0],v=c[1],p=c[2],L=c[3],Z=d[0],V=d[1],P=d[2],W=d[3];
 B center=cart(c);
 center[2]=center[2]+pm(Z*P);
 // second and higher terms of L/(-z)
 center[3]=center[3]+pm(V*P)+pm((W+L*Z/(-z))*Z/((-z)*(-z+pm(Z))));
 B slope={Z,V,-z*P-Z*p,-v*P-V*p+(W+L*Z/(-z))/(-z)};
 return Set(center,slope);
}
void cover(int i,double a,double b,int depth){
 Set s=initial(i,a,b);
 int k=test(s);
 if(k){cnt[k]++;leaves++;return;}
 if(depth>=16){
  printf("failed i %d %.10g %.10g\n",i,a,b);
  show(s.box());for(int j=1;j<=3;j++){if(!s.go(j*grid))break;show(s.box());}
  exit(1);
 }
 double m=(a+b)/2;cover(i,a,m,depth+1);cover(i,m,b,depth+1);
}
#ifndef EXAMPLES
int main(){
 Set s(cart(point(-20)));assert(s.go(0,1));show(s.box());assert(s.box()[0].l>0);
 int n=76,id=206;
 Set t(cart(point(n)));assert(t.go(id,1));show(t.box());show(binary(id).r);puts("");assert(t.box()[0].h<0&&binary(id).r.h<.65625);
 for(int i=-20;i<n;i++){
  cover(i,0,1,0);
  if(i%8==0){printf("through %d: %d\n",i,leaves);fflush(stdout);}
 }
 printf("passed %d, high upper %.9g\n",leaves,worst);for(int i=1;i<=6;i++)printf("%d %d\n",i,cnt[i]);
}
#endif
