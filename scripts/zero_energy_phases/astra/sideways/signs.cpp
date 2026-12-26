#define EXAMPLES
#include "one.cpp"
// count zeros from uniform signs of v on all steps where z can vanish
bool verify(Set s,int end,int n,int sign,B& box){
 int j=0,k=16;
 while(s.pos<end){
  k=min({k*2,32,end-s.pos});Set a=s;B t;
  for(;;k/=2){
   if(!k)return false;
   s=a;if(!s.step(s.pos,k,t))continue;
   if(t[0].l<=0&&t[0].h>=0){
    if(t[1].l<=0&&t[1].h>=0)continue;
    int val=t[1].l>0?1:-1;
    if(j==0&&val==1)j++;
    else if(j&&val!=(j%2?1:-1))j++;
    else if(!j)return false;
   }
   break;
  }
  s.pos+=k;
 }
 box=s.box();
 return j==n&&(n%2?box[0].l>0:box[0].h<0)&&(sign*box[3]).l>0;
}
B hullB(B a,B b){for(int i=0;i<4;i++)a[i]=hull(a[i],b[i]);return a;}
B certify(int i,double a,double b,int k,int n,int sign){
 B y;if(verify(initial(i,a,b),k*grid,n,sign,y))return y;
 if(b-a<1e-6){printf("failed %d %g %g\n",i,a,b);exit(1);}
 double m=(a+b)/2;return hullB(certify(i,a,m,k,n,sign),certify(i,m,b,k,n,sign));
}
void testCase(int i,int j,int k,int n,int sign){
 printf("alpha [%d,%d]/256, k=%d n=%d\n",i,j,k,n);
 B x,y;assert(verify(Set(cart(point(i))),k*grid,n,sign,x));
 assert(verify(Set(cart(point(j))),k*grid,n,sign,y));
 show(x);show(y);assert((x[1]*y[1]).h<0);
 for(int t=i;t<j;t++)show(certify(t,0,1,k,n,sign));
}
int main(){testCase(50,51,1,1,1);testCase(24,25,2,1,-1);testCase(103,104,1,2,1);}
