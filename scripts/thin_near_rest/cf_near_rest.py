# Integer triples from continued-fraction convergents of the real parameter u of the deepest branch-2 near-rest found.
from fractions import Fraction
from math import sqrt
from integer_near_rest import turn
B=0.03718014821;u=B/(1+sqrt(1-B*B))
seen=set()
for d in(100,1000,3000,10**4,3*10**4,10**5,10**6,10**7):
    f=Fraction(u).limit_denominator(d);p,q=f.numerator,f.denominator
    if (p,q) in seen:continue
    seen.add((p,q));r=turn((p,q));s=1 if (p+q)%2 else 2
    if r:print("(%d,%d,%d) u=%d/%d K/U0=%.3e tighter tol %.3e  l13/B^2=%.3e"%((q*q-p*p)//s,2*p*q//s,(q*q+p*p)//s,p,q,r[3][0][0],r[3][1][0],r[3][0][2]/r[2]**2))
    else:print(p,q,"no turn")
