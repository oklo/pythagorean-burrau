# Return map to z=0 and a periodic-orbit search near a long-trapped arrival. Reads all.txt, the output of tangent_growth.
import math,numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import root
def rhs(s,x):
    r=.5*(1+math.cos(s));q=x[0]**2+r*r/4;g=.5*r;q5=q**2.5;fz=-2*(r*r/4-2*x[0]**2)/q5
    return [g*x[1],-2*x[0]*q/q5*g,g*x[3],g*fz*x[2],g*x[5],g*fz*x[4]]
def ret(ph,v):
    # from crossing at pair eccentric angle s=2pi ph, speed v up, to next crossing; reflect; return phase(unwrapped),v, d(t,v)/d(t,v)
    s0=2*math.pi*ph;ev=lambda s,x:x[0] if s>s0+1e-6 else 1.;ev.terminal=True;ev.direction=-1
    # tangent basis in section: dt -> dz=-v dt ; dv
    o=solve_ivp(rhs,(s0,s0+400),[0,v,-v,0,0,1],method='DOP853',rtol=1e-12,atol=1e-14,events=ev)
    if not len(o.t_events[0]):return None
    s1=o.t_events[0][0];x=o.y_events[0][0];v1=-x[1]
    M=np.array([[-x[2]/x[1],-x[4]/x[1]],[-x[3],-x[5]]])
    return s1/2/math.pi,v1,M
if __name__=='__main__':
    seeds=[];
    for l in open('all.txt'):
        p=l.split()
        if p[0]=='X' and p[1]=='0.021462500' and 40<int(p[2])<300: seeds.append((float(p[4]),float(p[6])))
    found={}
    for per in (1,2,3,4,5,6):
        for ph,v in seeds[::9]:
            def F(y):
                a,b=y[0],y[1]
                if b<=.01:return [9,9]
                for _ in range(per):
                    o=ret(a,b)
                    if o is None:return [9,9]
                    a,b=o[0],o[1]
                d=a-y[0];return [d-round(d),b-y[1]]
            try:r=root(F,[ph,v],tol=1e-11)
            except Exception:continue
            if max(map(abs,F(r.x)))<1e-8:
                a,b=r.x;M=np.eye(2);
                for _ in range(per):a,b,m=ret(a,b);M=m@M
                key=(per,round(r.x[0]%1,4),round(r.x[1],4))
                if key not in found:found[key]=(np.trace(M),np.linalg.det(M),a-r.x[0]);print(key,'trace %.5f det %.6f winding %.4f'%found[key],flush=True)
