// Single-threaded C++17 check. Entry k is derivative 2k. No shared source.
// Prints (p,u), followed by successive ranks of position and distance rows.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
using Seq = vector<int>;
using Vec = array<Seq,2>;
using Matrix = vector<Seq>;
int p;
int mod(long long a) { int r = a%p; return r<0 ? r+p : r; }
int reciprocal(int a) {
    for (int x=1;x<p;x++) if (mod(x*a)==1) return x;
    assert(false); return 0;
}
int fac[230], ifac[230];
int choose(int n,int i) {
    int c=1;
    while(i) {
        int b=n%p, a=i%p;
        if(a>b) return 0;
        c=mod(c*fac[b]*ifac[a]*ifac[b-a]);
        n/=p; i/=p;
    }
    return c;
}
vector<Seq> binom;
void prepare(int K) {
    fac[0]=ifac[0]=1;
    for(int i=1;i<p;i++) ifac[i]=reciprocal(fac[i]=mod(i*fac[i-1]));
    binom.assign(K+1,{});
    for(int k=0;k<=K;k++)
        for(int i=0;i<=k;i++) binom[k].push_back(choose(2*k,2*i));
}
int mul(const Seq &a,const Seq &b,int k) {
    long long v=0;
    for(int i=0;i<=k;i++) v+=1LL*binom[k][i]*a[i]*b[k-i];
    return mod(v);
}
// Laplace expansion of minors instead of elimination.
int det(const Matrix &m,int rows,int cols) {
    if(!cols) return 1;
    int i=0; while(!(rows>>i&1)) i++;
    int d=0,sign=1;
    for(int j=0;j<(int)m[0].size();j++) if(cols>>j&1) {
        d+=sign*m[i][j]*det(m,rows^(1<<i),cols^(1<<j));
        sign=-sign;
    }
    return mod(d);
}
int rank_minors(const Matrix &m) {
    int r=0;
    for(int a=1;a<(1<<(int)m.size());a++) {
        int k=__builtin_popcount(a);
        if(k<=r) continue;
        for(int b=1;b<(1<<(int)m[0].size());b++)
            if(k==__builtin_popcount(b) && det(m,a,b)) {r=k; break;}
    }
    return r;
}
void test(int u,int a,int b,int c,int K) {
    // Cyclic edges R_i = x_(i+1) - x_(i+2), lengths and masses m_i.
    int m[3]={a,b,c};
    Vec R[3];
    Seq S[3],h[3],h2[3],h3[3];
    for(int i=0;i<3;i++) {
        for(auto &v:R[i]) v.assign(K+1,0);
        for(Seq *v:{&S[i],&h[i],&h2[i],&h3[i]}) v->assign(K+1,0);
        h[i][0]=reciprocal(m[i]); h2[i][0]=mod(h[i][0]*h[i][0]);
    }
    if(u) {
        R[0][0][0]=a; R[1][1][0]=p-b;
    } else { // equilateral
        R[0][0][0]=1; R[1][0][0]=mod(-reciprocal(2));
        for(int i=1;i<p;i++) if(mod(4*i*i)==3) R[1][1][0]=i;
    }
    for(int j=0;j<2;j++) R[2][j][0]=mod(-R[0][j][0]-R[1][j][0]);
    for(int k=0;k<=K;k++) {
        int acc[3][2]={};
        for(int i=0;i<3;i++) {
            S[i][k]=mod(mul(R[i][0],R[i][0],k)+mul(R[i][1],R[i][1],k));
            if(k==K) continue;
            if(!k) assert(S[i][0]==mod(m[i]*m[i]));
            else {
                // Provisional h_k=0. Residual of S*h*h=1 changes by 2*m_i*h_k.
                h2[i][k]=mul(h[i],h[i],k);
                h[i][k]=mod(-mul(S[i],h2[i],k)*reciprocal(2*m[i]));
                h2[i][k]=mul(h[i],h[i],k);
            }
            assert(mul(S[i],h2[i],k)==(k==0));
            h3[i][k]=mul(h[i],h2[i],k);
            int j=(i+1)%3,l=(i+2)%3;
            for(int s=0;s<2;s++) {
                int force=mul(R[i][s],h3[i],k);
                acc[j][s]-=m[l]*force;
                acc[l][s]+=m[j]*force;
            }
        }
        if(k<K) for(int i=0;i<3;i++) for(int s=0;s<2;s++)
            R[i][s][k+1]=mod(acc[(i+1)%3][s]-acc[(i+2)%3][s]);
    }
    Matrix D,W;
    cout<<p<<" "<<u<<" ";
    for(int n=1;n<=2*K-1;n*=p) {
        int k=(n+1)/2;
        Seq d,w;
        int angular=0;
        for(int i=0;i<3;i++) {
            int x=R[i][0][0],y=R[i][1][0],X=R[i][0][k],Y=R[i][1][k];
            if(i<2) { d.push_back(X); d.push_back(Y); }
            assert(mod(2*(x*X+y*Y))==S[i][k]);
            w.push_back(S[i][k]);
            angular=mod(angular+1LL*m[(i+1)%3]*m[(i+2)%3]*(x*Y-y*X));
        }
        assert(!angular);
        D.push_back(d); W.push_back(w);
        cout<<rank_minors(D);
    }
    if (p==19 && (u==13 || u==5)) {
        // Rescale W_j by lambda^(1-p^j)=1 to use the original triples.
        cerr<<"p=19 u="<<u<<" W (edge order a,b,c)";
        for (int j=0;j<3;j++)
            cerr<<" ["<<W[j][0]<<","<<W[j][1]<<","<<W[j][2]<<"]";
        cerr<<" determinant "<<det(W,7,7)<<"\n";
    }
    cout<<" ";
    while(!W.empty()) {
        // print in reverse order, final rank first
        cout<<rank_minors(W); W.pop_back();
    }
    cout<<"\n";
}
int main() {
    for(p=7;p<=229;p++) {
        bool prime=true;
        for(int i=2;i<p;i++) if(p%i==0) prime=false;
        if(!prime) continue;
        int K=(1+(p<=23?p*p*p:p<=67?p*p:p))/2;
        prepare(K);
        for(int u=0;u<p;u++) {
            int a=mod(2*u),b=mod(1-u*u),c=mod(1+u*u);
            if(a*b*c) test(u,a,b,c,K);
        }
        for(int i=1;i<p;i++) if(mod(i*i)==3) {test(0,1,1,1,K); break;}
    }
}
