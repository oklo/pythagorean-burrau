from pathlib import Path
from math import sqrt,cos,sin,log,hypot,atan2
A,B,k,q,c=map(float,Path('prediction.log').read_text().splitlines()[-1].split()[1:])
print(f'C={hypot(A,B):.10g} phi={atan2(-B,A):.10g} omega={k:.10g} exp={q:.10g} c={c:.10g}')
def read(p):
    fields=p.read_text().splitlines()[-1].split()
    assert fields[0]=='final'
    return list(map(float,fields[1:]))
print('n b alpha u/b^(2q) H H/b^q prediction diff radial2 repeat_delta_H')
for j in range(10):
    n=250*2**j
    a=read(Path(f'runs/{n}.log'))
    m,alpha,_,b,_,y,u,rmin,hmin,r,X,z,H,rad,out,F,E,lc,J,dips,peri,htail,steps=a
    assert m==n and dips==1 and peri==n and htail>0 and rmin>0 and hmin>0.6
    t=k*log(1/b)
    pred=A*cos(t)+B*sin(t)
    check=Path(f'runs/check{n}.log')
    err='-'
    if check.exists():
        a2=read(check)
        assert a2[:5]==a[:5] and a2[19]==1 and a2[20]==n
        err=f'{a2[12]-H:+.3g}'
    print(f'{n:6} {b:.9g} {alpha:.12f} {u/b**(2*q):.8f} {H:+.10f} {H/b**q:+.7f} {pred:+.7f} {H/b**q-pred:+.7f} {out:.3g} {err}')
