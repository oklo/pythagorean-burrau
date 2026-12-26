import math,numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import brentq
from sideways_at_rests import rhs
def leg(v,x,u,k):return solve_ivp(rhs,(0,2*math.pi*k),[0,v,x,u],method='DOP853',rtol=1e-12,atol=1e-13).y[:,-1]
def par(z):
    c=5/64;w=z
    for _ in range(20):w=z-c/w
    return 2/math.sqrt(w)*(1-c/w/w)
f=lambda v:(lambda y:y[1]-par(y[0]))(leg(v,1,0,40))
V=brentq(f,2.89,2.93,xtol=1e-15);print('V(0)=',V)
for k in(40,150,600):
    c=[]
    for x,u in((1,0),(0,1)):
        z,v,X,U=leg(V,x,u,k);L=z*U-X*v;c.append(((X+L*math.sqrt(z))/z,L))
    A=np.array(c).T;M=A@np.linalg.inv(np.diag([1,-1])@A@np.diag([1,-1]));t=np.trace(M)
    print(round(z,1),'M=',M.round(5).tolist(),'det',round(np.linalg.det(M),6),'trace',round(t,5),'angle/pi',math.acos(t/2)/math.pi if abs(t)<2 else None,flush=True)
