# Exact checks of the elementary inequalities and completeness of the saved run.
from fractions import Fraction as F
from pathlib import Path
d=F(1,40)
u=F('2.74')
a=1-2*d-d*d
assert (u+2*d)**2 < (u+(2+3*u)*d+F('.021'))**2*a**3
assert (2*a+3*(1+d)*(u+2*d))**2 < (2+3*u+F('1.72'))**2*a**5
tail=d*141*F('.391')**47
print('series',float(tail),float(47*tail))
assert tail<F('1e-18') and 47*tail<F('2e-15')
names=['global-'+s for s in 'abcdefg']+['gap-%s-%s'%(i,j) for i in range(4) for j in range(2)]
tot=[0]*5
for name in names:
 line=Path(name+'.log').read_text().splitlines()[-1].split()
 assert line[::2]==['total','fail','dips','escape','loss','steps']
 n,f,d,e,l,s=map(int,line[1::2])
 assert not f and n==d+e+l
 tot=[x+y for x,y in zip(tot,[n,d,e,l,s])]
for j in range(4):
 lines=Path('panel-%s.log'%j).read_text().splitlines()
 assert lines[-1].startswith('panels ')
 for i in [0,1]:
  assert Path('gap-%s-%s.log'%(j,i)).read_text().splitlines()[0]==lines[0]
print('cells, dips, escape, loss, steps',tot)
def power(x,y,k): # bounds via integer sqrt of rational
 from math import isqrt
 n=10**20
 q=x*x+y*y
 l=isqrt(int(q*n*n))
 return (F(n,l+1)**k,F(n,l)**k)
def bounds(x,y):
 x,y=F(x),F(y)
 k,g=[],[]
 for i in [0,1]:
  k.append(sum(power(z,y,3)[i] for z in [x-F('.5'),x+F('.5')])-2)
  g.append(2*x-sum(z*power(z,y,3)[1-i] for z in [x-F('.5'),x+F('.5')]))
 print(float(x),float(y),'k,g',float(k[0]),float(g[0]))
 return k,g
tab={(x,y):bounds(x,y) for x in ('1.05','1.17','1.19','1.205','1.23') for y in ('0','.066')}
assert tab['1.23','.066'][0][0]>F('.73') and tab['1.17','0'][0][1]<F('1.54')
assert tab['1.17','.066'][0][0]>F('1.49') and tab['1.05','0'][0][1]<F('4.28')
assert tab['1.17','.066'][1][1]<F('-.21') and tab['1.19','.066'][1][1]<0
assert tab['1.205','0'][1][0]>0 and tab['1.23','.066'][1][1]<F('.28')
assert tab['1.17','0'][1][0]>F('-.28')
y=F('.066')
aa=[F('.67'),F('1.67')]
assert sum(3*y/z**4 for z in aa)<F('1.1')
assert F('.73')-sum(3*y*y/z**5 for z in aa)>F('.60')
assert 2+sum((2-3*(y/z)**2)*power(z+F('.06'),y,3)[0] for z in aa)>7
assert F('.004')/F('.95')<y*y
assert F('1.43')**2<F('2.6')
assert F('.046')**2/2+F('1.5')*F('.004')<F('.08')*F('.09')
# .6 > log(20/11) by the exponential series
import math
assert sum(F('.6')**k/math.factorial(k) for k in range(8))>F(20,11)
# Exterior equilibrium and energy
l,h=F('1.1984'),F('1.1985')
assert 2*l-(l-F('.5'))**-2-(l+F('.5'))**-2<0<2*h-(h-F('.5'))**-2-(h+F('.5'))**-2
assert h*h+1/(l-F('.5'))+1/(l+F('.5'))<F('3.47')
r=F('1.58')
assert r**3<4 and F('1.5')*(1+1/(12*r*r))/(1-1/(4*r*r))**3<F('2.2')<r*r
print('strip, derivative cone, energy, equilibrium, late angular bounds passed')
