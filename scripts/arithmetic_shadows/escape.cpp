// Interval certificate for non-equilateral final velocities in the repulsive problem.
// C++20, IEEE binary64 with gradual underflow and correctly rounded sqrt.
// Compile without fast math, with -ffp-contract=off. No interval library required.
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cfenv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace std;
static_assert(numeric_limits<double>::is_iec559 && sizeof(double)==8);
struct Split {};
double up(double x) {
    if(!isfinite(x)) throw Split{};
    if(x==0) return numeric_limits<double>::denorm_min();
    return bit_cast<double>(bit_cast<uint64_t>(x)+(x>0?1:-1));
}
double down(double x){ return -up(-x); }
struct I {
    double l,r;
    I(double a=0):l(a),r(a){}
    I(double a,double b):l(a),r(b){if(!(a<=b && isfinite(a) && isfinite(b))) throw Split{};}
};
I operator+(I a,I b){return {down(a.l+b.l),up(a.r+b.r)};}
I operator-(I a,I b){return {down(a.l-b.r),up(a.r-b.l)};}
I operator-(I a){return {-a.r,-a.l};}
I operator*(I a,I b) {
    double ll=a.l*b.l,lr=a.l*b.r,rl=a.r*b.l,rr=a.r*b.r;
    return {down(min(min(ll,lr),min(rl,rr))),up(max(max(ll,lr),max(rl,rr)))};
}
I inv(I a) {
    if(a.l<=0) throw Split{};
    return {down(1/a.r),up(1/a.l)};
}
I root(I a) {
    if(a.l<=0) throw Split{};
    return {down(sqrt(a.l)),up(sqrt(a.r))};
}
struct Vec {I x,y;};
Vec operator+(Vec a,Vec b){return {a.x+b.x,a.y+b.y};}
Vec operator-(Vec a,Vec b){return {a.x-b.x,a.y-b.y};}
Vec operator*(Vec a,I b){return {a.x*b,a.y*b};}
I dot(Vec a,Vec b){return a.x*b.x+a.y*b.y;}
I length(Vec a){return root(dot(a,a));}
struct State {Vec x[3],v[3];};
#ifndef TAYLOR_ORDER
#define TAYLOR_ORDER 12
#endif
constexpr int N=TAYLOR_ORDER;
struct Jet {Vec r[3][N+1];};
// Normalized Taylor coefficients in elapsed time divided by the step length.
Jet expand(const State &s,const I *m,I h) {
    Jet j;
    I S[3][N],q[3][N],invS[3];
    for(int i=0;i<3;i++) {j.r[i][0]=s.x[i]; j.r[i][1]=s.v[i]*h;}
    for(int k=0;k<=N-2;k++) {
        Vec g[3];
        for(int i=0;i<3;i++) {
            Vec *a=j.r[i];
            I b;
            for(int l=0;l<=k;l++) b=b+dot(a[l],a[k-l]);
            S[i][k]=b;
            if(k==0) {
                invS[i]=inv(b);
                q[i][0]=invS[i]*inv(root(b));
            } else {
                I z;
                for(int l=1;l<=k;l++) z=z+S[i][l]*q[i][k-l]*(2*k+l);
                q[i][k]=-z*invS[i]*inv(2*k);
            }
            Vec f;
            for(int l=0;l<=k;l++) f=f+a[l]*q[i][k-l];
            g[i]=f;
        }
        for(int i=0;i<3;i++) {
            int b=(i+1)%3,c=(i+2)%3;
            Vec acc=g[i]*(m[b]+m[c])-(g[b]+g[c])*m[i];
            j.r[i][k+2]=acc*(h*h*inv((k+1)*(k+2)));
        }
    }
    return j;
}
State step(State s,const I *m,I h) {
    // If the three lengths stay above R, all three accelerations are <= 5/R^2.
    double R=1e30;
    for(auto x:s.x) R=min(R,length(x).l);
    R*=.5;
    I A=5*inv(I(R)*R);
    I dv=I(-A.r,A.r)*h, dx=dv*h*.5;
    State box;
    for(int i=0;i<3;i++) {
        box.x[i]=s.x[i]+s.v[i]*I(0,h.r)+Vec{dx,dx};
        if(length(box.x[i]).l<=R) throw Split{};
        box.v[i]=s.v[i]+Vec{dv,dv};
    }
    Jet start=expand(s,m,h),whole=expand(box,m,h);
    for(int i=0;i<3;i++) {
        // Taylor remainder of order N for positions and N-1 for velocities.
        Vec x=whole.r[i][N],v=x*N;
        for(int l=N-1;l>=1;l--) {
            x=x+start.r[i][l];
            v=v+start.r[i][l]*l;
        }
        s.x[i]=s.x[i]+x; s.v[i]=v*inv(h);
    }
    return s;
}
bool tail(const State &s) {
    // Bootstrap all outward projections above 1/2 along current edge directions.
    double R=1e30, speed=1e30;
    I lengths[3];
    for(int i=0;i<3;i++) {
        I r=length(s.x[i]);
        R=min(R,r.l);
        speed=min(speed,(dot(s.x[i],s.v[i])*inv(r)).l);
        lengths[i]=length(s.v[i]);
    }
    I error=10*inv(R);
    if((speed-error).l<=.5) return false;
    for(I v:lengths) for(I w:lengths)
        if((v-w-2*error).l>0) return true;
    return false;
}
int maxsteps=0;
bool check(I a) {
    // masses (a,1,c), positions ((0,1/a),(1,0),(0,0)).
    I m[3]={a,1,root(1+a*a)};
    State s{};
    I b=inv(a);
    s.x[0]={1,0}; s.x[1]={0,-b}; s.x[2]={-1,b};
    double t=0;
    try {
        for(int k=0;k<260;k++) {
            if(t>=10 && tail(s)) {maxsteps=max(maxsteps,k); return true;}
            double h=.060*(.55+t);
            s=step(s,m,h);
            t+=h;
        }
    } catch(Split) {return false;}
    return false;
}
int count_ok=0,maxdepth=0;
void verify(double lo,double hi,int depth) {
    if(check(I(lo,hi))) {
        // Dyadic endpoints for the integer-only verifier. Minimum exponent -10-32.
        fprintf(stderr,"%.0f %.0f\n",ldexp(lo,42),ldexp(hi,42));
        count_ok++; maxdepth=max(depth,maxdepth);
        return;
    }
    if(depth>=32) {printf("FAILED %.17g %.17g\n",lo,hi); exit(1);}
    double mid=(lo+hi)*.5;
    verify(lo,mid,depth+1); verify(mid,hi,depth+1);
}
int main() {
    volatile double tiny=numeric_limits<double>::denorm_min(), normal=numeric_limits<double>::min();
    if(fegetround()!=FE_TONEAREST || !(tiny>0 && normal*.5>0) ||
       bit_cast<uint64_t>(1.)!=0x3ff0000000000000ULL) return 2;
    for(int j=-10;j<=-1;j++) {
        count_ok=maxdepth=maxsteps=0;
        verify(ldexp(1.,j),ldexp(1.,j+1),0);
        printf("[2^%d,2^%d] verified with %d boxes, max depth %d, max steps %d\n",
            j,j+1,count_ok,maxdepth,maxsteps);
        fflush(stdout);
    }
}
