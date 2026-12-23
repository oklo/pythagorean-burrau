# Limiting problem r=cos^2(psi), dtheta=r dpsi, z''=-2z/(z^2+r^2/4)^{3/2}. Release from rest at binary apocentre (psi=0), height h.
# Find h whose orbit leaves with zero speed at infinity (parabolic) after ONE crossing of z=0. By time reversal these are the
# incoming parabolic orbits that come to complete rest at height h.
import numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import brentq
def f(p,y):
    r=np.cos(p)**2;z,w=y;return [r*w,-2*r*z/(z*z+r*r/4)**1.5]
def E(h,Z=400.):
    ev=lambda p,y:y[1] if y[0]<-1e-9 else -1.   # turn after crossing
    ev.terminal=True;ev.direction=1
    far=lambda p,y:y[0]+Z
    far.terminal=True
    s=solve_ivp(f,(0,60000),[h,0.],method='DOP853',rtol=1e-11,atol=1e-13,events=[ev,far])
    z,w=s.y[:,-1]
    return w*w/2-2/abs(z)   # asymptotic specific energy up to O(1/z^3); negative if it turned
hs=np.linspace(.3,6,400);v=np.array([E(h) for h in hs])
roots=[]
for a,b,x,y in zip(hs[:-1],hs[1:],v[:-1],v[1:]):
    if x*y<0:
        try:
            q=brentq(E,a,b,xtol=1e-10)
            if abs(E(q))<1e-4:roots.append(q)
        except Exception as e:print(e)
print("rest heights:",np.round(roots,6))
