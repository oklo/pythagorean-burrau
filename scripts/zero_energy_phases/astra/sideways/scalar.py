"""Short integer checks for the inputs from P and A."""
from fractions import Fraction as F
from math import isqrt
S=10**18
def roots(x):
    a=isqrt(x*S)
    return a,a+1

def saddles(sign):
    ell=isqrt(3*S*S//4)
    def bounds(d):
        x=ell+sign*d
        r=isqrt(x*x+S*S//4)
        return (x*x//S+2*S*S//(r+1)-11*S//4-40,
                x*x//S+2*S*S//r-11*S//4+42)
    a=b=0
    h=S//10000
    left=bounds(0)
    for i in range(100000):
        right=bounds((i+1)*h)
        m=max(0,min(left[0],right[0]))
        M=max(left[1],right[1])
        if i==0 or (sign==-1 and i*i<=3*10**8<=(i+1)**2):
            m=0
        if sign==-1 and 4*i*i<=3*10**8<=4*(i+1)**2:
            M=max(M,5*S//4)
        a+=roots(2*(a+m))[0]//10000
        b+=(h+roots(h*h//S+2*(b+M))[1])//10000+1
        left=right
    p,q=roots(2*(a+left[0]))[0],roots(2*(b+left[1]))[1]
    if sign==-1:
        p,q=-q,-p
    x=ell+sign*10*S
    lo,hi=p-2*(x+1),q-2*x
    print('P saddle sign',sign,'speed bounds in units of 1e-18',lo,hi)
    l,u=(-544,-541) if sign==1 else (-32,-29)
    assert l*S<lo*1000<hi*1000<u*S
for s in (1,-1):
    saddles(s)

def rootup(x,k):
    a,b=0,100*S
    n=(x.numerator*S**k)//x.denominator
    while b-a>1:
        c=(a+b)//2
        if c**k<=n:a=c
        else:b=c
    assert (F(b,S)**k)>x
    return F(b,S)
for y,t in [(F(1,4),100),(F(354,1000),150),(F(154,100),785)]:
    assert y**4*(y**2/3+F(1,4))<16*F(t,1000)**4
tot=0
for i in range(100,785):
    y=rootup(F(3*(i+1),1000)**2,3)
    q=y*y+F(1,4)
    a=F(87,100)*min(F(i,150),1)*F(min(i,784-i),1000)*y/(q*q*rootup(q,2))/1000
    tot+=int(S*a)
print('A first half lower bound in units of 1e-18',tot)
assert tot>75*S//1000
y=F(154,100)
assert (1+1/(4*y*y))<F(70,1000)**4*5**4*y**10
print('A tail below .070')
