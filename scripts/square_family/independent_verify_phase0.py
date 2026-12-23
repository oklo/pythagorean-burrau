"""The intercept-0 orbit in the independent integer-interval integrator (no CAPD).
usage: python3 -B independent_verify_phase0.py YLO YHI WLO WHI [ORDER]
Loads independent_verify.py with finer arithmetic (2^-200), longer sine series, and a
smaller allowed remainder; the start is the box printed by phase0_enclose.py, at s=0."""
import sys,os
from fractions import Fraction as Q
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'independent_verify.py')).read()
def sub(a,b):
    global src
    assert src.count(a)==1,a
    src=src.replace(a,b)
sub('U = 1 << 104','U = 1 << 200')
sub('range(50)','range(60)')                     # 5^-121/121 < 2^-200
sub('range(2,39,2)','range(2,71,2)');sub('if i<38:','if i<70:')   # 2^70/70! < 2^-200
sub('U//10**21','U//10**33')
sub('if j not in range(1,8): raise ValueError("choose 1..7")','')
sub('z,w=init(j,k)','z,w=START')
sub('DIST=[0,','DIST=[14900,')
sub("if __name__=='__main__':","if False:")
sub('h<U//10**7','h<U//10**9')
lo=lambda t:Q(t).numerator*(1<<200)//Q(t).denominator
hi=lambda t:-(-Q(t).numerator*(1<<200)//Q(t).denominator)
a=sys.argv
g={'START':((lo(a[1]),hi(a[2])),(lo(a[3]),hi(a[4])))};exec(compile(src,'iv','exec'),g)
assert Q(2**70)/__import__('math').factorial(70)<Q(1,2**200)
g['run'](0,0,int(a[5]) if len(a)>5 else 34)
