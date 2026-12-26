"""Independent validated computation. Python 3, no imports of submitted code.
Dyadic balls, rational independent variable on each half, univariate time
series on an expression graph. Four directional variational systems give
the full-period jet by polarization. Real-coordinate homological solves.
"""
import sys
from math import isqrt
if not __debug__:
    raise RuntimeError("Use assertions")
BITS = 152
UNIT = 1 << BITS

def fraction(num, den):
    assert den > 0
    mid, rem = divmod(num * UNIT, den)
    return Ball(mid, int(rem != 0))

class Ball:
    __slots__ = ("m","r")
    def __init__(self,m,r=0):
        self.m, self.r = m, r
    def absmax(self):
        return abs(self.m)+self.r
    def __neg__(a):
        return Ball(-a.m,a.r)
    def __add__(a,b):
        return Ball(a.m+b.m,a.r+b.r)
    def __sub__(a,b):
        return Ball(a.m-b.m,a.r+b.r)
    def __mul__(a,b):
        rad = abs(a.m)*b.r + a.r*b.absmax()
        return Ball((a.m*b.m)>>BITS, (rad>>BITS)+2)
    def over(a,k):
        assert k>0
        return Ball(a.m//k, a.r//k+2)
    def inv(a):
        assert a.m>a.r
        return hull(UNIT**2//(a.m+a.r), 1+UNIT**2//(a.m-a.r))
    def root(a):
        assert a.m>a.r
        return hull(isqrt(UNIT*(a.m-a.r)), 1+isqrt(UNIT*(a.m+a.r)))
    def between(a,x,y,den=1):
        return x*UNIT < den*(a.m-a.r) and den*(a.m+a.r)<y*UNIT
    def __str__(a):
        k=23
        def show(n):
            return ('-' if n<0 else '')+str(abs(n)//10**k)+'.'+str(abs(n)%10**k).zfill(k)
        return '['+show((a.m-a.r)*10**k//UNIT)+', '+show(-((-a.r-a.m)*10**k//UNIT))+']'
    __repr__=__str__

def hull(lo,hi):
    assert lo<=hi
    return Ball((lo+hi)//2,(hi-lo+1)//2)

zero,one = Ball(0),Ball(UNIT)

# Each operation creates a series node after its operands. Lists hold
# ordinary power coefficients, with a clean slate for each evaluation.
class Series:
    def __init__(self,op=None,x=None,y=None):
        self.v=[]
        if op is not None:
            ops.append((self.v, op, x.v, None if y is None else y.v))
    def __add__(a,b): return Series('+',a,b)
    def __mul__(a,b): return Series('*',a,b)
    def reciprocal(a): return Series('inv',a)
    def rs(a): return Series('sqrt',a)
    def scale(a,k): return Series(k,a)

def product(x,y,n,start=0,stop=None):
    # One coefficient. Accumulate raw integers, round only once.
    if stop is None: stop=n+1
    m=r=0
    for i in range(start,stop):
        a,b=x[i],y[n-i]
        m+=a.m*b.m
        r+=abs(a.m)*b.r+a.r*(abs(b.m)+b.r)
    return Ball(m>>BITS,(r>>BITS)+2)

def setup(ndir,depth):
    global ops,inputs,field,denom
    ops=[]
    inputs=[Series() for _ in range(2+2*ndir*depth)]
    u,unit=Series(),Series()
    z,v=inputs[:2]
    d=u*u
    g=(unit+d).reciprocal()
    cos=(unit+d.scale(-1))*g
    r=cos*cos
    speed=(r*g).scale(2)
    denom=z*z+(r*r).scale((1,4))
    iq=denom.reciprocal()
    base=(speed*iq*iq.rs()).scale(-2)
    field=[speed*v,base*z]
    w=z*iq
    p=z*w
    f1=base*(unit+p.scale(-3))
    f2=base*w*(p.scale(15)+unit.scale(-9)).scale((1,2))
    f3=base*iq*(unit.scale(-3)+p.scale(30)+ (p*p).scale(-35)).scale((1,2))
    for k in range(ndir):
        rest=inputs[2+2*k*depth:]
        a,b=rest[0:2]
        field.extend([speed*b, f1*a])
        if depth==3:
            c,e,h,l=rest[2:6]
            aa=a*a
            field.extend([speed*e,f1*c+f2*aa,speed*l,f1*h+(f2*a*c).scale(2)+f3*aa*a])
    return u,unit

def expansion(variables,u0,du,state,count):
    u,unit=variables
    u.v[:]=[u0,du]+[zero]*count
    unit.v[:]=[one]+[zero]*count
    for node,value in zip(inputs,state):
        node.v[:]=[value]
    for out,op,x,y in ops:
        out.clear()
    for n in range(count):
        for out,op,x,y in ops:
            if op=='*':
                val=product(x,y,n)
            elif op=='+':
                val=x[n]+y[n]
            elif op=='inv':
                val=-product(x,out,n,1)*out[0] if n else x[0].inv()
            elif op=='sqrt':
                val=(x[n]-product(out,out,n,1,n))*out[0].inv().over(2) if n else x[0].root()
            elif type(op)==int:
                val=Ball(x[n].m*op, x[n].r*abs(op))
            else:
                assert op[0]==1
                val=x[n].over(op[1])
            out.append(val)
        for a,b in zip(inputs,field):
            a.v.append(b.v[n].over(n+1))
    return [a.v.copy() for a in inputs]

def advance(values,reverse,ndir,depth,steps,order):
    variables=setup(ndir,depth)
    low_q=UNIT
    for index in range(steps):
        # local time increases from 0 to 1/steps for BOTH halves.
        # u=tan(psi/2) on first, tan((pi-psi)/2) on second.
        left=steps-index if reverse else index
        slope=-one if reverse else one
        center=fraction(left,steps)
        right=center+slope.over(steps)
        span=hull(min(center.m-center.r,right.m-right.r),max(center.m+center.r,right.m+right.r))
        coeff=expansion(variables,center,slope,values,order-1)
        widths=[2*t[1].absmax()//steps+UNIT//10**9 for t in coeff]
        for trial in range(25):
            enclosure=[Ball(a.m,a.r+pad) for a,pad in zip(values,widths)]
            rates=expansion(variables,span,slope,enclosure,1)
            needed=[t[1].absmax()//steps+1 for t in rates]
            if all(want<pad for want,pad in zip(needed,widths)):
                break
            widths=[max(pad,2*want) for want,pad in zip(needed,widths)]
        else:
            raise ArithmeticError("no tube")
        z,v=enclosure[:2]
        if not reverse:
            assert z.m>z.r or v.m>v.r
        q=denom.v[0]
        low_q=min(low_q,q.m-q.r)
        assert 10*low_q>UNIT
        remain=expansion(variables,span,slope,enclosure,order)
        # Direct sum with denominator steps**j. Per-component
        # Lagrange remainder at an unknown point of this interval.
        values=[]
        for row,bounds in zip(coeff,remain):
            final=row[0]
            for j in range(1,order):
                final=final+row[j].over(steps**j)
            values.append(final+bounds[order].over(steps**order))
    print('  q lower (floor, /10^6)',low_q*10**6//UNIT,'end z,v',values[:2],flush=True)
    return values

# Complex vectors use pairs of real dyadic balls.
class Pair:
    def __init__(self,re,im=zero): self.re,self.im=re,im
    def star(a): return Pair(a.re,-a.im)
    def __add__(a,b): return Pair(a.re+b.re,a.im+b.im)
    def __sub__(a,b): return Pair(a.re-b.re,a.im-b.im)
    def __mul__(a,b):
        if type(b)==Ball: return Pair(a.re*b,a.im*b)
        return Pair(a.re*b.re-a.im*b.im,a.im*b.re+a.re*b.im)
    def divide(a,b): return a*b.star()*(b.re*b.re+b.im*b.im).inv()
    def __repr__(a): return str(a.re)+' + i '+str(a.im)

def normal_form(final):
    # Each of the four directions contains orders 1..3 of z,v.
    axes=[[-a for a in final[i:i+6]] for i in range(2,26,6)] # fold
    x,y,plus,minus=axes
    A,C=x[:2]
    B,D=y[:2]
    print("folded matrix rows", [A,B],[C,D])
    tr=A+D
    print("trace",tr,"det",A*D-B*C)
    assert tr.between(-1821,-1819,1000)
    assert abs((A*D-B*C-one).m)<=(A*D-B*C-one).r
    c=tr.over(2)
    lam=Pair(c,(one-c*c).root())
    beta=(Pair(A)-lam)*(-B).inv()
    e=(Pair(one),beta)
    eb=(Pair(one),beta.star())
    # B2 and B3 are symmetric multilinear Taylor coefficients.
    def B2(s,t):
        i,j=s
        k,l=t
        return [(i*k)*x[h]+(j*l)*y[h]+(i*l+j*k)*(plus[h]-minus[h]).over(4)
                for h in (2,3)]
    def B3(s,t,w):
        i,j=s
        k,l=t
        a,b=w
        return [i*k*a*x[h]+j*l*b*y[h]
                +(j*k*a+i*l*a+i*k*b)*(plus[h]-minus[h]-y[h]-y[h]).over(6)
                +(i*l*b+j*k*b+j*l*a)*(plus[h]+minus[h]-x[h]-x[h]).over(6)
                for h in (4,5)]
    def homological(mu,v):
        # (mu I - M) h = v
        l,r=mu-Pair(A),mu-Pair(D)
        det=l*r-Pair(B*C)
        return ((r*v[0]+v[1]*B).divide(det),(l*v[1]+v[0]*C).divide(det))
    a20=homological(lam*lam,B2(e,e))
    a11=homological(Pair(one),[b+b for b in B2(e,eb)])
    res=[p+p+q+q+t+t+t for p,q,t in zip(B2(eb,a20),B2(e,a11),B3(e,e,eb))]
    coef=(res[1]-beta.star()*res[0]).divide(beta-beta.star())*lam.star()
    print("lambda",lam,"eigenvector slope",beta)
    print("projected resonant coefficient divided by lambda",coef)
    assert abs(coef.re.m)<=coef.re.r and coef.im.between(-197,-195,1000)

def main(steps=192,order=18):
    print("Rational clock. Steps per half",steps,"remainder order",order,"bits",BITS)
    scale=10**17
    a,b=210616942577295217,210616942577295219
    for k in (a,b):
        speed=fraction(k,scale)
        print("shoot",k,"/",scale)
        v=advance([zero,speed],False,0,0,steps,order)[1]
        assert v.m+v.r<0 if k==a else v.m-v.r>0
    print("uniqueness over submitted bracket")
    check=advance([zero,hull(2106169425772*UNIT//10**12,2106169425774*UNIT//10**12+1),zero,one],
                  False,1,1,steps,order)
    print("terminal velocity derivative",check[3])
    assert check[3].between(26299,26301,10000) and check[0].between(84851,84853,100000)
    print("whole period, four independent directional expansions")
    data=[zero,hull(a*UNIT//scale,b*UNIT//scale+1)]
    for p,q in [(one,zero),(zero,one),(one,one),(one,-one)]:
        data.extend([p,q,zero,zero,zero,zero])
    mid=advance(data,False,4,3,steps,order)
    assert abs(mid[1].m)<=mid[1].r
    mid[1]=zero  # root only
    end=advance(mid,True,4,3,steps,order)
    assert abs(end[0].m)<=end[0].r and abs((end[1]+data[1]).m)<=(end[1]+data[1]).r
    normal_form(end)
    print("VERIFIED")

if __name__=="__main__":
    main(*map(int,sys.argv[1:]))
