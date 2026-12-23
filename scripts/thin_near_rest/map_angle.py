# Follow each timing solution (xd=0 at rhod=0) in angle; record the leftover spin l13/eps^2.
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from solve_angle import F,iso
E=[0.03457620342,0.03581905561,0.03648371975,0.03682781313,0.03718014821,0.03754104569,0.03791084373,0.03828989912,0.03907731050]
def tim(e,g):
    h=1e-7*(e/.035)**2.5
    for _ in range(12):
        f=F(e,g)[0][0]; s=(F(e+h,g)[0][0]-F(e-h,g)[0][0])/(2*h); d=-f/s; d=max(-2e-5,min(2e-5,d)); e+=d
        if abs(d)<1e-12:break
    f,rho,K=F(e,g); return e,f[1],K,f[0],rho
def follow(e0):
    out={}
    for sgn in(-1,1):
        e=e0;prev=None
        for k in range(0,41):
            g=90+sgn*.1*k
            try:
                guess=e if prev is None else 2*e-prev
                en,l,K,x,rho=tim(guess,g)
            except Exception: break
            if abs(x)>1e-3 or abs(rho-2.366)>.1:break
            prev,e=e,en;out[round(sgn*.1*k,1)]=(en,l,K)
    return e0,out
if __name__=='__main__':
    with ThreadPoolExecutor(9) as ex:R=list(ex.map(follow,E))
    show=[-4,-3,-2,-1.5,-1.3,-1.1,-1,-.8,-.5,-.2,0,.2,.5,1,2,3,4]
    print("angle-90:",show)
    for e0,o in R:
        ks=sorted(o);print("eps0=%.6f iso=%+.3f range[%.1f,%.1f]"%(e0,iso(e0)-90,ks[0],ks[-1])," ".join("%+.5f"%o[k][1] if k in o else "--" for k in show))
        z=[ks[i]-o[ks[i]][1]*(ks[i+1]-ks[i])/(o[ks[i+1]][1]-o[ks[i]][1]) for i in range(len(ks)-1) if o[ks[i]][1]*o[ks[i+1]][1]<0]
        print("    spin zeros at angle-90 =",["%+.4f"%q for q in z])
