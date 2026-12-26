# Thin limit. z: motion along the axis; x: sideways offset/b (linear), x/|z|->1/2 at arrival with no angular momentum.
# Brake needs, at a pair apocentre, z'=0 AND x'=0. One phase a. Find z'=0 cases and read x'.
import math,sys
from scipy.integrate import solve_ivp
from scipy.optimize import brentq
def rhs(s,y):
    z,v,x,u=y;r=.5*(1+math.cos(s));q=z*z+r*r/4;g=r/2;p=q**-1.5
    return [g*v,-2*g*z*p,g*u,g*(-2*x*p+1.5*r*r*x*p/q)]
def run(a,kmax,CY=300,tol=1e-11):
    w=(1.5*math.pi*(CY+a))**(2/3);c=5/64;z=-w-c/w;v=2/math.sqrt(w)*(1-c/w/w)
    e=lambda s,y:y[0]
    o=solve_ivp(rhs,(-2*math.pi*CY,2*math.pi*kmax),[z,v,-z/2,-v/2],method='DOP853',rtol=tol,atol=tol*1e-2,events=e,t_eval=[2*math.pi*k for k in range(-1,kmax+1)])
    return o.y,o.t_events[0]
if __name__=='__main__':
    N=1200;K=5;prev=None
    for i in range(N+1):
        a=i/N;y,te=run(a,K,60,1e-9)
        if prev:
            for k in range(min(y.shape[1],prev[1].shape[1])):
                s=2*math.pi*(k-1);n0=sum(prev[2]<s);n1=sum(te<s)
                if prev[1][1][k]*y[1][k]<0 and n0==n1:
                    try:
                        f=lambda b:run(b,k,300)[0][1][k]
                        r=brentq(f,prev[0]-2e-5,a+2e-5,xtol=1e-12)
                        Y,T=run(r,k,300);print('phase %.8f crossings %d apocentre %d z %.5f  z\' %.1e  sideways: x %.4f x\' %.4f'%(r,n1,k-1,Y[0][k],Y[1][k],Y[2][k],Y[3][k]),flush=True)
                    except Exception as ex:print('skip',a,k,ex)
        prev=(a,y,te)
