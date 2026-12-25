// Compile as C++17, IEEE binary64 round to nearest, no fast math or contraction.
// c++ -std=c++17 -O3 -ffp-contract=off window.cpp -o window
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <cassert>
#include <limits>
static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits==53);
#ifdef NDEBUG
#error Assertions required
#endif
using namespace std;
struct I {
    double l,h;
    I(double v=0):l(v),h(v){}
    I(double a,double b):l(a),h(b){}
};
const double eps=0x1p-51;
double up(double a){assert(isfinite(a) && fabs(a)<1e290);return a+(eps*fabs(a)+1.e-200);}
double dn(double a){assert(isfinite(a) && fabs(a)<1e290);return a-(eps*fabs(a)+1.e-200);}
I operator+(I a,I b){return I(dn(a.l+b.l),up(a.h+b.h));}
I operator-(I a){return I(-a.h,-a.l);}
I operator-(I a,I b){return a+(-b);}
I operator*(I a,I b){
    double c=a.l*b.l,d=a.l*b.h,e=a.h*b.l,f=a.h*b.h;
    return I(dn(min(min(c,d),min(e,f))),up(max(max(c,d),max(e,f))));
}
I operator/(I a,I b){assert(b.l>0);return a*I(dn(1/b.h),up(1/b.l));}
I sqroot(I a){assert(a.l>0);return I(dn(sqrt(a.l)),up(sqrt(a.h)));}
double normI(I x){return max(fabs(x.l),fabs(x.h));}
I sym(double a){return I(-a,a);}
I pi(3.141592653589793,3.141592653589794);
const int P=2048, D=12;
struct Rjet { I r[D+1]; } tableR[P];
void prepare(){
    for(int i=0;i<P;i++){
        I x=pi*(2*(i>=P/2?i-P:i))/P;
        I c=1,s=x,u=1,v=x;
        for(int k=1;k<=20;k++){
            u=-u*x*x/((2*k-1)*2*k); v=-v*x*x/(2*k*(2*k+1)); c=c+u;s=s+v;
        }
        I *r=tableR[i].r;
        r[0]=(1+c+sym(1.e-26))*0.5;r[1]=-s+sym(1.e-26);
        r[2]=1-2*r[0];
        for(int k=3;k<=D;k++) r[k]=-4*r[k-2]/(k*(k-1));
    }
}
struct State{I z,v;};
I conv(int k,I *a,I *b){
    I c=a[0]*b[k];
    for(int j=1;j<=k;j++) c=c+a[j]*b[k-j];
    return c;
}
// return Taylor polynomial excluding constant or just last term
State jet(State st,I *r,I h,bool last,I* dfout=nullptr){
    I z[D+1],v[D+1],q[D],g[D],rz[D];
    z[0]=st.z;v[0]=st.v;
    for(int k=0;k<D;k++){
        q[k]=conv(k,z,z)+0.25*conv(k,r,r);
        if(!k) g[k]=1/(q[0]*sqroot(q[0]));
        else{
            I c=0;
            for(int i=1;i<=k;i++) c=c+(2*k+i)*q[i]*g[k-i];
            g[k]=-c/(2*k*q[0]);
        }
        rz[k]=conv(k,r,z);
        z[k+1]=conv(k,r,v)/(k+1);
        v[k+1]=-2*conv(k,rz,g)/(k+1);
        if(k==0 && !last){
            double m=(st.z.l+st.z.h)*0.5;
            assert(m>=st.z.l && m<=st.z.h);
            I Q=I(m)*m+0.25*r[0]*r[0];
            I df= -2*r[0]*(0.25*r[0]*r[0]-2*z[0]*z[0])*g[0]/q[0];
            v[1]=-2*r[0]*m/(Q*sqroot(Q))+df*(st.z-m);
        }
    }
    // The optional output supplies the linearized field along the jet.
    if(dfout){
        I w[D];
        // d(-2*r*z*g)/dz = -2*r*W, Q W = (Q-3 z^2)*g.
        for(int k=0;k<D;k++){
            I tmp=conv(k,q,g);
            for(int j=0;j<=k;j++) tmp=tmp-3*conv(j,z,z)*g[k-j];
            for(int j=1;j<=k;j++) tmp=tmp-q[j]*w[k-j];
            w[k]=tmp/q[0];
            dfout[k]=-2*conv(k,r,w);
        }
    }
    I a=last?z[D]:I(),b=last?v[D]:I();
    for(int k=D-1;k>0;k--){
        a=a*h+(last?I():z[k]);b=b*h+(last?I():v[k]);
    }
    return {a*h,b*h};
}
// Columns of the derivative of the step polynomial, using the linearized ODE.
State varjet(I *r,I h,I *df,State init){
    I z[D],v[D];z[0]=init.z;v[0]=init.v;
    for(int k=1;k<D;k++){
        z[k]=conv(k-1,r,v)/k;
        v[k]=conv(k-1,df,z)/k;
    }
    I a=z[D-1],b=v[D-1];
    for(int k=D-2;k>=0;k--){a=a*h+z[k];b=b*h+v[k];}
    return {a,b};
}
// Coordinates are relative to (a,b),(-b,a), with no unit-length assumption.
struct Frame {
    State c; double a,b;
    I x,y;
    State box()const {return {c.z+a*x-b*y,c.v+b*x+a*y};}
};
double mid(I a){return (a.l+a.h)*0.5;}
Frame makeFrame(State c, double a,double b,I x,I y){
    double z=mid(c.z),v=mid(c.v);
    I den=I(a)*a+I(b)*b;
    x=x+(a*(c.z-z)+b*(c.v-v))/den;
    y=y+(a*(c.v-v)-b*(c.z-z))/den;
    return {{z,v},a,b,sym(normI(x)),sym(normI(y))};
}
Frame rotateFrame(Frame f, I *r,I h,State rem){
    I df[D];
    jet(f.box(),r,h,false,df);
    State u=varjet(r,h,df,{f.a,f.b});
    State w=varjet(r,h,df,{-f.b,f.a});
    double a=mid(u.z), b=mid(u.v);
    double d=sqrt(a*a+b*b);
    assert(d>0);
    a/=d;b/=d;
    I den=I(a)*a+I(b)*b;
    I x=((a*u.z+b*u.v)*f.x+(a*w.z+b*w.v)*f.y)/den;
    I y=((a*u.v-b*u.z)*f.x+(a*w.v-b*w.z)*f.y)/den;
    auto dc=jet(f.c,r,h,false);
    return makeFrame({f.c.z+dc.z+rem.z,f.c.v+dc.v+rem.v},a,b,x,y);
}

