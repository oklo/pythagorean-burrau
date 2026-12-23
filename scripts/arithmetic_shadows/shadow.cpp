// Exact arithmetic mod p. State released from rest; delta = d/dt. All time derivatives at release are p-integral if p does not divide the sides.
// If the orbit lies on an algebraic curve (good reduction), delta^p is a multiple of delta: x^{(p+1)}(0) is parallel to x''(0) mod p.
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
typedef unsigned long long L; typedef std::vector<L> S;
static L p; static std::vector<S> C;
static L pw(L a,L e){L r=1;a%=p;for(;e;e>>=1,a=a*a%p)if(e&1)r=r*a%p;return r;}
static L inv(L a){return pw(a,p-2);}
static L conv(const S&a,const S&b,int k){L r=0;for(int i=0;i<=k;i++)r=(r+C[k][i]*(a[i]*b[k-i]%p))%p;return r;}
struct Body{L m;L x[2];};
// n bodies, side lengths supplied (they must be rational); returns derivatives of positions up to order K
static bool run(int n,const std::vector<Body>&B,const std::vector<std::vector<L>>&len,int K,std::vector<std::vector<S>>&X){
 X.assign(n,std::vector<S>(2,S(K+1,0)));for(int i=0;i<n;i++)for(int s=0;s<2;s++)X[i][s][0]=B[i].x[s]%p;
 std::vector<std::vector<S>> q(n,std::vector<S>(n)),r2=q;L i2=inv(2);
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){q[i][j]=S(K+1,0);r2[i][j]=S(K+1,0);L d=0;for(int s=0;s<2;s++){L e=(X[j][s][0]+p-X[i][s][0])%p;d=(d+e*e)%p;}if(d!=len[i][j]*len[i][j]%p||!d){printf("bad length\n");exit(1);}}
 for(int k=0;k+2<=K;k++){
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){L t=0;for(int s=0;s<2;s++){S d(k+1);for(int l=0;l<=k;l++)d[l]=(X[j][s][l]+p-X[i][s][l])%p;t=(t+conv(d,d,k))%p;}r2[i][j][k]=t;
   if(!k)q[i][j][0]=inv(pw(len[i][j],3));
   else{ // 2 r2 q' = -3 r2' q, differentiated k-1 times
    L a=0;for(int l=0;l<k;l++)a=(a+C[k-1][l]*(r2[i][j][l+1]*q[i][j][k-1-l]%p))%p;a=(p-3*a%p)%p;
    L b=0;for(int l=1;l<k;l++)b=(b+C[k-1][l]*(r2[i][j][l]*q[i][j][k-l]%p))%p;
    q[i][j][k]=(a*i2%p+p-b)%p*inv(r2[i][j][0])%p;}}
  for(int i=0;i<n;i++)for(int s=0;s<2;s++){L acc=0;for(int j=0;j<n;j++)if(j!=i){const S&Q=i<j?q[i][j]:q[j][i];S d(k+1);for(int l=0;l<=k;l++)d[l]=(X[j][s][l]+p-X[i][s][l])%p;acc=(acc+B[j].m*conv(d,Q,k))%p;}X[i][s][k+2]=acc;}}
 return true;}
static int rank2(const std::vector<std::vector<S>>&X,int n,int k1,int k2){std::vector<L>a,b;for(int i=1;i<n;i++)for(int s=0;s<2;s++){a.push_back((X[i][s][k1]+p-X[0][s][k1])%p);b.push_back((X[i][s][k2]+p-X[0][s][k2])%p);}
 bool za=true,zb=true;for(L v:a)if(v)za=false;for(L v:b)if(v)zb=false;for(size_t i=0;i<a.size();i++)for(size_t j=i+1;j<a.size();j++)if((a[i]*b[j]+p*p-a[j]*b[i])%p)return 2;return za&&zb?0:1;}
int main(int c,char**A){int P=atoi(A[1]);long tot=0,par=0;
 for(p=7;(int)p<=P;p++){bool pr=true;for(L d=2;d*d<=p;d++)if(p%d==0)pr=false;if(!pr)continue;int K=p+1;C.assign(K+1,S(K+1,0));for(int i=0;i<=K;i++){C[i][0]=1;for(int j=1;j<=i;j++)C[i][j]=(C[i-1][j-1]+(j<i?C[i-1][j]:0))%p;}
  std::vector<std::vector<S>>X;int n=0,bad=0;std::string ex;
  for(L u=2;u+1<p;u++){L a=2*u%p,b=(1+p*p-u*u)%p,h=(1+u*u)%p;if(!a||!b||!h)continue;
   std::vector<Body>B={{a,{0,b}},{b,{a,0}},{h,{0,0}}};std::vector<std::vector<L>>len={{0,h,b},{h,0,a},{b,a,0}};run(3,B,len,K,X);n++;if(rank2(X,3,2,K)<2){bad++;ex+=" "+std::to_string(u);}}
  // controls: equilateral (homothetic) needs sqrt3: use collinear-free algebraic orbits instead: two-body radial and two-body in a frame, all separations d, masses 1,m
  int kc=0,kp=0;for(L d=1;d<p;d+=3)for(L m=1;m+1<p;m+=5){std::vector<Body>B={{1,{0,0}},{m,{d,0}}};std::vector<std::vector<L>>len={{0,d},{d,0}};run(2,B,len,K,X);kc++;if(rank2(X,2,2,K)<2)kp++;}
  int ec=0,ep=0;for(L r=1;r<p;r++)if(r*r%p==3){L h=r*inv(2)%p,hf=inv(2);std::vector<Body>B={{1,{0,0}},{1,{1,0}},{1,{hf,h}}};std::vector<std::vector<L>>len={{0,1,1},{1,0,1},{1,1,0}};run(3,B,len,K,X);ec++;if(rank2(X,3,2,K)<2)ep++;}
  printf("p=%llu right triangles u: %d, shadow repeats for %d%s%s | control equilateral: repeats %d of %d | two-body %d of %d\n",p,n,bad,bad?" at u=":"",ex.c_str(),ep,ec,kp,kc);tot+=n;par+=bad;}
 printf("total %ld right-triangle shadows, %ld repeat\n",tot,par);}
