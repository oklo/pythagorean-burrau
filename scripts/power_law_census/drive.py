# usage: drive.py outfile depth tol threads "g,k g,k ..."   (55 slices of [.15,.70], 11 base intervals each)
import sys,subprocess,time
from concurrent.futures import ThreadPoolExecutor
out,d,tol,th=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4]);cfg=[c.split(',') for c in sys.argv[5].split()]
t=time.time()
def j(a):
    (g,k),i=a;return subprocess.run(['nice','-n','10','./census',repr(.15+i/100),repr(.16+i/100),'12',g,k,tol,'1',d],capture_output=True,text=True).stdout
with ThreadPoolExecutor(th) as ex:o=list(ex.map(j,[(c,i) for i in range(55) for c in cfg]))
assert all('\nE' in '\n'+x for x in o)
open(out,'w').write(''.join(o));print(out,'time %.0f'%(time.time()-t))
