# report valleys with true distance to L+ : D=hypot(F,P) relative to sqrt(2(1-kap))*vL-ish; list min ratio per u
import subprocess,sys,numpy as np
from concurrent.futures import ThreadPoolExecutor
def rg(u,kap,n=720,t0=0.,t1=2*np.pi,wmin=1e-9,eps=1e-3,tol=1e-12):
    o=subprocess.run(['./lagrange_flow',repr(float(u)),str(n),repr(float(t0)),repr(float(t1)),repr(eps),repr(tol),repr(kap),repr(wmin)],capture_output=True,text=True).stdout
    return [(float(p[1]),float(p[2]),int(p[4]),int(p[6]),float(p[8])) for p in map(str.split,o.splitlines())]
if __name__=="__main__":
    lo,hi,n,kap,thr=float(sys.argv[1]),float(sys.argv[2]),int(sys.argv[3]),float(sys.argv[4]),float(sys.argv[5])
    us=np.linspace(lo,hi,n)
    with ThreadPoolExecutor(12) as ex:R=list(ex.map(lambda u:rg(u,kap),us))
    for u,r in zip(us,R):
        q=[x for x in r if np.hypot(x[1],x[4])<thr]
        if q: print("%.6f"%u," ".join("%.5f:F%+.4f:P%.3f:n%d"%(x[0],x[1],x[4],x[2]) for x in q))
