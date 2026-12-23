import subprocess,numpy as np,sys
from concurrent.futures import ThreadPoolExecutor
def run(b0,b1,n,nm=1,gam=None):
    a=['./thin',repr(float(b0)),repr(float(b1)),str(n),str(nm)]+([repr(gam)] if gam is not None else [])
    R=[]
    for l in subprocess.run(a,capture_output=True,text=True).stdout.splitlines():
        p=l.replace('=',' ').split()
        if p[1]!='0':R.append([float(p[0]),int(p[1]),float(p[3]),float(p[5]),float(p[7]),float(p[9]),float(p[11]),float(p[13])])
    return np.array(R)
def coinc(b0,gam=None,rmax=20):
    # one phase period in B: binary period change dN ~ (3/2) c eps^{-5/2} dB=1
    w=4*b0**2.5; R=run(b0,b0+w,1500,1,gam); out=[]
    if len(R)<3:return out
    for p,q in zip(R[:-1],R[1:]):
        if p[1]==q[1]==1 and q[0]-p[0]<1.5*w/1499 and p[7]*q[7]<0 and p[6]>.6 and abs(p[7])<3 and p[3]<rmax:
            a,b,fa=p[0],q[0],p[7]
            for _ in range(45):
                c=.5*(a+b);r=run(c,c,1,1,gam)
                if len(r)==0:break
                if r[0][7]*fa>0:a=c
                else:b=c
            if len(r):out.append(r[0])
    return out
if __name__=="__main__":
    bs=[.2,.14,.1,.07,.05,.035,.025,.0175,.0125]
    with ThreadPoolExecutor(9) as ex:
        for b,o in zip(bs,ex.map(coinc,bs)):
            for r in sorted(o,key=lambda r:r[3])[:4]:print("eps=%.8f rho=%.3f x=%.4f K/U0=%.3e l13=%+.3e  K/eps^4=%.3g  l13/eps^2=%+.4f"%(r[0],r[3],r[6],r[4],r[5],r[4]/r[0]**4,r[5]/r[0]**2))
