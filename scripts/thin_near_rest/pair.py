# Converge the two nearest-to-90 non-isosceles solutions in (B, angle); unknown residuals xd, l13/B^2 at rhod=0.
import numpy as np
from solve_angle import F
from map_angle import tim
def refine(e0,g0,g1):
    # follow timing branch from 90 to g0 then secant in angle on l13
    e=e0;prev=None;g=90.
    for g in np.linspace(90,g0,25):
        en=tim(e if prev is None else 2*e-prev,g)[0];prev,e=e,en
    a=tim(e,g0);b=tim(a[0],g1);ga,gb=g0,g1
    for _ in range(12):
        gc=gb-b[1]*(gb-ga)/(b[1]-a[1]);c=tim(b[0]+(a[0]-b[0])*(gc-gb)/(ga-gb),gc)
        ga,a,gb,b=gb,b,gc,c
        if abs(gb-ga)<1e-9 or b[1]==a[1]:break
    return gb,b
for e0,g0,g1 in((0.03682781313,92.1,92.15),(0.03718014821,88.8,88.85)):
    g,r=refine(e0,g0,g1);iso=np.degrees(np.arccos(r[0]/2))
    f2,rho2,K2=F(r[0],g,'./th_1e-14')
    print("angle=%.9f iso=%.6f B=%.13f l13/B^2=%.2e xd=%.1e K/U0=%.2e rho=%.6f | tighter: l=%.2e xd=%.1e K=%.1e"%(g,iso,r[0],r[1],r[3],r[2],r[4],f2[1],f2[0],K2))
