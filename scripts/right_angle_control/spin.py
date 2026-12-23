import numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import brentq
def spin(u,g):
    c=np.cos(np.radians(g)) if g!=90 else 0.;d=1+u*u;A,B=(1-u*u)/d,2*u/d;s=1/np.sqrt(1-2*A*B*c);A*=s;B*=s
    m=np.array([A,B,1.]);q=np.array([[-.5,0],[.5,0],[(B*B-A*A)/2,A*B*np.sqrt(1-c*c)]])
    def f(t,y):
        r=y[:6].reshape(3,2);a=np.zeros((3,2))
        for i in range(3):
            for j in range(3):
                if i!=j:
                    x=r[j]-r[i];a[i]+=m[j]*x/(x@x)**1.5
        X=r[2]-r[0];V=(y[6:12].reshape(3,2))[2]-(y[6:12].reshape(3,2))[0]
        # spin integrated by its torque for accuracy
        dA=a[2]-a[0]+(m[0]+1)*X/(X@X)**1.5
        return np.concatenate([y[6:12],a.ravel(),[X[0]*dA[1]-X[1]*dA[0]]])
    def ev(t,y):
        X=y[4:6]-y[0:2];V=y[10:12]-y[6:8];return X@V+(1e-9 if t==0 else 0)
    ev.terminal=True;ev.direction=1
    r=solve_ivp(f,(0,2),np.concatenate([q.ravel(),np.zeros(7)]),method='DOP853',rtol=1e-12,atol=1e-15,events=ev)
    y=r.y[:,-1];return y[12],np.hypot(*(y[4:6]-y[:2]))
for u in(.12,.2,.25,.3,.35,.4):
    try: gs=brentq(lambda g:spin(u,g)[0],80,100,xtol=1e-6)
    except Exception as e: gs=float('nan')
    print("u=%.2f"%u,"spin at 88/89/90/91/92:"," ".join("%+.2e"%spin(u,g)[0] for g in(88,89,90,91,92)),"r_min(90)=%.1e"%spin(u,90)[1],"zero-spin angle %.4f"%gs)
