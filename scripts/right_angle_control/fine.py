import subprocess,json,numpy as np
from concurrent.futures import ThreadPoolExecutor
n=3000;us=.2+.21*(np.arange(n)+.5)/n
G=[89,89.25,89.5,89.625,89.75,89.875,90,90.125,90.25,90.5,90.75,91]
def run(a):
    g,u=a
    try:
        w=json.loads(subprocess.run(['./tiedg',repr(float(u)),'3'],capture_output=True,text=True,env={'GAM':repr(g)},timeout=5).stdout)['syz'][:12]
        return next((i+1 for i in range(len(w)-1) if w[i]==w[i+1]),0)
    except Exception:return -1
with ThreadPoolExecutor(12) as ex:X=np.array(list(ex.map(run,[(g,u) for g in G for u in us]))).reshape(len(G),n)
print("errors",(X<0).sum())
for g,x in zip(G,X):
    b=(x>0).astype(int);e=np.flatnonzero(np.diff(np.r_[0,b,0]));I=[(us[i],us[j-1],j-i) for i,j in zip(e[::2],e[1::2])]
    I.sort(key=lambda q:-q[2]);print("%.3f"%g,"total %.4f"%b.mean(),"by position",{int(k):round(float((x==k).mean()),4) for k in range(7,12)}," largest u-windows"," ".join("[%.4f,%.4f]"%q[:2] for q in sorted(I[:5])))
