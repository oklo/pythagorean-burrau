// Independent m=2 referee check adapted from independent_validate.cpp.
// Run with python3 -B run_m2.py. Requires strict dynamic rounding, no contraction.
// Indices 0..8 are Re/Im u, Re/Im p, e, Re/Im Z, Re/Im W where W=dZ/dtheta.
// m=2 from rest with mass of body 3 equal to 1.  Coordinate 9 is physical time.
#include <algorithm>
#include <array>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>
#pragma STDC FENV_ACCESS ON
using std::array;
using std::max;
using std::min;
constexpr int D=10, Order=20;
// FE_UPWARD throughout. Compute lower endpoints by negating an upper bound.
// For the lower square root use x/sqrt_up(x) rounded down.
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
Jet operator/(const Jet& a,const Jet& c){return a*inv(c);}
Jet operator-(const Jet& a){return I(-1)*a;}
Jet root(const Jet& a){
    Jet z(root(a.v));for(int i=0;i<D;i++)z.d[i]=a.d[i]/(I(2)*z.v);
    return z;
}
I val(I x){return x;}
I val(const Jet&x){return x.v;}
void seed(I&,int){}
void seed(Jet&x,int i){x.d[i]=1;}
template<class T> using Series=array<T,Order+1>;
template<class T> using Coeff=array<Series<T>,D>;
// No dependency on common.h. The binary masses are A and 1, b is the mass of the third (outer) body.
struct Mass {I inner, outer;};
template<class T> double expand(const Box& x,Mass masses,int n,Coeff<T>& y){
    I A=masses.inner,b=masses.outer;
    const I frac=inv(I(1)+A);
    for(int i=0;i<D;i++){y[i][0]=x[i];seed(y[i][0],i);}
    const I ratio=I(-1)-frac*b;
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
        y[9][k+1]=z*r[k];
    }
    return lower;
}
// Center m plus the sum of cols[j]*[-1,1]. No column compression.
struct Set {
    Vec m{}; std::vector<Vec> cols;
    void addBox(const Vec& a){
        for(int i=0;i<D;i++){
            if(!(a[i]>=0 && a[i]<1e20))throw 2;
            if(a[i]>0){Vec z{};z[i]=a[i];cols.push_back(z);}
        }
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
    void advance(const Box& x,Mass masses,double h,const Box& trunc){
        Coeff<I> points;Coeff<Jet> polys;
        Box c; for(int i=0;i<D;i++)c[i]=m[i];
        expand(c,masses,Order-1,points);expand(x,masses,Order-1,polys);
        Box image; array<Jet,D> variation;
        for(int i=0;i<D;i++){
            I y;Jet z;
            for(int j=Order-1;j>=0;j--){y=points[i][j]+I(h)*y;z=polys[i][j]+I(h)*z;}
            image[i]=y+trunc[i]; variation[i]=z;
        }
        apply(image,variation);
    }
    // Center image plus J(X)*(X-m). Keep L times each generator and
    // box both (J-L)*(X-m) and all multiplication and centering errors.
    void apply(const Box& image,const array<Jet,D>& variation){
        Vec w=widths(),err{};array<Vec,D> L{};
        for(int i=0;i<D;i++){
            I y=image[i];
            m[i]=y.mid();err[i]=(y-I(m[i])).mag();
            for(int j=0;j<D;j++){
                I t=variation[i].d[j];if(!t.valid())throw 2;
                L[i][j]=t.mid();err[i]+=(t-I(L[i][j])).mag()*w[j];
            }
            if(!y.valid()||!(err[i]<1e20))throw 2;
        }
        for(auto& a:cols){
            Vec old=a;
            for(int i=0;i<D;i++){
                I dot;
                for(int j=0;j<D;j++)dot=dot+I(L[i][j])*I(old[j]);
                if(!dot.valid())throw 2;
                a[i]=dot.mid();
                err[i]+=(dot-I(a[i])).mag();
            }
        }
        addBox(err);
    }
};
// A priori tube and interval Taylor remainder for ALL initial conditions.
bool enclose(const Box& x,Mass masses,I dt,Box& tube){
    tube=x;Coeff<I> co;
    for(int iter=0;iter<12;iter++){
        expand(tube,masses,1,co);
        bool ok=true;
        for(int i=0;i<D;i++){
            I req=x[i]+dt*co[i][1];
            if(req.l>tube[i].l && req.h<tube[i].h)continue;
            ok=false;
            tube[i]=I(min(req.l,tube[i].l),max(req.h,tube[i].h))+sym(.05*(req.h-req.l)+1e-20);
            if(!tube[i].valid())return false;
        }
        if(ok)return true;
    }
    return false;
}
bool trial(const Box& x,Mass masses,double h,Box& rem,double& low,double& pairLow,double& y2High){
    Box tube;Coeff<I> co;
    if(!enclose(x,masses,I(0,h),tube))return false;
    low=expand(tube,masses,Order,co);
    auto near=[](I x){return max(0.,max(x.l,-x.h));};
    I a=near(tube[0]),c=near(tube[1]);
    pairLow=(a*a+c*c).l; // active distance, NOT squared
    y2High=(tube[5]*tube[5]+tube[6]*tube[6]).h;
    if(!(low>0 && pairLow>0))return false;
    for(int i=0;i<D;i++){
        I z=co[i][Order];for(int j=0;j<Order;j++)z=z*I(h);
        if(!z.valid()||z.mag()>1e-19)return false;
        rem[i]=z;
    }
    return true;
}
void require(bool ok){if(!ok)throw 7;}
I rational(int n,int d){return I(n)/I(d);}
std::ostream& operator<<(std::ostream& out,I a){return out<<"["<<a.l<<","<<a.h<<"]";}
void check_env(){
   if(std::fetestexcept(FE_INVALID|FE_OVERFLOW|FE_DIVBYZERO)||std::fegetround()!=FE_UPWARD)throw 3;
}
I norm2(I a,I c){return a*a+c*c;}
I angular(const Box& x){return I(2)*(x[0]*x[3]-x[1]*x[2]);}
// Work in a translating frame in which body 3 has position and velocity zero.
// a = m2, b = m1. Returns inner coordinates for 1 -> 3, outer body 2.
template<class T> array<T,D> change(const array<T,D>& x,I a,I b,bool show){
    T r=x[0]*x[0]+x[1]*x[1]; I f=a/(a+I(1)), g=b/(b+I(1));
    T X=x[1]*x[1]-x[0]*x[0], Y=I(-2)*x[0]*x[1];
    T U=I(2)*(x[1]*x[3]-x[0]*x[2])/r, V=I(-2)*(x[1]*x[2]+x[0]*x[3])/r;
    T qx=-x[5]-f*X,qy=-x[6]-f*Y,wx=-x[7]-f*U,wy=-x[8]-f*V;
    T d=root(qx*qx+qy*qy),u,v;
    if(val(qx).l>0){u=root(I(.5)*(d+qx));v=qy/(I(2)*u);}
    else if(val(qx).h<0){v=root(I(.5)*(d-qx));u=qy/(I(2)*v);}
    else throw 4;
    if(show){
        I dot=val(qx*wx+qy*wy);
        require(val(qx).l>0 && dot.h<0);
        std::cout<<"r23="<<val(r)<<" q="<<val(qx)<<val(qy)<<" r13="<<val(d)
                 <<" q_dot_qprime="<<dot<<" time="<<val(x[9])<<std::endl;
    }
    return {u,v,I(.5)*(wx*u+wy*v),I(.5)*(wy*u-wx*v),I(.5)*(wx*wx+wy*wy)-(I(1)+b)/d,
             X+g*qx,Y+g*qy,U+g*wx,V+g*wy,x[9]};
}
// On the earlier path, discard all correlations at the switch. On the
// closer pass, apply the mean-value formula to the coordinate change.
void switchPair(Set& s,I a,I b,bool close){
    Box x=s.box(),c;
    std::cout<<"Switch ";
    if(!close){s=Set(change(x,a,b,true));return;}
    array<Jet,D> j;
    for(int i=0;i<D;i++){c[i]=s.m[i];j[i]=x[i];seed(j[i],i);}
    s.apply(change(c,a,b,false),change(j,a,b,true));
}

// Check the direction of the encounter across a window around the logged s.
// This two-sided tube is only for the diagnostic, never used to advance.
void window(const Box& x,Mass masses,I t){
    I dt=sym(rational(11,1000000).h);
    require((t+I(dt.l)).h<rational(14196342,100000).l);
    require((t+I(dt.h)).l>rational(14196344,100000).h);
    Box tube;
    require(enclose(x,masses,dt,tube));
    std::cout<<"Switch window ";
    change(tube,masses.inner,masses.outer,true);
}

// At the comparison point use precisely the eta prescription in exchange.cpp.
// At the later endpoint use eta=6 and also check the future torque.
void certificate(const Box& x,Mass masses,bool final){
    I M=I(1)+masses.inner,b=masses.outer;
    I r=norm2(x[0],x[1]),Y=root(norm2(x[5],x[6])),d=(x[5]*x[7]+x[6]*x[8])/Y;
    require(r.l>0 && d.l>0 && x[4].h<0);
    I eta=final?I(6):I(-x[4].h)*I(9)/I(10);
    I R=M/eta,sep=Y-R;
    require(eta.l>0 && sep.l>0);
    I delta=d*d*I(.5)-(M+b)/sep;
    require(delta.l>0);
    I v=root(I(2)*delta),gap=-eta-x[4]-b*root(I(2)*M*R)/(v*sep*sep);
    require(gap.l>0);
    std::cout<<(final?"Final":"Comparison")<<" time="<<x[9]<<" r="<<r<<" Y="<<Y
             <<" dY="<<d<<" e="<<x[4]<<" eta="<<eta<<" s0="<<sep
             <<" delta="<<delta<<" slack="<<gap<<" v="<<v<<std::endl;
    if(!final){
        require(delta.l>rational(3588,10000).h && gap.l>rational(35,1000).h);
        require(x[4].l>rational(-73823,10000).h && x[4].h<rational(-73822,10000).l);
        return;
    }
    I l=angular(x),budget=b*R*R/(v*sep*sep);
    require(max(-l.h,l.l)>budget.h);
    require(l.h<rational(-18,1000).l && budget.h<rational(8,1000).l);
    require(delta.l>rational(59,100).h && gap.l>rational(126,100).h && v.l>rational(109,100).h);
    std::cout<<"Angular momentum="<<l<<" absolute change at most "<<budget.h<<std::endl;
}

void solve(Set& s,Mass masses,int leg,bool close){
    double ymax2=0,ymin2=0,h=.125,minDist=1e90,pairMin=1e90;
    I t=0; // local fictitious time, reset at the switch
    // Binary targets guide the mesh only. The actual times are enclosed in t.
    constexpr double s1=141.9634301,s2=4.212890625;
    bool compared=false;
    for(int k=0;k<20000;k++){
        Box x=s.box(),rem;
        for(I a:x)require(a.valid() && a.h-a.l<.01);
        bool done=false;
        if(leg==1){
            I A=masses.inner,r=norm2(x[0],x[1]);
            I rx=(x[0]*x[0]-x[1]*x[1])/(A+I(1)),ry=I(2)*x[0]*x[1]/(A+I(1));
            I dc=norm2(x[5]-A*rx,x[6]-A*ry);
            done=close ? t.h>=s1 : t.l>141.8 && r.l>.2 && dc.h<.0049 && x[4].l>0;
            if(done){
                I dot=x[0]*x[2]+x[1]*x[3];
                I peak=root(I(ymin2,ymax2));
                require(peak.l>rational(116584,10000).h && peak.h<rational(11659,1000).l);
                require((I(pairMin)*I(100000)*I(100000)).l>1);
                std::cout<<"Peak Y="<<peak<<" u_dot_p="<<dot<<" d13_squared="<<dc<<std::endl;
                if(close){
                    require(t.l>125 && dot.l>0 && r.l>rational(1,5).h && (r*r-I(9)*dc).l>0);
                    require(dc.h<rational(1,100000).l && minDist>rational(999,100000000).h);
                    window(x,masses,t);
                }
            }
        }else{
            if(close && !compared && t.h>=s2){
                std::cout<<"Comparison step="<<k<<" s="<<t<<std::endl;
                certificate(x,masses,false);compared=true;
            }
            done=norm2(x[5],x[6]).l>6.25;
            if(done){
                if(close)require(compared && minDist>rational(639,10000).h);
                require(pairMin>rational(2,100000).h);
                certificate(x,masses,true);
            }
        }
        check_env();
        if(done){
            std::cout<<"leg="<<leg<<" steps="<<k<<" s="<<t<<" time="<<x[9]
                     <<" outer_dist2_lower="<<minDist<<" inner_dist_lower="<<pairMin<<std::endl;
            return;
        }
        double low=0,pairLow=0,yhigh=0;
        h=min(.25,h*1.125);
        if(close && leg==1){
            h=min(h,s1-t.h);
            if(t.h>141.96338)h=min(h,0.000001);
        }
        if(close && leg==2){
            if(t.h<0.15)h=min(h,.002);
            if(t.h<s2)h=min(h,s2-t.h);
        }
        for(;;){
            require(h>=1e-12);
            try{if(trial(x,masses,h,rem,low,pairLow,yhigh))break;}
            catch(int ex){if(ex!=1)throw;} // reject trial at a singular denominator
            h*=.75;
        }
        minDist=min(minDist,low);pairMin=min(pairMin,pairLow);
        ymax2=max(ymax2,yhigh);ymin2=max(ymin2,norm2(x[5],x[6]).l);
        s.advance(x,masses,h,rem);t=t+I(h);
        check_env();
    }
    throw 6;
}
int main(){
    static_assert(std::numeric_limits<double>::is_iec559 &&
                  std::numeric_limits<double>::digits==53);
    if(std::feclearexcept(FE_ALL_EXCEPT)!=0)return 2;
    if(std::fesetround(FE_UPWARD)!=0)return 2;
    volatile double x=1., y=1.e-20;
    if(!(x+y>x && x-y==x && std::sqrt(2.)*std::sqrt(2.)>=2))return 2;
    volatile double four=4., tiny=std::numeric_limits<double>::min();
    if(!(std::sqrt(four+y)>2 && tiny/2>0 && tiny/2+tiny/2==tiny))return 2;
    std::cout<<std::setprecision(17);
    try{
        I a=I(63)/I(65),b=I(16)/I(65);
        Box init{0,1,0,0,-I(128)/I(65),-I(63)/I(128),I(63)/I(16),0,0,0};
        for(bool close:{false,true}){
            std::cout<<(close?"Near the logged times":"Earlier switch, direct box")<<std::endl;
            Set s(init);solve(s,{a,b},1,close);switchPair(s,a,b,close);
            solve(s,{b,a},2,close);check_env();
        }
        std::cout<<"PASS"<<std::endl;
    }catch(int ex){std::cout<<"FAIL "<<ex<<std::endl;return 1;}
}
