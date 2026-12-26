#define LIB
#include "proof.cpp"
// the trial v is in the sqrt(initial r) units
bool test(I q,int sign){
 I vel=2.67;
 B y={0,vel,0,0};
 for(int j=0;j<200;j++){
  I t=j*0.03125,h=.03125;
  // C solves C''=-q C, C(0)=1, C'(0)=-sign sqrt(1-q)
  I a=1,b=t,c=1,s=t;
  for(int i=2;i<=48;i+=2){
   a=-a*q*t*t/((i-1)*i);b=-b*q*t*t/(i*(i+1));c=c+a;s=s+b;
  }
  s=s+pm(1.e-19);c=c+pm(1.e-19);
  I delta=-sign*rt(1-q);
  I U=c+delta*s, V=-q*s+delta*c;
  I U1=U+pm(h),V1=V+pm(h); // |V|<=1
  Rdata d={sq(U),2*U*V},f={sq(U1),2*U1*V1};
  if(sign>0&&V1.h>=0)return false;
  B e;
  if(!basic(y,h,d,f,2,.001,q,&e))return false;
  if(sign<0){
   if(e[1].l<=0)return false;
   if((y[0]*sq(y[1])).l>4)return true;
  }else{
   if(e[1].l<=0&&e[0].l<=0)return false;
   if(y[1].h<0)return true;
  }
 }
 return false;
}
int cnt[2];
void cover(double x,double y,int sign){
 I q(x,y);
 if(test(q,sign)){cnt[sign>0]++;return;}
 if(y-x<1.e-7){show(q);printf("failed %d\n",sign);exit(1);}
 cover(x,q.m(),sign);cover(q.m(),y,sign);
}
int main(){for(int s:{-1,1}){cover(0,0.65625,s);printf("sign %d ok %d\n",s,cnt[s>0]);}}
