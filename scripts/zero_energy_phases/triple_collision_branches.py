# scale-invariant orbit leaving the Lagrange homothetic solution: r=(9t^2)^{1/3}, z''=-2z/(z^2+r^2/4)^{3/2}
import numpy as np
from scipy.integrate import solve_ivp
p=(1-np.sqrt(1+10/9))/2; lam=np.sqrt(3)/2; c=9**(1/3)
# use tau: t=tau^3 -> smooth-ish: r=c tau^2, dz/dtau=3tau^2 v, dv/dtau=3tau^2 a
def f(tau,x):
    r=c*tau*tau; q=x[0]**2+r*r/4; return [3*tau*tau*x[1],-6*tau*tau*x[0]/(q*np.sqrt(q))]
for sg in(1,-1):
  for eps in(1e-4,1e-5,1e-6):
    for rt in (1e-12,1e-10):
      t0=-1.; w=sg*eps; z=lam*c*(1)+w; v=-(2/3)*lam*c - p*w   # d/dt |t|^p=-p|t|^{p-1}
      ev=lambda tau,x:x[0]
      S=solve_ivp(f,(-1,60),[z,v],method='DOP853',rtol=rt,atol=1e-16,events=ev)
      z,v=S.y[:,-1]; T=60.**3
      E=v*v/2-2/abs(z); r=c*3600
      print(sg,eps,rt,"crossings",len(S.t_events[0]),"first (t/|t| tau)",S.t_events[0][:3],"end z/r %.4f"%(z/r),"v %.4g E %.4g"%(v,E))
