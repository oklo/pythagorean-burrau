"""Recheck the two scalar bounds from astra_escape_intervals.md, section 3."""
from math import isqrt
if not __debug__: raise RuntimeError("assertions required")
S=10**18
def quad(c):return isqrt(c*S)
h=S//10000
ell=isqrt(3*S*S//4)
def potential(x):
    # x exact, evaluate with a lower and upper bound for sqrt(x*x + 1/4)
    r=isqrt(x*x+S*S//4)
    a=x*x//S-11*S//4
    return a+2*S*S//(r+1)-40, a+2*S*S//r+42
for sign,lo,hi in ((1,-544,-541),(-1,-32,-29)):
    L=U=0
    x=ell
    p,q=0,0
    for j in range(100000):
        u=x+sign*h
        a,b=potential(u)
        m=max(0,min(a,p))
        if sign == -1 and j*j <= 3*10000**2 <= (j+1)**2:
            print("negative step",j,"raw m",m,"at scale",S,"reset to zero")
            m=0
        M=max(q,b,5*S//4 if min(x,u)<=0<=max(x,u)+1 else 0)
        L+=h*quad(2*(L+m))//S
        U+=-(-h*(h+quad(h*h//S+2*(U+M))+1)//S)
        x,p,q=u,a,b
    A,B=quad(2*(L+p)),quad(2*(U+q))+1
    l=min(sign*A,sign*B)-2*(x+1)
    r=max(sign*A,sign*B)-2*x
    print('branch',sign,'speed numerators over',S,l,r)
    assert lo*S<1000*l and 1000*r<hi*S
print('PASS')
