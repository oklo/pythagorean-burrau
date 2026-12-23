# For each phase index on branch 2, solve xd=0, l13=0 at rhod=0 in (eps, angle). Double precision, not validated.
import subprocess,numpy as np
from concurrent.futures import ThreadPoolExecutor
def F(e,g,exe='./thin'):
    o=subprocess.run([exe,repr(float(e)),'0','1','1',repr(float(g))],capture_output=True,text=True,timeout=20).stdout.replace('=',' ').split()
    if len(o)<14 or o[1]!='1': raise RuntimeError('no turn')
    return np.array([float(o[13]),float(o[9])/e**2]),float(o[5]),float(o[7])
def solve(e):
    g=90.;e0=e
    try:
        for it in range(14):
            f,rho,K=F(e,g)
            he=1e-7*e**2.5/.035**2.5;hg=1e-4
            J=np.column_stack([(F(e+he,g)[0]-F(e-he,g)[0])/(2*he),(F(e,g+hg)[0]-F(e,g-hg)[0])/(2*hg)])
            d=-np.linalg.solve(J,f);d*=min(1,.02/abs(d[1]),3e-5/abs(d[0]))
            e+=d[0];g+=d[1]
            if abs(d[1])<1e-8 and abs(d[0])<1e-13:break
        f,rho,K=F(e,g);f2,_,K2=F(e,g,'./th_1e-14')
        return e0,e,g,f,rho,K,f2,K2,it,np.linalg.cond(J)
    except Exception as x:return e0,repr(x)
def iso(e): return np.degrees(np.arccos(e/2))
if __name__=='__main__':
    E=[0.03457620342,0.03518389779,0.03581905561,0.03614756363,0.03648371975,0.03682781313,0.03718014821,0.03754104569,0.03791084373,0.03828989912,0.03907731050]
    with ThreadPoolExecutor(11) as ex:
        for r in ex.map(solve,E):
            if len(r)==2:print(r);continue
            e0,e,g,f,rho,K,f2,K2,it,c=r
            print("eps0=%.11f -> eps=%.12f angle-90=%+.7f deg (isosceles %+.4f) rho=%.4f resid=(%.1e,%.1e) K/U0=%.1e | tighter tol: (%.1e,%.1e) K/U0=%.1e it=%d"%(e0,e,g-90,iso(e)-90,rho,*f,K,*f2,K2,it))
