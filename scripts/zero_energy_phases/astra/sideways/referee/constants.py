"""Elementary certificate margins. All comparisons before printing use rationals."""
from fractions import Fraction as F
from math import factorial
D=F(1,40)
s=1-2*D-D*D
a=F(274,100)
b=2+3*a
assert (a+2*D)**2 < (a+b*D+F(21,1000))**2*s**3
assert (2*s+3*(1+D)*(a+2*D))**2 < (b+F('1.72'))**2*s**5
assert F('.025')*3*47*F('.435')**47<F('4e-17')
assert F('.025')*3*50*F('.435')**50<F('1e-16')
assert (F('1.5')**4*(F(17,16))**3*4/81)<F('.74001')**4
assert F(507,100)**66/factorial(66)<F('1e-40')
assert F(507,100)**66*F(25,4)/factorial(67)<F('1e-40')
assert F(11,7)**50/factorial(50)<F('1e-40')
assert F(22,7)**42/factorial(42)<F('1e-25')
def atan(x):
    return sum((-1)**j*x**(2*j+1)/(2*j+1) for j in range(40))
pi=16*atan(F(1,5))-4*atan(F(1,239))
assert F(3.141592653589793)<pi-F('1e-50')<pi+F('1e-50')<F(3.1415926535897936)
d=F('.007092')
assert d*d < F('.002259')**2*(pi-F('1e-50'))**2*(1-d*d)
assert 442*F('.002259')<1
print('majorant, derivative, series tails, pi, trigonometric errors, angle and flight integral passed')
def inv3(q):
    lo,hi=F(0),F(10)
    for _ in range(65):
        mid=(lo+hi)/2
        if mid**2*q**3>1:hi=mid
        else:lo=mid
    return lo,hi
for X in map(F,['1.17','1.18','1.21','1.23']):
    for y in map(F,['0','.11']):
        l=h=-2
        f=g=2*X
        for q in [X-F(1,2),X+F(1,2)]:
            m,M=inv3(q*q+y*y)
            l+=m
            h+=M
            f-=q*M
            g-=q*m
        assert F('.67')<l<h<F('1.55') and F('-.3')<f<g<F('.4')
        assert g<0 if X<F('1.2') else f>0
        print('X %s y %s k %.9f radial forcing %.9f'%(X,y,float(h),float(g)))
