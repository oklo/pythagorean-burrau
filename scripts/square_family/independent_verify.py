"""Independent interval integration. Run with python3 -B verify.py [j ...].
All enclosure arithmetic uses integer multiples of 1/U with inclusive
endpoints. The integration and all tests use only integer arithmetic.
"""
import sys
from math import isqrt

U = 1 << 104
ONE = U,U
ZERO = 0,0

def add(x,y):
    return x[0]+y[0],x[1]+y[1]

def neg(x):
    return -x[1],-x[0]

def wide(x,e):
    return x[0]-e,x[1]+e

def mag(x):
    return max(x[1],-x[0])

def small(x):
    return max(0,x[0],-x[1])

def scale(x,a,b=1):  # rational a/b
    if a<0:
        return scale(neg(x),-a,b)
    return x[0]*a//b,-(-x[1]*a//b)

def mul(x,y):
    a,b=x
    c,d=y
    lo,hi=products(a,b,c,d)
    return lo//U,-(-hi//U)

def products(a,b,c,d):
    if a>=0:
        if c>=0: return a*c,b*d
        if d<=0: return b*c,a*d
        return b*c,b*d
    if b<=0:
        if c>=0: return a*d,b*c
        if d<=0: return b*d,a*c
        return a*d,a*c
    if c>=0: return a*d,b*d
    if d<=0: return b*c,a*c
    return min(a*d,b*c),max(a*c,b*d)

def div(x,y):
    if y[0]<=0: raise ArithmeticError("nonpositive denominator")
    return x[0]*U//(y[1] if x[0]>=0 else y[0]),-((-x[1])*U//(y[0] if x[1]>=0 else y[1]))

def root(x):
    return isqrt(U*x[0]),isqrt(U*x[1])+1

def power(x,n):
    v=ONE
    for _ in range(n):
        v=mul(v,x)
    return v

def atan_inv(q):
    # alternating series, 50 terms
    a=ZERO
    for i in range(50):
        a=add(a,scale(ONE,(-1)**i,(2*i+1)*q**(2*i+1)))
    return wide(a,1)
PI=add(scale(atan_inv(5),16),scale(atan_inv(239),-4))

def init(j,k):
    # theta(y) = -(k + j/8)*pi/2 at apocenter. Find a bracket
    # with strict endpoint tests, so s can start exactly at zero.
    target=scale(PI,8*k+j,16)
    def test(x):
        y=x,x
        t=root(y)
        main=add(scale(mul(y,t),1,3),scale(div(ONE,t),-5,128))
        main=add(main,scale(div(ONE,power(t,5)),945-375,819200))
        e=add(scale(div(ONE,power(t,7)),18,100),scale(div(ONE,power(t,8)),2,100))
        return wide(add(main,neg(target)),e[1])
    ends=[]
    for idx in (1,0):
        a,b=40*U,500*U
        if test(a)[1]>=0 or test(b)[0]<=0: raise ValueError("bracket")
        while a+1<b:
            x=(a+b)//2
            if test(x)[idx]<0: a=x
            else: b=x
        ends.append(a-10 if idx else b+10)
    a,b=ends
    if test(a)[1]>=0 or test(b)[0]<=0: raise ArithmeticError("initial signs")
    y=a,b
    H=add(scale(div(ONE,power(y,3)),-5,32),scale(div(ONE,power(y,5)),189,8192))
    e=add(scale(div(ONE,power(y,6)),3),scale(div(ONE,power(root(y),13)),4,10))
    w=neg(root(add(scale(div(ONE,y),4),scale(wide(H,e[1]),2))))
    return y,w

def trig(s):
    # reduce to [-pi/2,pi/2], Taylor through degree 37,38.
    k=(2*s+PI[0])//(2*PI[0])
    x=add((s,s),scale(PI,-k))
    if mag(x)>2*U: raise ValueError("argument")
    b=neg(mul(x,x))
    sn,t=x,x
    cs,u=ONE,ONE
    for i in range(2,39,2):
        u=scale(mul(u,b),1,i*(i-1))
        cs=add(cs,u)
        if i<38:
            t=scale(mul(t,b),1,i*(i+1))
            sn=add(sn,t)
    # 2^38/38! and 2^39/39! are both smaller than one ulp
    return wide(scale(cs,(-1)**k),1),wide(scale(sn,(-1)**k),1)

