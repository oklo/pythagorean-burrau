import subprocess,json,os,numpy as np,time
from concurrent.futures import ThreadPoolExecutor
rng=np.random.default_rng(1);n=5000
# stratified u, common to all angles
us=.2+.21*(np.arange(n)+rng.random(n))/n
G=[86,88,89,90,91,92,94]
def run(a):
    g,u=a
    try:
        o=subprocess.run(['./tiedg',repr(float(u)),'25'],capture_output=True,text=True,env={'GAM':str(g)},timeout=5).stdout
        d=json.loads(o);return g,u,d['Kmin_over_U0'],d['t_Kmin'],d['verdict'],d['nstut'],d['Herrmax']
    except Exception: return g,u,np.nan,0,0,0,9
t=time.time()
with ThreadPoolExecutor(13) as ex:R=list(ex.map(run,[(g,u) for g in G for u in us],chunksize=1))
A=np.array(R,float);np.save('ctrl.npy',A);print("time",time.time()-t)
print("angle  n   median(K/U0)  frac<1e-2   <1e-3   <3e-4  min    escaped  frac with stutter")
for g in G:
    a=A[(A[:,0]==g)&(A[:,6]<1e-6)];k=a[:,2]
    k=np.where(k>0,k,np.nan)
    f=lambda c:(np.nanmean(k<c),np.sqrt(np.nanmean(k<c)/len(k)))
    print(g,len(a),"%.4f"%np.nanmedian(k)," ".join("%.4f±%.4f"%f(c) for c in(1e-2,1e-3,3e-4)),"%.1e"%np.nanmin(k),"%.3f"%(a[:,4]!=0).mean(),"%.3f"%(a[:,5]>0).mean())
