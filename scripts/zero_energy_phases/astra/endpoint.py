"""Test a literal interior point of the printed decimal window.
Imports only integer arithmetic from validate.py and the bounds in
SQUARE_FAMILY section 3. See REPORT.md for the proof.
"""
from functools import lru_cache
from validate import I, S, one, zero, check, convolution, power_term, horner

pm=I(-S,S)
unit=I(0,S)
def atan_inv(n):
    return sum(((-1)**k*one/((2*k+1)*n**(2*k+1)) for k in range(48)),zero)+pm/(97*n**97)
pi=16*atan_inv(5)-4*atan_inv(239)
order=16
grid=1<<18
frac=455001*one/1000000
back=128

def start():
    target=pi*(back+frac)/2
    # Enclose y on the fixed apocentre. Use 1/5 y^-3.5 and 4 y^-6
    # for the errors in the two formulas for y >= 40.
    def bounds(y):
        r=y.root()
        g=y*r/3-(5*one/128-57*one/81920/(y*y))/r-target
        return g+pm/5/(y*y*y*r)
    a,b=40*S,200*S
    check(target.l>((40*one).root()*40/3).h)
    check(bounds(I(a,a)).h<0 and bounds(I(b,b)).l>0)
    # Lower bracket from the upper envelope, upper from the lower.
    def bracket(side):
        lo,hi=a,b
        for _ in range(75):
            m=(lo+hi)//2
            val=bounds(I(m,m))
            if (val.h if side=='lower' else val.l)<0:
                lo=m
            else:
                hi=m
        return lo if side=='lower' else hi
    l,h=bracket('lower'),bracket('upper')
    check(bounds(I(l,l)).h<0 and bounds(I(h,h)).l>0)
    y=I(l,h)
    y3=y*y*y
    H=(-5*one/32+189*one/8192/(y*y))/y3+4*pm/(y3*y3)
    return -y,(4*one/y+2*H).root()

@lru_cache(None)
def trig(j):
    # cos and sin of 2*pi*j/grid, reduced to [-pi,pi].
    a=(j if 2*j<=grid else j-grid)*2*pi/grid
    c,s,t=zero,zero,one
    for k in range(64):
        if k%4==0: c+=t
        if k%4==1: s+=t
        if k%4==2: c-=t
        if k%4==3: s-=t
        t=t*a/(k+1)
    return c+pm*t,s+pm*t

def mid(x):
    m=(x.l+x.h)//2
    return I(m,m),I(0,x.h-m)

def jet(z,v,c,s,n):
    R,Z,V,Q,B,ZB=[],[z],[v],[],[],[]
    for k in range(n):
        R.append((c+1)/2 if k==0 else c/2)
        c,s=-2*s/(k+1),2*c/(k+1)
        q=convolution(Z,Z,k)+convolution(R,R,k)/4
        Q.append(q)
        B.append(one/(q*q.root()) if k==0 else power_term(Q,B,k))
        ZB.append(convolution(Z,B,k))
        Z.append(convolution(R,V,k)/(k+1))
        V.append(-2*convolution(R,ZB,k)/(k+1))
    return Z,V

def step(z,v,j,d):
    c,s=trig(j%grid)
    _,sn=trig((j+d)%grid)
    h=pi*d/grid
    dt=h/2+(sn-s)/4
    check(dt.l>0)
    C=c+2*h*pm
    r=(C+1)/2
    # cos(psi) moves by at most h.
    a=((1+c)/2).h
    root=I(1,max(a,1)).root()
    r=I(max(0,r.l),min(S,r.h,((root+h)*(root+h)).h))
    C=2*r-1
    St=s+2*h*pm
    Z,V=z,v
    for _ in range(14):
        q=Z*Z+r*r/4
        H=unit*dt
        A=z+H*V
        B=v-H*2*Z/(q*q.root())
        if A.interior(Z) and B.interior(V): break
        Z,V=A.hull(z).grow(),B.hull(v).grow()
    else: raise ArithmeticError("tube")
    L=(4*Z*Z-r*r/2)/(q*q*q.root())
    L=I(0,max(-L.l,L.h))
    # Lipschitz radius transport in physical theta
    D=1-L*dt*dt/2
    check(D.l>S//2)
    x,a=mid(z)
    w,b=mid(v)
    Rz=(a+dt*b)/D
    Rv=(b+dt*L*a)/D
    za,va=jet(x,w,c,s,order-1)
    zr,vr=jet(Z,V,C,St,order)
    return horner(za,zr[-1],h)+pm*Rz,horner(va,vr[-1],h)+pm*Rv,Z,V,q.l

def run():
    j=-back*grid
    z,v=start()
    n=0
    qmin=S
    print("chi/(2pi)",frac,"initial z,v",z,v,"at psi/pi =",-back)
    while j<grid:
        d=grid//32
        if j>=-grid:
            d=grid//256
        if j>=grid*3//8:
            d=grid//4096
        if j>=grid*15//32:
            d=grid//32768
        old=z
        z,v,Z,V,Q=step(z,v,j,d)
        # No backwards crossing through the step. Near a turn z>0.
        check(V.l>0 or Z.l>0,j,Z,V)
        qmin=min(Q,qmin)
        j+=d
        n+=1
        if j in (0,grid//2) or (old.l<=0 and z.l>0) or v.h<0:
            print("j",j,"/",grid,"z",z,"v",v)
        if v.h<-S//2:
            check(z.l>0)
            print("steps",n,"min tube q lower bound",I(qmin,qmin))
            print("PASS: turned after first crossing")
            return
    raise ArithmeticError("no turn")

if __name__=='__main__': run()
