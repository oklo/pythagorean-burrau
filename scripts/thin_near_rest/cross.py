from thinfit import coinc
import numpy as np
from concurrent.futures import ThreadPoolExecutor
bs=np.arange(.0340,.0385,.00022)
with ThreadPoolExecutor(12) as ex:R=list(ex.map(coinc,bs))
S={}
for o in R:
    for r in o:
        for k,(lo,hi) in enumerate([(1.1,1.5),(2.2,2.5),(3.0,3.4),(3.6,4.3)],1):
            if lo<r[3]<hi:S[(k,round(r[0],9))]=r
for k in(2,3,4):
    L=sorted([r for (q,_),r in S.items() if q==k],key=lambda r:r[0]);print("branch",k,"count",len(L))
    for r in L if k==2 else L[::4]:print("  eps=%.11f u=%.9f rho=%.4f l13/eps^2=%+.6f K/U0=%.2e"%(r[0],(1-np.sqrt(1-r[0]**2))/r[0],r[3],r[5]/r[0]**2,r[4]))
