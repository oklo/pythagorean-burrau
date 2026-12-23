# formal series of the incoming parabolic curve: v=eps*V(eps,s), theta=-eps^-3/3+T(eps,s), eps=y^-1/2
# D = 4 d/dLambda + (1/2) eps^4 V d/deps ;  D(eps V)=2 eps^4 Phi ; D theta=1.  Coeffs: Laurent in e^{is}; odd functions carry an implicit i
from fractions import Fraction as Q
import sys
N=int(sys.argv[1])
class P: # d: exponent->Q , o: parity (1 = odd, implicit factor i)
    __slots__=('d','o')
    def __init__(s,d=None,o=0):s.d={k:v for k,v in (d or {}).items() if v};s.o=o
def add(a,b,c=Q(1)):
    if not b.d:return a
    if not a.d:return P({k:c*v for k,v in b.d.items()},b.o)
    assert a.o==b.o;r=dict(a.d)
    for k,v in b.d.items():r[k]=r.get(k,0)+c*v
    return P(r,a.o)
def mul(a,b):
    r={}
    for i,x in a.d.items():
        for j,y in b.d.items():r[i+j]=r.get(i+j,0)+x*y
    if a.o and b.o:r={k:-v for k,v in r.items()}
    return P(r,(a.o+b.o)%2)
W=P({0:Q(1),1:Q(1,2),-1:Q(1,2)})          # 1+cos s
def mean(a):return mul(a,W).d.get(0,Q(0)) if not a.o else Q(0)     # mean in Lambda
def integ(a): # primitive of a*(1+cos s)/4 in s, zero s-constant
    b=mul(a,W);assert not b.d.get(0,0),b.d.get(0)
    # int e^{iks}=e^{iks}/(ik) = -i e^{iks}/k ; even->odd: factor i * (-1/k); odd (i c): i*c/(ik)=c/k
    return P({k:(v/k if b.o else -v/k)/4 for k,v in b.d.items() if k},1-b.o)
r2=mul(mul(W,W),P({0:Q(1,4)}))
Phi={0:P({0:Q(1)})};x=P({0:Q(1)});c=Q(1)
for n in range(1,N//4+3):
    c=c*(Q(-3,2)-(n-1))/n;x=mul(x,mul(r2,P({0:Q(1,4)})));Phi[4*n]=P({k:c*v for k,v in x.d.items()})
def setmean(a,m):return add(a,P({0:m-mean(a)})) if m!=mean(a) else a
V={0:P({0:Q(2)})}
def rhs(n,skip): # [2Phi - V(V+eps V')/2]_n ; skip terms with V_n when it is unknown
    r=P({k:2*v for k,v in Phi.get(n,P()).d.items()},0)
    for a in V:
        b=n-a
        if b in V and not(skip and (a==n or b==n)):r=add(r,mul(V[a],V[b]),-Q(1+b,2))
    return r
for k in range(1,N+1):
    # oscillating part from RHS_{k-3}, mean from solvability of RHS_k
    osc=integ(rhs(k-3,False)) if k>=3 else P()
    V[k]=osc
    m=mean(rhs(k,True))/(k+2) if k%2==0 else Q(0)
    V[k]=setmean(osc,m)
T={0:P()}
def tr(k,skip):
    r=P({q:-v/2 for q,v in V.get(k,P()).d.items()},V.get(k,P()).o) if k else P()
    for b in T:
        a=k-3-b
        if b and a in V and not(skip and b==k-3):r=add(r,mul(V[a],T[b]),-Q(b,2))
    return r
M=N-3
for k in range(1,M+1):
    osc=integ(tr(k,False));T[k]=osc
    if k%2==1:
        m=mean(tr(k+3,True))/k;T[k]=setmean(osc,m)   # -(V0/2) b T_b = -b T_b must cancel the mean
if __name__=='__main__':
    print('T1',T[1].d,'T5mean',mean(T[5]),'expect',Q(75,163840)-Q(945,819200),'V4',V[4].d)
    for k in range(1,M+1):
        v0=sum(V[k].d.values()) if not V[k].o else 0;t0=sum(T[k].d.values()) if not T[k].o else 0
        if k%4==0 or k%4==1:print(k,'V(0)=%.4g T(0)=%.4g |V|1=%.3g |T|1=%.3g deg %d'%(float(v0),float(t0),float(sum(map(abs,V[k].d.values()))),float(sum(map(abs,T[k].d.values()))),max(V[k].d,default=0)))
