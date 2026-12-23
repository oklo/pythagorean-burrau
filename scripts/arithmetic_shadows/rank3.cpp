// Rank mod p of the linear parts of the derivatives of orders 2, p+1, p^2+1 of the three squared distances at release.
// Rank 3 => no nonzero polynomial relation over Q of degree d<p/2 among the three squared distances along the orbit.
// usage: rank p [J=2] ; all admissible u mod p, plus the controls named in the output
#include <cstdio>
#include <cstdlib>
#include <vector>
typedef unsigned U;typedef unsigned long long L;typedef std::vector<U> S;
static U p;static U pw(L a,L e){L r=1;a%=p;for(;e;e>>=1,a=a*a%p)if(e&1)r=r*a%p;return r;}static U inv(U a){return pw(a,p-2);}
static S row,prv;static U wa[1<<21];
static U conv(const S&c,const U*a,const U*b,int k){L r=0;for(int i=0;i<=k;i++)r+=(L)(c[i]*a[i])*b[k-i];return r%p;} // entries <p<=31: products < 2^15, sums safe
static int rk(std::vector<std::vector<U>>M){int r=0;for(int c=0;c<(int)M[0].size()&&r<(int)M.size();c++){int q=r;while(q<(int)M.size()&&!M[q][c])q++;if(q==(int)M.size())continue;std::swap(M[q],M[r]);U iv=inv(M[r][c]);for(int i=0;i<(int)M.size();i++)if(i!=r&&M[i][c]){U f=M[i][c]*iv%p;for(size_t j=0;j<M[0].size();j++)M[i][j]=(M[i][j]+(p-f)*M[r][j])%p;}r++;}return r;}
// masses m, positions x (3 bodies), pair lengths l01,l02,l12
static std::vector<int> run(const U*m,const U x[3][2],const U*len,int J){int K=1;for(int j=0;j<J;j++)K*=p;K+=1;
 static const int A[3]={0,0,1},B[3]={1,2,2};std::vector<S> d(6,S(K+1,0)),r2(3,S(K+1,0)),q(3,S(K+1,0)),g(6,S(K+1,0)),X(6,S(K+1,0));U i2=inv(2);
 for(int i=0;i<3;i++)for(int s=0;s<2;s++)X[2*i+s][0]=x[i][s]%p;row=S(1,1);prv=S(1,1);
 for(int k=0;k+2<=K;k++){if(k){prv=row;row.assign(k+1,1);for(int i=1;i<k;i++){U v=prv[i-1]+prv[i];row[i]=v>=p?v-p:v;}}
  for(int e=0;e<3;e++){for(int s=0;s<2;s++)d[2*e+s][k]=(X[2*B[e]+s][k]+p-X[2*A[e]+s][k])%p;
   r2[e][k]=(conv(row,&d[2*e][0],&d[2*e][0],k)+conv(row,&d[2*e+1][0],&d[2*e+1][0],k))%p;
   if(!k){if(r2[e][0]!=len[e]*len[e]%p){printf("bad length\n");exit(1);}q[e][0]=inv(pw(len[e],3));}
   else{U a=conv(prv,&r2[e][1],&q[e][0],k-1);a=(p-3*a%p)%p*i2%p;L b=0;for(int l=1;l<k;l++)b+=(L)(prv[l]*r2[e][l])*q[e][k-l];q[e][k]=(a+p-(U)(b%p))%p*inv(r2[e][0])%p;}
   for(int s=0;s<2;s++)g[2*e+s][k]=conv(row,&d[2*e+s][0],&q[e][0],k);}
  for(int s=0;s<2;s++){X[0+s][k+2]=(m[1]*g[0+s][k]+m[2]*g[2+s][k])%p;X[2+s][k+2]=((p-m[0])*g[0+s][k]+m[2]*g[4+s][k])%p;X[4+s][k+2]=((p-m[0])*g[2+s][k]+(p-m[1])*g[4+s][k])%p;}}
 std::vector<std::vector<U>>M;std::vector<int> out;L n=1;for(int j=0;j<=J;j++,n*=p){std::vector<U> v;for(int e=0;e<3;e++){L w=0;for(int s=0;s<2;s++)w+=(L)d[2*e+s][0]*((X[2*B[e]+s][n+1]+p-X[2*A[e]+s][n+1])%p);v.push_back(2*w%p);}M.push_back(v);out.push_back(rk(M));}return out;}
int main(int c,char**a){p=atoi(a[1]);int J=c>2?atoi(a[2]):2;int full=0,n=0;std::vector<int> h(5,0);
 for(U u=2;u+1<p;u++){U A=2*u%p,B=(1+p*p-u*u)%p,H=(1+u*u)%p;if(!A||!B||!H)continue;U m[3]={A,B,H},x[3][2]={{0,B},{A,0},{0,0}},l[3]={H,B,A};auto r=run(m,x,l,J);n++;h[r.back()]++;if(r.back()<3)printf("  p=%u u=%u ranks %d%d%d%s\n",p,u,r[0],r[1],r[2],A==B||A==p-B?" (legs equal up to sign mod p)":"");}
 printf("p=%u right triangles %d: rank 3 for %d, rank 2 for %d, rank 1 for %d\n",p,n,h[3],h[2],h[1]);
 for(U r=1;r<p;r++)if(r*r%p==3%p){U hf=inv(2);U m[3]={1,1,1},x[3][2]={{0,0},{1,0},{hf,r*hf%p}},l[3]={1,1,1};auto R=run(m,x,l,J);printf("  control equilateral rank %d (algebraic curve: expect 1)\n",R.back());break;}
 fflush(stdout);}
