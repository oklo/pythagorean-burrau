"""Alternate certificate for (9). Compare with exactly solvable constant
potentials on each interval. The potential is evaluated in the distance to
one primary, so no derivative or tests for stationary points in x are needed.
All inequalities use integers in units 1/S. Float printing is diagnostic.
"""
from math import isqrt

if not __debug__: raise RuntimeError('Run with assertions enabled')
S=1<<70
h=S>>14
ell=isqrt(3*S*S//4)
def potentials(x0,x1):
    m=0 if x0<=0<=x1 else min(abs(x0),abs(x1))
    M=max(abs(x0),abs(x1))
    low=isqrt(m*m+(S*S//4))
    high=1+isqrt(M*M+(S*S//4))
    # G-11/4=(u-1)^2*(1+2/u), u=sqrt(x^2+1/4).
    a=max(0,low-S,S-high)
    b=max(abs(low-S),abs(high-S))
    return a*a*(high+2*S)//(high*S), 1+b*b*(low+2*S)//(low*S)

def increment(j,A,top):
    # sqrt(2*(j+A)) has slope 1 for the comparison equation,
    # giving the quadratic term in the exact increment.
    if not top and j+A==0:return 0
    r=isqrt(2*(j+A)*S)+top
    return (2*h*r+h*h)//(2*S)+top

for sign,lo,hi in [(1,-544,-541),(-1,-32,-29)]:
    j=k=0
    for d in range(0,10*S,h):
        x=ell+sign*d
        a,b=potentials(min(x,x+sign*h),max(x,x+sign*h)+1)
        j+=increment(j,a,0)
        k+=increment(k,b,1)
    x=ell+sign*10*S
    a,b=potentials(x,x+1)
    L=isqrt(2*(a+j)*S)
    U=1+isqrt(2*(b+k)*S)
    vl=min(sign*L,sign*U)-2*(x+1)
    vh=max(sign*L,sign*U)-2*x
    print('sign',sign,'J bracket',j/S,k/S,'scaled v integers',vl,vh,'divisor',S)
    print('v bracket (rounded for display)',vl/S,vh/S)
    assert lo*S<1000*vl<1000*vh<hi*S
print('Both branches passed.')
