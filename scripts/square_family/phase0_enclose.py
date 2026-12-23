# usage: phase0_enclose.py ORDER YAPPROX -> YLO YHI WLO WHI.  Proof: docs/SQUARE_FAMILY.md, Section 5.
# Rigorous starting box for the chi=0 orbit at a binary apocentre s=0.  Exact rationals + directed integer arithmetic only.
import sys
from fractions import Fraction as Q
from math import isqrt
import phase0_series as S
N,M=S.N,S.M;V,T,Phi=S.V,S.T,S.Phi;P,add,mul=S.P,S.add,S.mul
l1=lambda p:sum(map(abs,p.d.values()),Q(0))
# residuals: D(eps V)-2 eps^4 Phi = -eps^4 sum_{n>N-3} RHS_n eps^n ;  D Theta-1 = -sum_{k>M} tr_k eps^k   (truncated tables)
nphi=max(Phi)
def rhsT(n):
    r=P({k:2*v for k,v in Phi.get(n,P()).d.items()},0)
    for a in V:
        if n-a in V:r=add(r,mul(V[a],V[n-a]),-Q(1+n-a,2))
    return r
def trT(k):
    r=P({q:-v/2 for q,v in V[k].d.items()},V[k].o) if k in V else P()
    for b in T:
        if b and k-3-b in V:r=add(r,mul(V[k-3-b],T[b]),-Q(b,2))
    return r
for n in range(0,N-2):assert not add(rhsT(n),S.rhs(n,False),Q(-1)).d
RV={n+4:l1(rhsT(n)) for n in range(N-2,max(2*N,nphi)+1)}
c=Q(1)
for j in range(1,nphi//4+2):c=c*(Q(-3,2)-(j-1))/j
RV[nphi+8]=RV.get(nphi+8,Q(0))+2*abs(c)/Q(4)**(nphi//4+1)      # Taylor remainder of 2 eps^4 (1+x)^(-3/2), 0<=x<=eps^4/4
RT={k:l1(trT(k)) for k in range(M+1,N+M+4)}
def bounds(e): # e: rational upper bound for eps, y>=40; returns |v-v_app|, |theta-Theta_app| bounds
    assert e*e*40<=1
    dv=lambda x:sum((k+1)*l1(V[k])*x**k for k in V if k)
    assert dv(e)<1                                           # so d(v_app)/deps >= 2-1 > 0 : damping
    K=Q(200,199)                                             # dtheta <= K eps^-4 deps, from v>=1.99 eps
    D={k-3:K*r/(k-3) for k,r in RV.items() if r}             # |delta| <= sum D_p eps^p
    te=sum(k*l1(T[k])*e**(k+3) for k in T if k);assert te<Q(1,10)
    tau=sum(K*r*e**(k-3)/(k-3) for k,r in RT.items() if r)+sum(Q(1,2)*Q(11,10)*K*d*e**(p-4)/(p-4) for p,d in D.items())
    return sum(d*e**p for p,d in D.items()),tau
# fixed point intervals
U=1<<700
class I:
    def __init__(s,a,b):s.a=a;s.b=b
def fr(q):n=q.numerator*U;return I(n//q.denominator,-((-n)//q.denominator))
def ad(x,y):return I(x.a+y.a,x.b+y.b)
def ml(x,y):
    p=[x.a*y.a,x.a*y.b,x.b*y.a,x.b*y.b];return I(min(p)//U,-((-max(p))//U))
def inv(x):assert x.a>0;return I(U*U//x.b,-((-U*U)//x.a))
def ev(co,e): # sum co[k] e^k
    r=fr(Q(0));p=fr(Q(1));last=0
    for k in sorted(co):
        while last<k:p=ml(p,e);last+=1
        r=ad(r,ml(fr(co[k]),p))
    return r
def atn(n): # arctan(1/n) enclosure
    s=Q(0);j=0
    while True:
        t=Q(1,(2*j+1)*n**(2*j+1))
        if t<Q(1,1<<720):break
        s+=t if j%2==0 else -t;j+=1
    x=fr(s);return I(x.a-1,x.b+1)
a5,a239=atn(5),atn(239);pi=I(16*a5.a-4*a239.b,16*a5.b-4*a239.a)
v0={k+1:sum(V[k].d.values(),Q(0)) for k in V if not V[k].o};t0={k:sum(T[k].d.values(),Q(0)) for k in T if k and not T[k].o}
def Th(y): # Theta_app at y (integer in units 1/U), s=0
    r=isqrt(y*U);sq=I(r,r+1);e=inv(sq);yy=I(y,y);t=ml(ml(yy,sq),fr(Q(1,3)));return ad(I(-t.b,-t.a),ev(t0,e)),e
def box(ya):
    e=Q(1,isqrt(ya-1));B,tau=bounds(e);ta=fr(tau).b                       # valid for every y>=ya-1
    g=Th(int(ya)*U)[0].a/U
    k=-int(-g*2/3.141592653589793)                                         # Theta = pi k/2, k negative
    r0=isqrt(ya-1);assert r0*r0>=40 and k<0 and 2*r0**3*U<3*(-k)*pi.a      # theta(r0^2)>=-r0^3/3>pi k/2: the true apocentre has y>r0^2=e^-2
    tg=ml(pi,fr(Q(k,2)));lo,hi=(ya-1)*U,(ya+3)*U                           # Theta_app(.,0) strictly decreasing here
    assert Th(lo)[0].a-ta>tg.b and Th(hi)[0].b+ta<tg.a
    l,h=lo,hi
    while h-l>1:                                                           # largest y surely too small
        m=(l+h)//2
        if Th(m)[0].a-ta>tg.b:l=m
        else:h=m
    y1=l;l,h=lo,hi
    while h-l>1:
        m=(l+h)//2
        if Th(m)[0].b+ta<tg.a:h=m
        else:l=m
    y2=h;e=I(Th(y2)[1].a,Th(y1)[1].b);v=ev(v0,e);b=fr(B).b;return k,y1,y2,v.a-b,v.b+b,float(B),float(tau)
def dec(n,up,D=150):
    x=n*10**D;q=-((-x)//U) if up else x//U;s='-' if q<0 else '';q=abs(q);return s+str(q//10**D)+'.'+str(q%10**D).zfill(D)
if __name__=='__main__':
    k,y1,y2,va,vb,B,tau=box(int(sys.argv[2]))
    print(dec(y1,0),dec(y2,1),dec(-vb,0),dec(-va,1));print('k',k,'dv<=%.3g dtheta<=%.3g'%(B,tau),'width y %.3g v %.3g'%((y2-y1)/U,(vb-va)/U),file=sys.stderr)
