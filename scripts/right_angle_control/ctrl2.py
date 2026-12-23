import sys,subprocess,json,numpy as np
from concurrent.futures import ThreadPoolExecutor
rng=np.random.default_rng(77);n=5000
us=.2+.21*(np.arange(n)+rng.random(n))/n
G=[89,89.5,90,90.5,91]
def run(a):
    g,u=a
    try:
        d=json.loads(subprocess.run(['./tiedg',repr(float(u)),'25'],capture_output=True,text=True,env={'GAM':str(g)},timeout=5).stdout)
        return g,u,d['Kmin_over_U0'],d['nstut']
    except Exception:return g,u,np.nan,np.nan
def first(a):
    g,u=a  # deepest separation shortly after launch
    try:
        d=json.loads(subprocess.run(['./tiedg',repr(float(u)),'0.45'],capture_output=True,text=True,env={'GAM':str(g)},timeout=5).stdout);return g,d['rmin']
    except Exception:return g,np.nan
with ThreadPoolExecutor(12) as ex:
    F=np.array(list(ex.map(first,[(g,u) for g in(86,88,89,89.5,90,90.5,91,92,94) for u in us[::50]])))
    for g in sorted(set(F[:,0])):print("first encounter: angle",g,"median closest separation %.2e"%np.nanmedian(F[F[:,0]==g,1]))
    A=np.array(list(ex.map(run,[(g,u) for g in G for u in us])),float)
S={g:(A[A[:,0]==g,3]>0).astype(float) for g in G};K={g:A[A[:,0]==g,2] for g in G}
for g in G:
    d=S[90]-S[g];print(g,"stutter %.4f"%S[g].mean(),"90 minus this: %+.4f ± %.4f"%(d.mean(),d.std()/n**.5),"median K/U0 %.4f"%np.nanmedian(K[g]),"<1e-3: %.4f"%np.nanmean(K[g]<1e-3))
