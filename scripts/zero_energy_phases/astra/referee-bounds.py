"""Exact rational spot and margin checks for REVIEW.md. Python standard library."""
from fractions import Fraction as F
from math import factorial, gcd, isqrt
import sys
if not __debug__: raise RuntimeError("Assertions required")

def check(name, x, top):
    assert x < top, (name,x,top)
    print(f"{name:42} {float(x):.12g} < {float(top):.12g}")

pi0,pi1=F('3.14159265358979323846'),F('3.14159265358979323847')
def series(b):
    return sum(F((-1)**j,(2*j+1)*b**(2*j+1)) for j in range(20))
p=16*series(5)-4*series(239)
err=F(16,41*5**41)+F(4,41*239**41)
assert F(3.141592653589793)<pi0<p-err<p+err<pi1<F(3.141592653589794)
print('binary64 pi endpoints, Python', (3.141592653589793).hex(),(3.141592653589794).hex())
for j in [41,42,43]:
    check('Maclaurin bound '+str(j),pi1**j/factorial(j),F(1,10**26))
t=F('.96')
n=F('2.01')
u=F('1.01')
a=F('.56')
check('12 quadrupole',12*n*a**2/t**4,10)
check('12 tide',2*F('1.1')/t**3,4)
check('13 centrifugal + force',F(400,20**2)+10,13)
check('13 low speed squared',F('1.9')**2,4-F(26,400))
check('13 high speed squared',2*n+F(26,400),9)
check('energy potential remainder',a**2/t**3,1)
check('outer energy',F(13,3)+F(200,400),6)
check('inner energy',n*(6+2*n),50)
check('oscillator forcing',25*u+2*u**3,40)
check('14 oscillator deviation',40*u*(4+6),800)
check('14 clock (log >= 1)',3*800*(4+6),10**5)
rr=12*a**2/t**4
dr=24*a/t**4
check('15 remainder',rr,5)
check('15 derivative',dr,F('16.8'))
check('15 D coefficient',2*dr*F('.51')*F('1.1'),40)
check('15 b coefficient',2*dr*(F('.51')*2400+1)+4*rr,40*5000)
check('angle bound',(1+5000*F(40,400))/(1-F(40,400)),1000)
check('16 reciprocal at Q',26/(F('1.9')*2*F('3.9')),10)
check('17 direct field',4/t**2+n*6000/(20*t**3)+1,10**8)
check('inverse velocity coefficient',1/(2*F('1.8')**3),F('.1'))
check('16 E coefficient (sqrt(20)>4)',F(4,15*4),F(1,4))
check('18 inner energy since hit',50+80*240000,2*10**7)
check('18 oscillator bound',u*(1600+80*(2*10**7+4*30000)),10**14)
check('19 velocity RHS error / b',10**15*3/F('.009')**2+4/F('.009')**2+
      4*3*10**14/F('.009')**3,10**26)
check('19 position RHS error / b',130*10**15,10**26)
for alpha,base,lower in [('.299',0,'1.25'),('.300',0,'1.25'),('.300',1,'2.6')]:
    check('incoming height '+alpha+' at -'+str(base)+' cubed',F(lower)**3,(3*(base+F(alpha)*pi0/2))**2)
check('19 initial Lipschitz',4/F('2.59')**3,1)
check('19 final Lipschitz',4/F('1.24')**3,4)
# e < 11/4 by bounding the tail from order 3 by a geometric series
check('exp(1)',F(5,2)+F(1,6)/(1-F(1,4)),F(11,4))
check('19 upstream error', (F(1,10**42)+F(65*10**26,10**400))*F(11,4)**35,F(1,10**25))
check('19 horizontal / b', (10**7+65*10**26)*F(11,4)**35,10**45)
check('22 transfer',F(10**45+10**27,10**400)*F(11,4)**480,F(1,10**100))
check('22 energy loss from d',2*F('.000001')/(F('.58')*F('.579999'))+F(1,10**390),F('.00004'))
check('outgoing integral / b',4*pi1*(1/F('.57')**2+1/(F('.57')*F('.0009'))),10**5)
c=F(5,64)
check('20 Taylor',6*c*c+3*c+F(15,64),F('.51'))
check('20 position',(F('.51')/54+F(1,12*28))/(1-F(4,54)),F('.014'))
check('20 speed',(F('.51')+4*F('.014'))/9+F(1,3*28),F('.08'))
for m,w,dz,dv in [(32,28,9e-7,5e-8),(64,44,1.7e-7,4e-9)]:
    assert w**3 < (3*pi0*m/2)**2
    check('20 z radius m='+str(m),F('.014')/w**3,F(dz))
    check('20 v radius squared m='+str(m),F('.08')**2/w**9,F(dv)**2)
assert F(1e-8) >= F('1e-8')
check('q shift decimal deficit',F('1e-6')-F(.000001),F(1,10**21))
print('Arithmetic tests. Units below are exact multiples of 10^-18.')
def clock4(A,b):
    # From the original Section 1 formula, without x.
    M=1+A
    return (A*A*(M**-2+b**-2))**3*(M/(M+b))**2/16
def xclock4(x):
    return x**6/16*(1-1/(4*x*x))**6*(1+1/(4*x*x))**3/(1+1/(2*x))**2
den=10**18
def phase(q):
    a=isqrt(isqrt((q.numerator*den**4)//q.denominator))
    assert a**4<=q*den**4<(a+1)**4
    return a%den
print('n=1 correct, x=1 instead',phase(clock4(F(4,5),F(3,5))),phase(xclock4(F(1))))
assert xclock4(F(3,2)) == clock4(F(4,5),F(3,5)) != xclock4(F(1))
for k in [1,3,5,101,10**101+1,10**101+3,10**104+297]:
    p=162*k**4+4*k+1
    l,h=(p*p-1)//2,(p*p+1)//2
    assert l*l+p*p==h*h and gcd(l,p)==1
    x=F(p,2)
    b=F(p,h)
    q=clock4(F(l,h),b)
    assert q==xclock4(x)
    result=phase(q)
    if k>=10**101:
        assert b*10**400<1 and 300*den<=1000*result<365*den
    print('odd k',k,'floor(10^18 {F})',result,'thin enough',b*10**400<=1)
# Independent finite enumeration of primitive triples by legs and by inverse
# parameter, testing the thin edge including the both-odd cut.
for H in [100,225,400,1024,2025]:
    R=isqrt(H)
    assert R*R==H
    small=set()
    for h in range(1,H+1):
        for l in range(1,2*h//R+1):
            r=isqrt(h*h-l*l)
            if r*r+l*l==h*h and gcd(l,r)==1:small.add((l,r,h))
    pairs=set()
    for p in range(2,isqrt(2*H)+1):
        for q in range(1,p):
            if gcd(p,q)>1:continue
            d=1+(p%2)*(q%2)
            l,r,h=2*p*q//d,(p*p-q*q)//d,(p*p+q*q)//d
            if h<=H and l*R<=2*h:
                assert F(l,h+r)==F(q,p)
                assert clock4(F(r,h),F(l,h))==xclock4(F(p,2*q))
                pairs.add((l,r,h))
    assert pairs==small
    print('H',H,'edge count',len(small),'odd short legs',sum(l%2 for l,r,h in small))
print('All checks passed.')