long long steps;
struct Path{State x; I growth;};
bool advance(Path &p,int i,int n,Frame *frame=nullptr){
    auto [z,v]=p.x;
    I *r=tableR[(i%P+P)%P].r;
    I h=pi*n/P;
    I R[D+1]; R[0]=r[0]+sym(h.h);R[0].l=max(0.,R[0].l);R[0].h=min(1.,R[0].h);
    R[1]=r[1]+sym((2*h).h); R[2]=1-2*R[0];
    for(int k=3;k<=D;k++) R[k]=-4*R[k-2]/(k*(k-1));
    double rad=(h*(normI(v)+0.2)).h;
    for(int j=0;j<5;j++){
        I Z=z+sym(rad),q=Z*Z+0.25*R[0]*R[0];
        if(q.l<=0.00011 || normI(Z)>101) return false;
        I dv=h*R[0]*2/q;
        I V=v+sym(dv.h);
        double needed=(h*R[0]*normI(V)).h;
        if(normI(V)>120) return false;
        if(rad<=needed){rad=(needed*I(1.125)).h;continue;}
        I far=q-0.000001;
        I G=p.growth+h*R[0]*max(1.,(2/(far*sqroot(far))).h);
        if(G.h>240) return false;
        auto a=jet(p.x,r,h,false), b=jet({Z,V},R,h,true);
        if(normI(b.z)>1e-9 || normI(b.v)>1e-9)return false;
        State out{z+a.z+b.z,v+a.v+b.v};
        if(!(normI(out.z)<100 && normI(out.v)<100))return false;
        if(frame){
            *frame=rotateFrame(*frame,r,h,b);
            out=frame->box();
        }
        p={out,G};steps++;return true;
    }
    return false;
}
int CYC,GRID;
I cubeRoot(I X){
    // certify both endpoints by cubing
    double l=cbrt(X.l)-1.e-11,h=cbrt(X.h)+1.e-11;
    assert((I(l)*l*l).h<X.l && (I(h)*h*h).l>X.h);
    return I(l,h);
}
Path start(I a){
    I w=cubeRoot(1.5*pi*(CYC+a));w=w*w;
    assert(w.l>(CYC==64?44:28));
    I c=I(5)/64;
    I z=-w-c/w+sym(CYC==64?1.7e-7:9.e-7), v=(2/sqroot(w))*(1-c/(w*w))+sym(CYC==64?4.e-9:5.e-8);
    Path p={{z,v},0};
    for(int i=-CYC*P;i<0;){
        int n=i<-2*P?128:32;
        while(!advance(p,i,n)){n/=2;assert(n>0);}
        i+=n;
        assert(i<=0);
    }
    return p;
}
Path nodes[1001];
double maxG=0; int accepted=0;
bool certify(int k,I lo,I hi){
    auto bound=[&](I State::*f){
        I A=nodes[k-1].x.*f,B=nodes[k].x.*f,C=nodes[k+1].x.*f;
        I t(lo.l,hi.h);
        return I((B+t*(B-A)).l,(B+t*(C-B)).h)+sym(1e-8);
    };
    Path p={{bound(&State::z),bound(&State::v)},0};
    Frame f=makeFrame(p.x,1,0,0,0);
    if(CYC==64)p.x=f.box();
    for(int i=0;i<3*P;){
        int n=32;
        auto [z,v]=p.x;
        if(z.l>.6 && v.l>0 && (v*v*0.5-2/z).l>.0001){
            maxG=max(maxG,p.growth.h);accepted++;return true;
        }
        if(z.h-z.l>0.5 || v.h-v.l>1.)return false;
        while(!advance(p,i,n,CYC==64?&f:nullptr)){n/=2;if(!n)return false;}
        i+=n;
    }
    return false;
}
bool cover(int k,double lo,double hi,int d){
    if(certify(k,lo,hi))return true;
    if(d==0) return false;
    double m=(lo+hi)/2;
    return cover(k,lo,m,d-1) && cover(k,m,hi,d-1);
}
bool prove(int l,int h,int grid,int cycles){
    GRID=grid;CYC=cycles;
    steps=0;maxG=0;accepted=0;
    for(int k=l-1;k<=h;k++){
        nodes[k]=start(I(k)/GRID);
        if(k%10==0){
            auto [z,v]=nodes[k].x;
            printf("node %d %.8g %.8g widths %.4g %.4g G %.2f\n",k,z.l,v.l,z.h-z.l,v.h-v.l,nodes[k].growth.h); fflush(stdout);
        }
    }
    int ok=0;
    for(int k=l;k<h;k++){
        bool good=cover(k,0,1,14);
        ok+=good;
        if(!good || k%5==4) {printf("%d %s total boxes %d G %.3f steps %lld\n",k,good?"OK":"FAIL",accepted,maxG,steps);fflush(stdout);}
    }
    printf("passed %d of %d, %d boxes, G %.3f, steps %lld\n",ok,h-l,accepted,maxG,steps);
    return ok==h-l;
}

int main(){
    prepare();
    if(!prove(94,184,200,32))return 1;
    if(!prove(300,365,1000,64))return 1;
    puts("Both closed windows certified.");
}
