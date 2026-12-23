import numpy as np
from scipy.integrate import solve_ivp
G=lambda s:3/32*np.sin(s)+3/64*np.sin(2*s)-np.sin(s)**3/48
th=lambda y:-y**1.5/3+5/128/y**.5+(75/163840-945/819200)*y**-2.5
def H(y,s):
    h=-5/32/y**3
    for _ in range(5):v=np.sqrt(4/y+2*h);h=-5/32/y**3-.75*G(s)*v/y**4+3/128*63/64/y**5
    return h
def sof(L):
    L=(L+np.pi)%(2*np.pi)-np.pi;s=L/2
    for _ in range(300):s-=(s+np.sin(s)-L)/(1+np.cos(s)+1e-4)
    return s
for chi in(.3,2.,4.4):
    y0=300.;s=sof(chi+4*th(y0));w=-np.sqrt(4/y0+2*H(y0,s))
    # integrate in theta-like variable s with theta as a state; use deviation-friendly tolerances
    f=lambda s,u:[u[1]*(1+np.cos(s))/4,-.5*u[0]*(1+np.cos(s))/(u[0]**2+(1+np.cos(s))**2/16)**1.5]
    evs=[]
    for Y in(100.,50.,30.):
        e=lambda s,u,Y=Y:u[0]-Y
        evs.append(e)
    o=solve_ivp(f,(s,s+4*y0**1.5/3+20),[y0,w],method='DOP853',rtol=3e-14,atol=1e-16,events=evs)
    t0=(s+np.sin(s))/4-th(y0)
    for Y,S,U in zip((100,50,30),o.t_events,o.y_events):
        S=S[0];w1=U[0][1];t=(S+np.sin(S))/4-t0;e1=t-th(Y);e2=.5*w1*w1-2/Y-H(Y,S)
        print("chi=%.1f y=%3d time error %.2e (claimed %.2e)  energy error %.2e (claimed %.2e)"%(chi,Y,e1,.18*Y**-3.5+.02*Y**-4,e2,3*Y**-6+.4*Y**-6.5))
