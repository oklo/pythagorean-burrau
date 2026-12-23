# Timing solutions (rho'=0 and x'=0 for pair {1,3}/body 2) at turns 1..6, B in [.15,.70]; signed sqrt(K/U0) there is the only brake residual left.
import subprocess,numpy as np,time
from concurrent.futures import ThreadPoolExecutor
def rows(b0,b1,n,g,exe='./thin'):
    try:o=subprocess.run([exe,repr(float(b0)),repr(float(b1)),str(n),'6',repr(float(g)),'12'],capture_output=True,text=True,timeout=60).stdout
    except subprocess.TimeoutExpired:return {}
    D={}
    for l in o.splitlines():
        p=l.replace('=',' ').split()
        if p[1]!='0' and len(p)>13:D[(float(p[0]),int(p[1]))]=(float(p[3]),float(p[5]),float(p[7]),float(p[9]),float(p[11]),float(p[13]))
    return D
def one(b,k,g):
    D=rows(b,b,1,g);return next((v for (e,n),v in D.items() if n==k),None)
def job(a):
    g,b0,b1=a;n=2500;D=rows(b0,b1,n,g);bs=sorted({b for b,_ in D});out=[];cand=0;t0=time.time()
    for p,q in zip(bs[:-1],bs[1:]):
        if q-p>1.5*(b1-b0)/(n-1):continue
        for k in range(1,7):
            u,v=D.get((p,k)),D.get((q,k))
            if u is None or v is None or u[5]*v[5]>=0 or abs(u[0]-v[0])>.05*u[0] or abs(u[1]-v[1])>.1*u[1]:continue
            cand+=1
            if time.time()-t0>32:continue
            lo,hi,w=p,q,u
            for _ in range(28):
                c=.5*(lo+hi);w=one(c,k,g)
                if w is None:break
                if w[5]*u[5]>0:lo=c
                else:hi=c
            if w is not None and abs(w[5])<1e-3:out.append((g,lo,k,np.sign(w[3])*np.sqrt(w[2]),w[1],w[0]))
    return g,cand,out
E_=np.linspace(.15,.70,13)
t=time.time()
with ThreadPoolExecutor(12) as ex:R=list(ex.map(job,[(g,a,b) for a,b in zip(E_[:-1],E_[1:]) for g in(89.,90.,91.)]))
print("time %.0f"%(time.time()-t))
S=[]
for g in(89.,90.,91.):
    c=sum(r[1] for r in R if r[0]==g);o=[x for r in R if r[0]==g for x in r[2]];S+=o;s=np.array([x[3] for x in o])
    print("angle",g,"candidates",c,"resolved",len(o),"counts |sqrt(K/U0)|<.3,.1,.03,.01,.003:",[int((abs(s)<c).sum()) for c in(.3,.1,.03,.01,.003)],"positive among <.1: %d"%((s>0)&(s<.1)).sum())
    for x in sorted(o,key=lambda x:abs(x[3]))[:4]:print("    B=%.10f turn %d signed=%.5f rho=%.3f t=%.2f"%(x[1],x[2],x[3],x[4],x[5]))
np.save('spin_density.npy',np.array(S))