def coeff(c,t,h,n):
    # A=(1+cos s)/4, jets scaled by h^i
    a=[add(ONE,c)]
    for i in range(1,n):
        c,t=scale(t,-h,i*U),scale(c,h,i*U)
        a.append(c)
    return [scale(b,1,4) for b in a]

def conv(x,y,n):
    l=r=0
    for i in range(n+1):
        a,b=x[i]
        c,d=y[n-i]
        p,q=products(a,b,c,d)
        l+=p
        r+=q
    return l//U,-(-r//U)

def invjet(D,F,n,m=3):
    # F=D^(-m/2), from 2 D F' = -m D' F
    if n==0:
        f=div(ONE,mul(D[0],root(D[0])))
        return f if m==3 else div(f,D[0])
    l=r=0
    for i in range(1,n+1):
        a,b=D[i]
        c,d=F[n-i]
        p,q=products(a,b,c,d)
        k=2*n+(m-2)*i
        l+=k*p
        r+=k*q
    return div((-r//U,-(l//U)),scale(D[0],2*n))

def jet(z,w,A,h,n):
    Z,W=[z],[w]
    D,F,C=[],[],[]
    for i in range(n):
        D.append(add(conv(Z,Z,i),conv(A,A,i)))
        F.append(invjet(D,F,i))
        C.append(conv(A,Z,i))
        Z.append(scale(conv(A,W,i),h,U*(i+1)))
        W.append(scale(conv(C,F,i),-2*h,U*(i+1)))
    return Z,W

def total(x):
    return sum(a for a,b in x),sum(b for a,b in x)

def tube(z,w,c,t,h):
    # Strict first-exit test using the integrated ODE on [0,h]
    C=(max(-U,c[0]-h),min(U,c[1]+h))
    T=(max(-U,t[0]-h),min(U,t[1]+h))
    a=scale(add(ONE,C),1,4)
    Z,W=z,w
    for i in range(12):
        d=add(mul(Z,Z),mul(a,a))
        if d[0]<=0: raise ArithmeticError("distance")
        f=scale(div(mul(a,Z),mul(d,root(d))),-2)
        def grow(x,v):
            a,b=scale(v,h,U)
            return add(x,(min(0,a),max(0,b)))
        zz,ww=grow(z,mul(a,W)),grow(w,f)
        if Z[0]<zz[0] and zz[1]<Z[1] and W[0]<ww[0] and ww[1]<W[1]:
            return Z,W,C,T,d
        Z=wide(zz,(zz[1]-zz[0])//8+10)
        W=wide(ww,(ww[1]-ww[0])//8+10)
    raise ArithmeticError("tube")

def derivative(z,w,A,h,n):
    # Jacobian of the degree n Taylor polynomial over the initial box.
    # d_z (-2 A z D^(-3/2)) = A (4 z^2 - 2 A^2) D^(-5/2).
    Z,_=jet(z,w,A,h,n-1)
    D,G,P,Q,B=[],[],[],[],[]
    for i in range(n):
        zz,aa=conv(Z,Z,i),conv(A,A,i)
        D.append(add(zz,aa))
        G.append(invjet(D,G,i,5))
        P.append(add(scale(zz,4),scale(aa,-2)))
        Q.append(conv(P,G,i))
        B.append(conv(A,Q,i))
    def column(a,b):
        X,Y=[a],[b]
        for i in range(n):
            dx=scale(conv(A,Y,i),h,U*(i+1))
            dy=scale(conv(B,X,i),h,U*(i+1))
            X.append(dx)
            Y.append(dy)
        return total(X),total(Y)
    return column(ONE,ZERO),column(ZERO,ONE)

def mid(x):
    return (x[0]+x[1])//2

def dot(a,b,v):
    return add(scale(v[0],a,U),scale(v[1],b,U))

def rotate(box,J,x,y):
    # x,y are images of the center plus the undifferentiated remainder.
    # J acts on the old deviations. Enclose both contributions in an
    # orthogonal basis parallel to the midpoint image of the first axis.
    _,_,a,b,r,t=box
    def push(u,v):
        return tuple(dot(u,v,p) for p in zip(*J))
    f,g=push(a,b),push(-b,a)
    a,b=map(mid,f)
    if max(abs(a),abs(b))==0: raise ArithmeticError("basis")
    scale0=max(abs(a),abs(b))
    a,b=U*a//scale0,U*b//scale0
    cx,cy=mid(x),mid(y)
    e=add(x,(-cx,-cx)),add(y,(-cy,-cy))
    def project(u,v):
        d=mag(dot(u,v,e))*U+r*mag(dot(u,v,f))+t*mag(dot(u,v,g))
        return -(-d*U//(u*u+v*v))
    return cx,cy,a,b,project(a,b),project(-b,a)

def outer(box):
    x,y,a,b,r,t=box
    return (wide((x,x),-(-(abs(a)*r+abs(b)*t)//U)),
            wide((y,y),-(-(abs(b)*r+abs(a)*t)//U)))

def step(z,w,s,h,n,box):
    c,t=trig(s)
    Z,W,C,T,d=tube(z,w,c,t,h)
    Y,V=jet(Z,W,coeff(C,T,h,n),h,n)
    if max(mag(Y[-1]),mag(V[-1]))>U//10**21:
        raise ArithmeticError("remainder")
    A=coeff(c,t,h,n)
    if box is None and small(z)>10*U:
        x,v=jet(z,w,A,h,n-1)
        return add(total(x),Y[-1]),add(total(v),V[-1]),d[0],Z,W,None
    if box is None:
        box=mid(z),mid(w),U,0,z[1]-mid(z),w[1]-mid(w)
    p,q=box[:2]
    x,v=jet((p,p),(q,q),A,h,n-1)
    J=derivative(z,w,A,h,n-1)
    out=rotate(box,J,add(total(x),Y[-1]),add(total(v),V[-1]))
    return *outer(out),d[0],Z,W,out

def decimal(n,places=10):
    s=str(abs(n)).rjust(places+1,'0')
    return ('-' if n<0 else '')+s[:-places]+'.'+s[-places:]

def lower(a):
    return decimal(a*10**10//U)

def fmt(x):
    return '['+lower(x[0])+', '+decimal(-(-x[1]*10**10//U))+']'

# Required squared-distance bounds in millionths (rounded down in the note).
DIST=[0,56900,63400,172,22700,118800,200000,244300]

def sign(x):
    return int(x[0]>0)-int(x[1]<0)

def run(j,k=None,n=22):
    if j not in range(1,8): raise ValueError("choose 1..7")
    if k is None: k=1500 if j==1 else 390
    z,w=init(j,k)
    print("start",j,"k",k,"z",fmt(z),"w",fmt(w),flush=True)
    s=0
    h=U
    dist=U
    box=None
    cz,cw=1,-1
    crossings=turns=0
    for i in range(40000):
        while True:
            try:
                x,v,d,Z,W,newbox=step(z,w,s,h,n,box)
                if d*10**6 <= DIST[j]*U: raise ArithmeticError("distance floor")
                if not (small(Z) or small(W)): raise ArithmeticError("double ambiguity")
                break
            except ArithmeticError:
                h=h*2//3
                if h<U//10**7:
                    print("stopped",i,lower(s),fmt(z),fmt(w))
                    raise
        s+=h
        box=newbox
        z,w=x,v
        dist=min(dist,d)
        # Between two definite tube signs for one coordinate, all tubes
        # exclude zero in the other. The former is strictly monotone there.
        if sign(Z)==-cz:
            cz=sign(Z)
            crossings+=1
        if sign(W)==-cw:
            cw=sign(W)
            turns+=1
        if sign(Z)==sign(W) and small(z)>2*U and sign(z)==cz and sign(w)==cw:
            E=add(scale(mul(w,w),1,2),scale(div(ONE,scale(z,cz)),-2))
            if E[0]>U//100:
                print("escape",j,"steps",i+1,"passes",crossings,"turns",turns,
                      "D >=",lower(dist),"z",fmt(z),"w",fmt(w),"H",fmt(E),flush=True)
                return
        if (z[1]-z[0])>U//2:
            raise ArithmeticError(("width",i,lower(s),fmt(z),fmt(w)))
        h=min(U,h*11//10)
    raise ArithmeticError("step count")

if __name__=='__main__':
    for j in (map(int,sys.argv[1:]) if len(sys.argv)>1 else range(1,8)):
        run(j)
