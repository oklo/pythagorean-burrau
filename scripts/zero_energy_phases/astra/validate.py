"""Integer interval certificate for the parabolic-pair unstable branches.
No floating point. See REPORT.md for the manifold tail and dynamical arguments.
Run with python3 -B validate.py.
"""
from math import isqrt

BITS = 192
S = 1 << BITS
M = 112       # order of unstable series
N = 14        # Taylor terms 0,...,N-1 + remainder term N
GRID = 256    # steps per u unit

def check(test, *msg):
    if not test:
        raise ArithmeticError(*msg)

def decimal(a, digits=12):
    a, sign = (a, '') if a >= 0 else (-a, '-')
    return sign + str(a//10**digits) + '.' + str(a%10**digits).zfill(digits)

class I:
    __slots__ = ('l','h')
    def __init__(self, l, h):
        if l > h:
            raise ArithmeticError("bad endpoints")
        self.l, self.h = l,h
    def __repr__(self):
        return '['+decimal(self.l*10**12//S)+', '+decimal(-((-self.h*10**12)//S))+']'
    def __add__(a,b):
        if type(b) is int:
            return I(a.l+b*S,a.h+b*S)
        return I(a.l+b.l,a.h+b.h)
    __radd__ = __add__
    def __neg__(a):
        return I(-a.h,-a.l)
    def __sub__(a,b):
        return a+(-b)
    def __rsub__(a,b):
        return (-a)+b
    def __mul__(a,b):
        if type(b) is int:
            if b >= 0: return I(a.l*b,a.h*b)
            return I(a.h*b,a.l*b)
        vals = a.l*b.l, a.l*b.h, a.h*b.l, a.h*b.h
        return I(min(vals)//S, -((-max(vals))//S))
    __rmul__ = __mul__
    def __truediv__(a,b):
        if type(b) is int:
            check(b>0)
            return I(a.l//b, -((-a.h)//b))
        check(b.l>0, "positive denominator required", b)
        return I((a.l*S)//(b.h if a.l>=0 else b.l),
                 -((-a.h*S)//(b.l if a.h>=0 else b.h)))
    def root(a):
        check(a.l>0, "positive radicand required", a)
        return I(isqrt(a.l*S),isqrt(a.h*S-1)+1)
    def interior(a,b):
        return b.l<a.l and a.h<b.h
    def hull(a,b):
        return I(min(a.l,b.l),max(a.h,b.h))
    def grow(a):
        return I(a.l-(a.h-a.l)//3-1,a.h+(a.h-a.l)//3+1)
    def width(a):
        return I(a.h-a.l,a.h-a.l)

one = I(S,S)
zero = I(0,0)
L = (3*one).root()/2
lam = (1+(19*one).root())/2

def convolution(a,b,n,first=0):
    return sum((a[j]*b[n-j] for j in range(first,n+1)),zero)

def power_term(q,B,n):
    # B=q^(-3/2), 2qB'=-3q'B
    return -sum(((2*n+j)*q[j]*B[n-j] for j in range(1,n+1)),zero)/(2*n*q[0])

def start(sign):
    # Coefficients already multiplied by w^n, at w=sign/32.
    # X=L+Y, q=X^2+1/4, B=q^(-3/2), F=2X(1-B).
    X,q,B = [L],[one],[one]
    for n in range(1,M+1):
        X.append(zero)                 # omit unknown term first
        q.append(convolution(X,X,n))
        B.append(power_term(q,B,n))
        F = -2*convolution(X,B,n)
        c = one*sign/32 if n==1 else F/((lam*n)*(lam*n)-lam*n-9*one/2)
        X[n] = c
        q[n] += 2*L*c
        B[n] -= 3*L*c
    # Check the majorant used to justify the tails, in the l1 norm at 1/16.
    rho=one/8
    D=1-2*L*rho-rho*rho
    major=2*((L+rho)*(one/(D*D.root())-1)-3*L*L*rho)
    gap=4*lam*lam-2*lam-9*one/2
    check((one/16+major/gap).h<rho.l,major,gap)
    tail=I(-S,S)/(8*(1<<(M+1)))
    x=sum(X)+tail
    p=lam*(sum(j*c for j,c in enumerate(X))+(M+1)*tail)
    check((sign*(x-L)).l>0 and (sign*p).l>0)
    return x,p-2*x    # u=-1, v=dz/dt

def tube(u,z,v,h):
    # Strict interval Picard inclusion on the entire closed time step.
    dt=zero.hull(h)
    U=u+dt
    r=U*U
    Z,V=z,v
    for attempt in range(12):
        q=Z*Z+r*r/4
        Z1=z+dt*r*V
        V1=v-dt*2*r*Z/(q*q.root())
        if Z1.interior(Z) and V1.interior(V):
            return U,Z,V,q
        Z,V=z.hull(Z1).grow(),v.hull(V1).grow()
    raise ArithmeticError("no tube",u,z,v)

def jet(u,z,v,order):
    # normalized Taylor coefficients at an arbitrary (possibly boxed) base.
    # z_u=u^2 v, v_u=-2u^2 z B, q=z^2+u^4/4
    r=[u*u,2*u,one]+[zero]*order
    Z,V,Q,B,ZB=[z],[v],[],[],[]
    for n in range(order):
        q=convolution(Z,Z,n)
        if n<=4: q+=convolution(r,r,n)/4
        Q.append(q)
        B.append(one/(q*q.root()) if n==0 else power_term(Q,B,n))
        ZB.append(convolution(Z,B,n))
        Z.append(convolution(r,V,n)/(n+1))
        V.append(-2*convolution(r,ZB,n)/(n+1))
    return Z,V

def horner(coeffs,rem,h):
    for c in reversed(coeffs):
        rem=c+h*rem
    return rem

def run(sign):
    print("branch", '+' if sign==1 else '-')
    z,v=start(sign)
    print("u=-1   z",z,"v",v)
    h=one/GRID
    check(h.l==h.h and GRID%4==0)
    stop=GRID//2 if sign==1 else 3*GRID//4
    qmin=S
    for i in range(-GRID,stop):
        u=i*h
        U,Z,V,q=tube(u,z,v,h)
        qmin=min(qmin,q.l)
        if sign==1:
            check(V.h<0, "lost monotonicity",i)
        a,b=jet(u,z,v,N-1)
        c,d=jet(U,Z,V,N)
        z,v=horner(a,c[N],h),horner(b,d[N],h)
        if i+1==0:
            print("u=0    z",z,"v",v)
            check((sign*z).l>0)
    print("steps",GRID+stop,"min tube q lower bound", I(qmin,qmin))
    print("u="+str(stop)+"/"+str(GRID),"z",z,"v",v)
    if sign==1:
        check(v.h<0 and z.h<0)
        H=v*v/2-2*one/(-z)
        print("H",H,"v negative on every step")
        check(H.l>0)
    else:
        u=stop*h
        x=z/(u*u)
        p=u*v-2*x
        energy=p*p/2-x*x-2*one/(x*x+one/4).root()
        print("x",x,"d x/d log u",p,"energy",energy)
        check(x.l>0 and x.h<L.l and energy.h<-11*S//4)
    print("PASS")

if __name__=='__main__':
    print("bits",BITS,"manifold order",M,"Taylor remainder order",N,"step 1/",GRID)
    run(1)
    run(-1)
