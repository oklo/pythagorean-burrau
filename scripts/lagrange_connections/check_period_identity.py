# check 2U0 T' + 3 U0' T = int (dK/du|_v + dU/du|_r) dt on the F30 mass family (general shapes)
import json,numpy as np
from scipy.integrate import solve_ivp
d=json.load(open('data/f30_extended_continuation.json'))
by={m['id']:m['parameters_x_y_tau_m1_m2'] for m in d['members']};S=[by[i] for i in d['display_order_ids']]
S=np.array(sorted(S,key=lambda s:s[4]))
from numpy.polynomial import polynomial as Po
def U0(x,y,m):
    r1=np.array([-.5,0]);r2=np.array([.5,0]);r3=np.array([x,y])
    return m[0]*m[1]/1+m[0]*m[2]/np.hypot(*(r3-r1))+m[1]*m[2]/np.hypot(*(r3-r2))
for idx in (40,60,80,100):
    w=S[idx-3:idx+4];h=w[:,4]-S[idx,4]
    if abs(h).max()==0: continue
    x,y,T,m1,m2=S[idx]; m=np.array([m1,m2,1.])
    der=lambda v:np.polyfit(h/abs(h).max(),v,5)[-2]/abs(h).max()
    Tp=der(w[:,2]);U=np.array([U0(s[0],s[1],[s[3],s[4],1.]) for s in w]);Up=der(U)
    def rhs(t,s):
        r=s[:6].reshape(3,2);v=s[6:12].reshape(3,2);a=np.zeros((3,2));dU=0
        for i in range(3):
            for j in range(3):
                if i!=j:
                    q=r[j]-r[i];a[i]+=m[j]*q/np.dot(q,q)**1.5
        dU=m[0]/np.hypot(*(r[1]-r[0]))+m[2]/np.hypot(*(r[1]-r[2]))
        return np.concatenate([v.ravel(),a.ravel(),[.5*np.dot(v[1],v[1])+dU]])
    s0=np.zeros(13);s0[:6]=[-.5,0,.5,0,x,y]
    r=solve_ivp(rhs,(0,T),s0,method='DOP853',rtol=1e-12,atol=1e-13)
    # include CM velocity: total momentum zero already (rest start)
    lhs=2*U0(x,y,m)*Tp+3*Up*T
    print("m2=%.5f T=%.5f T'=%.6f lhs=%.8f rhs=%.8f  endspeed %.1e"%(m2,T,Tp,lhs,r.y[12,-1],abs(r.y[6:12,-1]).max()))
