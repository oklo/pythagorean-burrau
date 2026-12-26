"""Integer interval check, Python 3. No external packages. Run without -O."""
from math import isqrt
import sys
if not __debug__: raise RuntimeError("assertions required")
S=10**50
def display(a):
    return ('-' if a<0 else '')+str(abs(a)//S)+'.'+str(abs(a)%S).zfill(50).rstrip('0')
class I:
    __slots__=('l','u')
    def __init__(x,l,u=None):
        x.l=l
        x.u=l if u is None else u
        assert type(x.l)==type(x.u)==int and x.l<=x.u
    def __repr__(x):
        return '['+display(x.l)+','+display(x.u)+']'
    def __add__(x,y):
        if type(y)==int: return I(x.l+y*S,x.u+y*S)
        if type(y)!=I:return NotImplemented
        return I(x.l+y.l,x.u+y.u)
    __radd__=__add__
    def __neg__(x):return I(-x.u,-x.l)
    def __sub__(x,y):return x+-y
    def __rsub__(x,y):return -x+y
    def __mul__(x,y):
        if type(y)==int:
            if y>=0:return I(x.l*y,x.u*y)
            return I(x.u*y,x.l*y)
        if type(y)!=I:return NotImplemented
        a,b,c,d=x.l*y.l,x.l*y.u,x.u*y.l,x.u*y.u
        return I(min(a,b,c,d)//S,-(-max(a,b,c,d)//S))
    __rmul__=__mul__
    def __truediv__(x,y):
        if type(y)==int:
            assert y>0
            return I(x.l//y,-(-x.u//y))
        if type(y)!=I:return NotImplemented
        assert y.l*y.u>0
        return x*I(S*S//y.u,-(-S*S//y.l))
    def __rtruediv__(x,y):return I(y*S)/x
    def sqrt(x):
        assert x.l>=0
        return I(isqrt(x.l*S),isqrt(x.u*S)+1)
    def mag(x):return max(-x.l,x.u)
O=I(0)
U=I(S)
def atan_inv(q):
    # alternating series through k=49, next term positive
    return sum((-1)**k*U/((2*k+1)*q**(2*k+1)) for k in range(50))+I(0,1)
HALFPI=8*atan_inv(5)-2*atan_inv(239)
def indices(d):
    return [(i,n-i) for n in range(d+1) for i in range(n+1)]
C=(0,0)
X=(1,0)
Y=(0,1)
def tables(d):
    global keys,split
    keys=indices(d)
    split={(i,j):[((a,b),(i-a,j-b)) for a in range(i+1) for b in range(j+1)] for i,j in keys}
def power(q):
    assert q.l>0
    return U/(q*q.sqrt())
def jets(A,order):
    # Ordinary polynomial coefficients; truncated total spatial degree d, time degree order
    z=[A[0]];v=[A[1]];c=[A[2]];s=[A[3]]
    r=[];q=[];p=[];b=[]
    for n in range(order):
        c.append(-s[n]/(n+1));s.append(c[n]/(n+1))
        r.append(sum(c[i]*c[n-i] for i in range(n+1)))
        q.append({});p.append({});b.append({})
        for k in keys:
            Q=sum(z[i][a]*z[n-i][e] for a,e in split[k] for i in range(n+1))
            if k==C: Q+=sum(r[i]*r[n-i] for i in range(n+1))/4
            q[n][k]=Q
            m=n+sum(k)
            if m==0: p[n][k]=power(Q)
            else:
                # 2q E p = -3 p E q, E=Euler derivative in all three variables
                p[n][k]=sum((-(2*m+i+sum(a)))*q[i][a]*p[n-i][e]
                            for a,e in split[k] for i in range(n+1) if i or a!=C)/(2*m*q[0][C])
            b[n][k]=sum(r[i]*z[n-i][k] for i in range(n+1))
        z.append({k:sum(r[i]*v[n-i][k] for i in range(n+1))/(n+1) for k in keys})
        v.append({k:-2*sum(b[i][a]*p[n-i][e] for a,e in split[k] for i in range(n+1))/(n+1) for k in keys})
    return z,v,c,s
def flat(A):
    return [d[k] for d in A[:2] for k in keys]+list(A[2:])
def build(a):
    n=len(keys)
    return dict(zip(keys,a[:n])),dict(zip(keys,a[n:2*n])),a[-2],a[-1]
def col(J,n):
    return flat([j[n] for j in J])
def tube(A,h):
    a=flat(A)
    w=[max(S//10**8,2*x.mag()*h.u//S) for x in a]
    for _ in range(40):
        y=[x+I(-t,t) for x,t in zip(a,w)]
        B=build(y)
        f=col(jets(B,1),1)
        m=[(t.mag()*h.u)//S+1 for t in f]
        if all(t<u for t,u in zip(m,w)):return B
        w=[u if t<u else t+t//4+1 for t,u in zip(m,w)]
    raise ValueError('tube')
def flow(lo,hi,d,N,M):
    tables(d)
    z=dict.fromkeys(keys,O)
    v=dict.fromkeys(keys,O)
    v[C]=I(lo,hi)
    if d:z[X]=v[Y]=U
    A=z,v,U,O
    h=HALFPI/N
    minq=S
    for j in range(N):
        B=tube(A,h)
        Z,V,c,s=B
        assert V[C].l>0 or Z[C].l>0
        q=Z[C]*Z[C]+c*c*c*c/4
        minq=min(minq,q.l)
        assert q.l>S//10
        J=jets(A,M-1)
        val=col(jets(B,M),M)
        for n in range(M-1,-1,-1):
            val=[x+h*y for x,y in zip(col(J,n),val)]
        A=build(val)
    print('half period, v0',I(lo,hi),'d',d,'min q >=',display(minq))
    print('  z',A[0][C],'v',A[1][C],flush=True)
    assert A[2].l<=0<=A[2].u and A[3].l<=S<=A[3].u
    return A[:2]

def check(N,M):
    print('steps',N,'Taylor order incl remainder',M)
    lo,hi=[n*(S//10**12) for n in (2106169425772,2106169425774)]
    assert flow(lo,lo,0,N,M)[1][C].u<0
    assert flow(hi,hi,0,N,M)[1][C].l>0
    A,B=flow(lo,hi,3,N,M)
    print('DP',A[X],A[Y],B[X],B[Y])
    assert 84851*S < 100000*A[C].l <= 100000*A[C].u < 84853*S
    assert 26299*S < 10000*B[Y].l <= 10000*B[Y].u < 26301*S
    A[C]=B[C]=O
    normalform(A,B)

class ZI:
    def __init__(z,x,y=O):z.x=x;z.y=y
    def __repr__(z):return str(z.x)+'+i'+str(z.y)
    def conj(z):return ZI(z.x,-z.y)
    def __add__(z,w):
        if not isinstance(w,ZI):w=ZI(w)
        return ZI(z.x+w.x,z.y+w.y)
    __radd__=__add__
    def __neg__(z):return ZI(-z.x,-z.y)
    def __sub__(z,w):return z+-w
    def __rsub__(z,w):return -z+w
    def __mul__(z,w):
        if not isinstance(w,ZI):return ZI(z.x*w,z.y*w)
        return ZI(z.x*w.x-z.y*w.y,z.x*w.y+z.y*w.x)
    __rmul__=__mul__
    def __truediv__(z,w):
        if not isinstance(w,ZI):return ZI(z.x/w,z.y/w)
        return z*w.conj()/(w.x*w.x+w.y*w.y)

def mul(a,b):
    return {k:sum(a[i]*b[j] for i,j in split[k]) for k in keys}
def poly(**kwargs):
    d=dict.fromkeys(keys,O)
    d[X]=kwargs.get('x',O)
    d[Y]=kwargs.get('y',O)
    d[C]=kwargs.get('c',O)
    return d
def compose(p,x,y):
    m={C:poly(c=U)}
    for i,j in keys[1:]:
        m[i,j]=mul(x,m[i-1,j]) if i else mul(y,m[0,j-1])
    return {k:sum(p[a]*m[a][k] for a in keys) for k in keys}
def normalform(A,B):
    # DP inverse using exact determinant 1. Solve P(u,v)=R P(x,y) degree by degree.
    u=poly();v=poly()
    for n in range(1,4):
        a=compose(A,u,v);b=compose(B,u,v)
        for k in keys:
            if sum(k)==n:
                c=A[k]-a[k];d=-B[k]-b[k]
                u[k]=B[Y]*c-A[Y]*d
                v[k]=A[X]*d-B[X]*c
    # -R applied to result
    f={k:-u[k] for k in keys};g=v
    tr=f[X]+g[Y]
    print('folded matrix',f[X],f[Y],g[X],g[Y])
    print('trace',tr)
    assert -1821*S < 1000*tr.l <= 1000*tr.u < -1819*S
    rho=ZI(tr/2,(1-tr*tr/4).sqrt())
    beta=(rho-f[X])/f[Y]
    print('eigenvalue',rho,'beta',beta)
    # x=w+W, y=beta w+conj(beta) W; W=conj(w)
    x=poly(x=U,y=U);y=poly(x=beta,y=beta.conj())
    F=compose(f,x,y); G=compose(g,x,y)
    P={k:(G[k]-beta.conj()*F[k])/(beta-beta.conj()) for k in keys}
    H=poly(x=rho*0)
    for k in keys:
        if sum(k)==2:
            den=ZI(U)
            for _ in range(k[0]):den=den*rho
            for _ in range(k[1]):den=den*rho.conj()
            H[k]=P[k]/(den-rho)
    # add the identity to the quadratic correction
    H[X]=ZI(U)
    K={(j,i):a.conj() if type(a)==ZI else a for (i,j),a in H.items()}
    D=compose(P,H,K)[2,1]/rho
    print('resonant coefficient / eigenvalue',D)
    assert D.x.l<=0<=D.x.u and -197*S < 1000*D.y.l <= 1000*D.y.u < -195*S
    print('PASS')
if __name__=='__main__':
    check(*(map(int,sys.argv[1:]) if len(sys.argv)>1 else (128,16)))
