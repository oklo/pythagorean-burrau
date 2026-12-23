# rigorous: for all u in [0,0.4143], all three Euler configurations: tr/lam > 17/8, by exact rational interval arithmetic
from fractions import Fraction as Q
import sys
def rnd(q,up,D=1<<40):
    n=q.numerator*D; k=n//q.denominator
    return Q(k+(1 if up and k*q.denominator!=n else 0),D)
class I:
    __slots__=('a','b')
    def __init__(s,a,b=None): s.a=Q(a);s.b=Q(a if b is None else b)
    def r(s): return I(rnd(s.a,False),rnd(s.b,True))
    def __add__(s,o): o=o if isinstance(o,I) else I(o); return I(s.a+o.a,s.b+o.b).r()
    __radd__=__add__
    def __neg__(s): return I(-s.b,-s.a)
    def __sub__(s,o): o=o if isinstance(o,I) else I(o); return s+(-o)
    def __rsub__(s,o): return I(o)-s
    def __mul__(s,o):
        o=o if isinstance(o,I) else I(o); p=[s.a*o.a,s.a*o.b,s.b*o.a,s.b*o.b]; return I(min(p),max(p)).r()
    __rmul__=__mul__
    def inv(s): assert s.a>0 or s.b<0; return I(1/s.b,1/s.a).r()
def acc(ml,mm,mr,x):
    ix=x.inv();iy=(1+x).inv()
    al=mm+mr*iy*iy; am=mr*ix*ix-ml; ar=I(0)-ml*iy*iy-mm*ix*ix
    return al,am,ar
def g(ml,mm,mr,x):
    al,am,ar=acc(ml,mm,mr,x); return (ar-am)-(am-al)*x   # decreasing/monotone sign isolates the root
def check(masses,u0,u1,depth=0):
    u=I(u0,u1);m={'a':2*u,'b':1-u*u,'c':1+u*u}; ml,mm,mr=[m[k] for k in masses]
    # exclude x cells where g cannot vanish; on the rest require tr-17/8 lam>0
    stack=[(Q(1,4),Q(4))];ok=True;cells=0
    # the Euler root is unique (Euler's quintic, Descartes' rule); a sign change puts it in [1/4,4]
    s0=g(ml,mm,mr,I(Q(1,4)));s1=g(ml,mm,mr,I(Q(4)))
    if not ((s0.a>0 and s1.b<0) or (s0.b<0 and s1.a>0)): return False
    while stack:
        a,b=stack.pop();cells+=1;x=I(a,b);G=g(ml,mm,mr,x)
        if G.a>0 or G.b<0: continue
        al,am,ar=acc(ml,mm,mr,x);lam=al-am;ix=x.inv();iy=(1+x).inv()
        T=(ml+mm)+(mm+mr)*ix*ix*ix+(ml+mr)*iy*iy*iy
        if (T-lam*Q(17,8)).a>0: continue
        if b-a<Q(1,4096): return False
        c=(a+b)/2;stack+=[(a,c),(c,b)]
    return True
tot=0
for ms in('bac','abc','acb'):
    st=[(Q(0),Q(4143,10000))]
    while st:
        a,b=st.pop();tot+=1
        if not check(ms,a,b):
            assert b-a>Q(1,10**5),(ms,float(a));c=(a+b)/2;st+=[(a,c),(c,b)]
    print(ms,"PASS")
print("u-boxes",tot)
