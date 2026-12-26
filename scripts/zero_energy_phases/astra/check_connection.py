"""Rational check independent of single.py. Use squared summands.
Construct explicit uniform bounds for the weight and the derivative."""
from fractions import Fraction as R
from math import isqrt
if not __debug__: raise RuntimeError("assertions required")
def q(x): return R(str(x))
# 3.14 < pi < 22/7
L0,L1=R(157,200),R(11,14)
for a,b in [('0.25','0.10'),('0.354','0.15'),('1.54','0.785')]:
    y,s=q(a),q(b)
    slack=s**4-(y/2)**4*(y*y/3+R(1,4))
    print("Height",a,"time",b,"fourth-power slack",slack)
    assert slack>0
assert 2*q('.354')**2>R(1,4)
c=q('.87')
psi=q('.43')
assert 1-2*psi**2/3 > c
assert psi-2*psi**3/3 > c*L1/2
assert R(7,11)>c*L1**2/3
print("three sine inequalities OK")
y=q('1.54')
tail4=(1+1/(4*y*y))/(625*y**10)
assert tail4 < q('.070')**4
print("Tail fourth-power slack", q('.070')**4-tail4)
def upper_height(time):
    # Newton on integers down to floor cube root
    scale=10**14
    target=9*time*time*scale**3
    m=2*scale
    while True:
        n=(2*m+int(target)//m**2)//3
        if n>=m: break
        m=n
    assert m**3<=target<(m+1)**3
    return R(m+1,scale)
def lower_sum(N):
    unit=10**18
    total=0
    for i in range(N//10,int(L0*N)):
        a,b=R(i,N),R(i+1,N)
        height=upper_height(b)
        bound=c*min(a/q('.15'),1)*min(a,L0-b)*height/N
        assert bound>=0
        square=(bound*unit)**2/(height**2+R(1,4))**5
        total+=isqrt(int(square))
    print("N",N,"lower sum",total,"/",unit)
    return R(total,unit)
assert lower_sum(1000)>q('.07723')
assert lower_sum(4000)>q('.07723')
# |t|<=0.1, s<=0.1: |s+t|<=.2, |psi|<=.25
assert R(1,4)-R(1,4)**3/3>R(1,5)
assert (1-R(1,32))**4/4>q('.21') and 16<42**2*q('.21')**3
assert y/L1>q('1.95') and 4/q('1.95')**3<q('.54')
cost=42*q('.1')**2/2+q('.54')*(10-1/L1)
assert cost<5
assert 1+2/y**3<q('1.55')
# e <= 1+1+1/2+(1/6)/(1-1/4) < 11/4
cap=(1+L1*q('1.55'))*R(11,4)**5
assert cap<350
derivative=3*(q('.07723')-q('.070'))/(2*350)
assert derivative>q('.00003')
print("Integral s|A| upper bound",cost,"weight cap",cap)
print("V'(0) lower bound",derivative)
print("VERIFIED")
