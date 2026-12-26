"""Exact rational checks for the first-lobe estimate in REPORT.md."""
from fractions import Fraction as F
from math import isqrt
if not __debug__: raise RuntimeError("assertions required")
# s >= .10 implies y >= .25, s >= .15 implies y >= .354
for y,s in [(F(1,4),F(1,10)),(F(354,1000),F(15,100)),(F(154,100),F(785,1000))]:
    assert (y/2)**4*(y*y/3+F(1,4))<s**4
# Upper bound on tail
y=F(154,100)
assert (1+1/(4*y*y))/(625*y**10)<F(70,1000)**4
def cbrt_up(x):
    lo,hi=0,2*10**8
    while hi-lo>1:
        m=(lo+hi)//2
        if F(m,10**8)**3>x:hi=m
        else:lo=m
    z=F(hi,10**8)
    assert z**3>=x
    return z
def sqrt_up(x):
    n=isqrt((x.numerator*10**18)//x.denominator)
    z=F(n+1,10**9)
    assert z*z>=x
    return z
total=0
N=1000
for i in range(100,785):
    z=cbrt_up(F(9*(i+1)**2,N*N))
    q=z*z+F(1,4)
    term=F(87,100)*min(F(i,150),1)*F(min(i,785-i-1),N)*z/(q*q*sqrt_up(q))/N
    total+=int(term*10**14)
print("First half lower bound",total,"/ 10^14")
print("Tail upper bound 0.070")
assert total>75*10**11
print("PASS")
