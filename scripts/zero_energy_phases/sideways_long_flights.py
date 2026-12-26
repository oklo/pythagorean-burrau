# search: first excursion long, then brake after the 2nd crossing: sign of x' there. parametrize by first crossing phase t0 small>0 with parabolic past
import math,sys
from scipy.optimize import brentq
from sideways_at_rests import run
def seq(a,kmax):return run(a,kmax,100,1e-11)
K=int(sys.argv[1]);j=int(sys.argv[2]);g=(.09/.012)**.125;A0=.012*g**j;A1=A0*g
import numpy as np
prev=None
for a in np.geomspace(A0,A1,170):
    y,te=seq(a,K)
    if prev:
        for k in range(3,K+2):
            s=2*math.pi*(k-1);n0=sum(prev[2]<s);n1=sum(te<s)
            if n0==n1 and n1 in(2,3) and prev[1][1][k]*y[1][k]<0:
                try:
                    r=brentq(lambda b:run(b,k,100,1e-11)[0][1][k],prev[0],a,xtol=1e-13);Y,T=run(r,k,100,1e-11)
                    print('phase %.9f crossings at %s apocentre %d z %.4f x %.4f |z|x\' %.4f'%(r,[round(t/2/math.pi,2) for t in T],k-1,Y[0][k],Y[2][k],abs(Y[0][k])*Y[3][k]),flush=True)
                except Exception as ex:print('skip',ex)
    prev=(a,y,te)
