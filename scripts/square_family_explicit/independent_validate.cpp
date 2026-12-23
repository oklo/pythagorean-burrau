// Standalone C++17 checker. Build with strict dynamic rounding and no contraction.
// ./validate 4 5 7   or   ./validate < boxes.txt
#include <algorithm>
#include <array>
#include <cassert>
#include <cfenv>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>
#include <string>
#pragma STDC FENV_ACCESS ON
using std::array;
using std::max;
using std::min;
constexpr int D=10, Order=20;
struct I {
    double l,h;
    I(double x=0):l(x),h(x){}
    I(double a,double b):l(a),h(b){}
    double mag() const {return max(-l,h);}
    double mid() const {return (l+h)*.5;}
    bool valid() const {return -1e100<l && l<=h && h<1e100;}
};
I sym(double d){return {-d,d};}
I operator+(I a,I b){return {-(-a.l-b.l),a.h+b.h};}
I operator-(I a,I b){return {-(b.h-a.l),a.h-b.l};}
I operator-(I a){return {-a.h,-a.l};}
I operator*(I a,I b){
    if(a.l>=0){
        if(b.l>=0)return {-((-a.l)*b.l),a.h*b.h};
        if(b.h<=0)return {-((-a.h)*b.l),a.l*b.h};
        return {-((-a.h)*b.l),a.h*b.h};
    }
    if(a.h<=0){
        if(b.l>=0)return {-((-a.l)*b.h),a.h*b.l};
        if(b.h<=0)return {-((-a.h)*b.h),a.l*b.l};
        return {-((-a.l)*b.h),a.l*b.l};
    }
    if(b.l>=0)return {-((-a.l)*b.h),a.h*b.h};
    if(b.h<=0)return {-((-a.h)*b.l),a.l*b.l};
    return {-max((-a.h)*b.l,(-a.l)*b.h),max(a.l*b.l,a.h*b.h)};
}
I inv(I a){if(!(a.l>0))throw 1;return {-(-1./a.h),1./a.l};}
I root(I a){if(!(a.l>0))throw 1;return {-(-a.l/std::sqrt(a.l)),std::sqrt(a.h)};}
I operator/(I a,I b){return a*inv(b);}
I cubeInv(I a){return inv(a*root(a));}
using Box=array<I,D>;
using Vec=array<double,D>;
// First derivatives of the Taylor polynomial with respect to initial data.
struct Jet {
    I v; Box d;
    Jet(I x=0):v(x),d{}{}
};
Jet operator+(const Jet&a,const Jet&b){
    Jet z(a.v+b.v); for(int i=0;i<D;i++) z.d[i]=a.d[i]+b.d[i];return z;
}
Jet operator-(const Jet&a,const Jet&b){
    Jet z(a.v-b.v); for(int i=0;i<D;i++) z.d[i]=a.d[i]-b.d[i];return z;
}
Jet operator*(const Jet&a,const Jet&b){
    Jet z(a.v*b.v);for(int i=0;i<D;i++) z.d[i]=a.d[i]*b.v+a.v*b.d[i];return z;
}
Jet operator*(I a,const Jet&b){
    Jet z(a*b.v);for(int i=0;i<D;i++)z.d[i]=a*b.d[i];return z;
}
Jet inv(const Jet&a){
    I t=inv(a.v);Jet z(t);for(int i=0;i<D;i++)z.d[i]=(-t*t)*a.d[i];return z;
}
Jet cubeInv(const Jet&a){
    I t=cubeInv(a.v); Jet z(t);I f=I(-1.5)*t/a.v;
    for(int i=0;i<D;i++)z.d[i]=f*a.d[i];return z;
}
I val(I x){return x;}
I val(const Jet&x){return x.v;}
void seed(I&,int){}
void seed(Jet&x,int i){x.d[i]=1;}
template<class T> using Series=array<T,Order+1>;
template<class T> using Coeff=array<Series<T>,D>;
// No dependency on common.h. The binary masses are A and 1, b is constant in s.
template<class T> double expand(const Box& x,I A,int n,Coeff<T>& y){
    const I frac=inv(I(1)+A);
    for(int i=0;i<D;i++){y[i][0]=x[i];seed(y[i][0],i);}
    const T b=y[9][0], ratio=T(I(-1))-frac*b;
    auto &u=y[0],&v=y[1],&p=y[2],&q=y[3],&e=y[4],&X=y[5],&Y=y[6],&U=y[7],&V=y[8];
    Series<T> r,ax,ay,cx,cy,d1,d2,w1,w2,fx,fy,Fx,Fy,Hx,Hy,Px,Py;
    double lower=1e99;
    for(int k=0;k<n;k++){
        auto mul=[k](const Series<T>&a,const Series<T>&b){
            T z=a[0]*b[k];for(int j=1;j<=k;j++)z=z+a[j]*b[k-j];return z;};
        T uu=mul(u,u),vv=mul(v,v),rx=frac*(uu-vv),ry=(I(2)*frac)*mul(u,v);
        r[k]=uu+vv;
        ax[k]=X[k]+rx;ay[k]=Y[k]+ry;cx[k]=X[k]-A*rx;cy[k]=Y[k]-A*ry;
        // w=d^(-3/2), from d w' = -1.5 d' w, d=squared distance
        auto field=[&](Series<T>&a,Series<T>&c,Series<T>&d,Series<T>&w,T&sx,T&sy){
            d[k]=mul(a,a)+mul(c,c);
            if(k==0){lower=min(lower,val(d[0]).l);w[0]=cubeInv(d[0]);}
            else{
                T z;
                for(int j=1;j<=k;j++)z=z+I(-k-.5*j)*(d[j]*w[k-j]);
                w[k]=inv(I(k))*(inv(d[0])*z);
            }
            sx=mul(a,w); sy=mul(c,w);
        };
        T a,c,g,h;
        field(ax,ay,d1,w1,a,c);field(cx,cy,d2,w2,g,h);
        fx[k]=b*(g-a);fy[k]=b*(h-c);Fx[k]=ratio*(A*a+g);Fy[k]=ratio*(A*c+h);
        Hx[k]=mul(u,fx)+mul(v,fy);Hy[k]=mul(u,fy)-mul(v,fx);
        Px[k]=mul(p,u)-mul(q,v);Py[k]=mul(q,u)+mul(p,v);
        I z=inv(I(k+1));
        u[k+1]=z*p[k];v[k+1]=z*q[k];
        p[k+1]=(I(.5)*z)*(mul(e,u)+mul(r,Hx));
        q[k+1]=(I(.5)*z)*(mul(e,v)+mul(r,Hy));
        e[k+1]=(I(2)*z)*(mul(Px,fx)+mul(Py,fy));
        X[k+1]=z*mul(r,U);Y[k+1]=z*mul(r,V);
        U[k+1]=z*mul(r,Fx);V[k+1]=z*mul(r,Fy);
        y[9][k+1]=T();
    }
    return lower;
}
struct Set {
    Vec m{}; std::vector<Vec> cols;
    void addBox(const Vec& a){
        for(int i=0;i<D;i++)if(a[i]>0){Vec z{};z[i]=a[i];cols.push_back(z);}
    }
    explicit Set(const Box& x){
        Vec a;
        for(int i=0;i<D;i++){m[i]=x[i].mid();a[i]=(x[i]-I(m[i])).mag();}
        addBox(a);
    }
    Vec widths() const {
        Vec w{}; for(auto& z:cols)for(int i=0;i<D;i++)w[i]+=std::abs(z[i]);return w;
    }
    Box box() const {
        Vec w=widths();Box a;for(int i=0;i<D;i++)a[i]=I(m[i])+sym(w[i]);return a;
    }
    // Replace old generators by a box in a data-dependent basis plus
    // an explicit (I-QQ^t) correction. No exact orthogonality assumed.
    void compress(){
        constexpr int d=D-1;
        auto w=widths();
        array<Vec,d> Q{};
        auto tmp=cols;
        for(int j=0;j<d;j++){
            double best=0;
            for(auto& a:tmp){
                double n=0;
                for(int i=0;i<d;i++)n+=a[i]*a[i];
                if(n>best){best=n;Q[j]=a;}
            }
            if(best<1e-150)break;
            for(int i=0;i<d;i++)Q[j][i]/=std::sqrt(best);
            for(auto& a:tmp){
                double t=0;
                for(int i=0;i<d;i++)t+=a[i]*Q[j][i];
                for(int i=0;i<d;i++)a[i]-=t*Q[j][i];
            }
        }
        Vec err{};
        for(int i=0;i<d;i++)for(int j=0;j<d;j++){
            I v(i==j);
            for(auto& q:Q)v=v-I(q[i])*I(q[j]);
            err[i]+=v.mag()*w[j];
        }
        err[d]=w[d];
        std::vector<Vec> basis;
        for(auto& q:Q){
            double r=0;
            for(auto& a:cols){
                I t;
                for(int i=0;i<d;i++)t=t+I(a[i])*I(q[i]);
                r+=t.mag();
            }
            Vec z{};
            for(int i=0;i<d;i++){
                I p=I(q[i])*I(r);
                z[i]=p.mid();err[i]+=(p-I(z[i])).mag();
            }
            basis.push_back(z);
        }
        cols.swap(basis);addBox(err);
    }
    void advance(const Box& x,I A,double h,const Box& trunc){
        Coeff<I> points;Coeff<Jet> polys;
        Box c; for(int i=0;i<D;i++)c[i]=m[i];
        expand(c,A,Order-1,points);expand(x,A,Order-1,polys);
        Vec w=widths(),err{};array<Vec,D> L{};
        for(int i=0;i<D-1;i++){
            I y;Jet z;
            for(int j=Order-1;j>=0;j--){y=points[i][j]+I(h)*y;z=polys[i][j]+I(h)*z;}
            y=y+trunc[i];m[i]=y.mid();err[i]=(y-I(m[i])).mag();
            double bound=0;
            for(int j=0;j<D;j++){
                I t=z.d[j];if(!t.valid())throw 2;
                L[i][j]=t.mid();err[i]+=(t-I(L[i][j])).mag()*w[j];
                bound+=std::abs(L[i][j])*w[j];
            }
            // Roundoff in all 10-term dot products, summed over all generators.
            err[i]+=1e-13*bound+1e-280;
            if(!y.valid()||!(err[i]<1e20))throw 2;
        }
        for(auto& a:cols){
            Vec old=a;
            for(int i=0;i<D-1;i++){
                double y=0;for(int j=0;j<D;j++)y+=L[i][j]*old[j];a[i]=y;
            }
        }
        addBox(err);
    }
};
// A priori tube and interval Taylor remainder for ALL initial conditions.
bool trial(const Box& x,I A,double h,double tol,Box& rem,double& low){
    Box tube=x;Coeff<I> co;
    for(int iter=0;iter<12;iter++){
        expand(tube,A,1,co);
        bool ok=true;
        for(int i=0;i<D-1;i++){
            I req=x[i]+I(0,h)*co[i][1];
            if(req.l>tube[i].l && req.h<tube[i].h)continue;
            ok=false;
            tube[i]=I(min(req.l,tube[i].l),max(req.h,tube[i].h))+sym(.05*(req.h-req.l)+1e-20);
            if(!tube[i].valid())return false;
        }
        if(ok){
            low=expand(tube,A,Order,co);
            for(int i=0;i<D;i++){
                I z=co[i][Order];for(int j=0;j<Order;j++)z=z*I(h);
                if(!z.valid()||z.mag()>tol)return false;
                rem[i]=z;
            }
            return low>0;
        }
    }
    return false;
}
bool escape(const Box& x,I A,double& margin,double& gap){
    I M=I(1)+A, b=x[9], Y2=x[5]*x[5]+x[6]*x[6];
    if(Y2.l<=4 || (x[0]*x[0]+x[1]*x[1]).l<=0)return false;
    I Y=root(Y2), d=(x[5]*x[7]+x[6]*x[8])/Y;
    if(d.l<=0)return false;
    I R=I(10)/I(9),sep=Y-R,delta=d*d*I(.5)-(M+b)/sep;
    if(delta.l<=0)return false;
    margin=delta.l;
    gap=(-I(9)*M/I(10)-x[4]-b*root(I(2)*M*R)/(root(I(2)*delta)*sep*sep)).l;
    return gap>0;
}
bool solve(Box init,I A,bool tail,Vec gen={}){
    Set s(init);if(tail)s.cols.push_back(gen);double h=.5,t=0,minDist=1e90;
    for(int k=0;k<130000;k++){
        if(!tail && s.cols.size()>4096)s.compress();
        Box x=s.box(),rem;
        double width=0,margin=0,gap=0;
        for(I a:x){if(!a.valid())throw 2;width=max(width,a.h-a.l);}
        if(escape(x,A,margin,gap)){
            if(std::fetestexcept(FE_INVALID|FE_OVERFLOW|FE_DIVBYZERO)||std::fegetround()!=FE_UPWARD)throw 3;
            std::cout<<" PASS steps="<<k<<" s="<<t<<" dist2="<<minDist<<" delta="<<margin<<" gap="<<gap<<" width="<<width<<std::endl;
            return true;
        }
        if(width>1. || h<1e-7){
            std::cout<<" FAIL k="<<k<<" s="<<t<<" h="<<h<<" dist2="<<minDist;
            for(I a:x)std::cout<<" "<<a.mid()<<"+-"<<(a.h-a.l)*.5;
            std::cout<<std::endl;return false;
        }
        double low=0;
        h=min(.5,h*1.125);
        while(h>1e-8){
            try {if(trial(x,A,h,tail?1e-13:1e-18,rem,low)) break;}
            catch(int ex){if(ex!=1)throw;}
            h*=.75;
        }
        if(h<=1e-8)continue;
        minDist=min(minDist,low);
        s.advance(x,A,h,rem);t+=h;
        if(std::fetestexcept(FE_INVALID|FE_OVERFLOW|FE_DIVBYZERO)||std::fegetround()!=FE_UPWARD)throw 3;
    }
    return false;
}
int main(int argc,char **argv){
    static_assert(std::numeric_limits<double>::is_iec559 &&
                  std::numeric_limits<double>::digits==53);
    if(std::feclearexcept(FE_ALL_EXCEPT)!=0)return 2;
    if(std::fesetround(FE_UPWARD)!=0)return 2;
    volatile double x=1., y=1.e-20;
    if(!(x+y>x && x-y==x && std::sqrt(2.)*std::sqrt(2.)>=2))return 2;
    volatile double four=4., tiny=std::numeric_limits<double>::min();
    if(!(std::sqrt(four+y)>2 && tiny/2>0 && tiny/2+tiny/2==tiny))return 2;
    std::cout<<std::setprecision(12);
    if(argc>1)for(int i=1;i<argc;i++){
        int m=std::stoi(argv[i]);if(m<4||m>28)return 2;
        I n=m*m,d=I(4)*n*n+I(1),A=(d-I(2))/d,M=I(1)+A,b=I(4)*n/d;
        Box X{0,1,0,0,-M,-A/M,A/b,0,0,b};
        std::cout<<"release "<<m<<std::flush;
        if(!solve(X,A,false))return 1;
    }
    else{
        int n;if(!(std::cin>>n) || n<1)return 2;
        for(int k=0;k<n;k++){
            auto read=[](){
                long long l,h;
                if(!(std::cin>>l>>h)||l>h||l<-(1LL<<53)||h>(1LL<<53))throw 4;
                return I(l*0x1p-48,h*0x1p-48);
            };
            I A=read();Box X;for(I& a:X)a=read();
            std::cout<<"box "<<k+1<<"/"<<n<<std::flush;
            Vec gen{};
            for(int i: {1,3}){
                I coef=read();
                gen[i]=coef.mid();
                X[i]=X[i]+sym((coef-I(gen[i])).mag());
            }
            if(!solve(X,A,true,gen))return 1;
        }
    }
}
