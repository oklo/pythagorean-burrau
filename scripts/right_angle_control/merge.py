import subprocess,json,numpy as np
from concurrent.futures import ThreadPoolExecutor
def w(u,g):
    return json.loads(subprocess.run(['./tiedg',repr(float(u)),'3'],capture_output=True,text=True,env={'GAM':repr(g)},timeout=5).stdout)['syz'][:12]
st=lambda s:any(s[i]==s[i+1] for i in range(len(s)-1))
def job(g):
    us=np.linspace(.2805,.2840,71);W=[w(u,g) for u in us];out=[]
    for i in range(70):
        if W[i]!=W[i+1]:
            a,b,wa=us[i],us[i+1],W[i]
            for _ in range(26):
                c=(a+b)/2
                if w(c,g)==wa:a=c
                else:b=c
            out.append("%.7f:%s%s>%s%s"%(a,wa,'*' if st(wa) else '',W[i+1],'*' if st(W[i+1]) else ''))
    return g,out
with ThreadPoolExecutor(9) as ex:
    for g,o in ex.map(job,[89.8,89.85,89.9,89.95,89.98,90.,90.02,90.05,90.1]):print(g," | ".join(o))
