# Separate double-precision check (Claude) of the four one-dip planar connections. Usage: planar_connections_check.py -3.5
import math,numpy as np
from scipy.integrate import solve_ivp
l=(1+7**.5)/2;L=(1+19**.5)/2
def G(p):
    x,y=p;a=((x-.5)**2+y*y)**-1.5;b=((x+.5)**2+y*y)**-1.5
    return np.array([2*x-(x-.5)*a-(x+.5)*b,2*y-y*(a+b)])
h=3**.5/2;Gxxy=-1.5*h;Gyyy=-4.5*h
ky=Gxxy/2/(2*l*(2*l-1)-4.5);kq=Gyyy/2/(2*L*(2*L-1)-4.5);kx=Gxxy/((l+L)*(l+L-1)-1.5)
S0=-3.
def shot(c,T=7.0):
    # start far back on the unstable manifold (linear approximation), incoming time -T0..0 then join then outgoing
    s=S0;P=math.exp(l*s)/256;Q=c/4096*math.exp(L*s)
    y=np.array([P+kx*P*Q,3**.5/2+Q+ky*P*P+kq*Q*Q,l*P+kx*(l+L)*P*Q,L*Q+ky*2*l*P*P+kq*2*L*Q*Q]);tj=6.0
    f=lambda s:lambda t,y:np.r_[y[2:],G(y[:2])-s*y[2:]]
    kw=dict(method='DOP853',rtol=2.5e-14,atol=1e-16)
    o=solve_ivp(f(-1),(0,-s+tj-5.0),y,**kw) # to log time 1 past the edge
    y=o.y[:,-1];dips=[];rv=lambda sg,Y:Y[0]*Y[2]+Y[1]*Y[3]+2*sg*(Y[0]**2+Y[1]**2)
    seq=[rv(-1,o.y)]
    z=y[:2];v=y[2:]-2*z
    def g(e,w):
        r=e*e;x,yy=w[:2];a=((x-r/2)**2+yy*yy)**-1.5;b=((x+r/2)**2+yy*yy)**-1.5
        return r*np.r_[w[2:],-(x-r/2)*a-(x+r/2)*b,-yy*(a+b)]
    o=solve_ivp(g,(-1,1),np.r_[z,v],**kw);w=o.y[:,-1];seq.append(o.y[0]*o.y[2]+o.y[1]*o.y[3])
    ev=lambda t,y:abs(y[0])**2+y[1]**2-9;ev.terminal=True
    pole=lambda t,y:min(math.hypot(y[0]-.5,y[1]),math.hypot(y[0]+.5,y[1]))-3e-4 if t>.01 else 1.;pole.terminal=True
    left=lambda t,y:(y[0]+1.05) if (t>4.0) else 1.;left.terminal=True
    o=solve_ivp(f(1),(0,T),np.r_[w[:2],w[2:]-2*w[:2]],events=[ev,pole,left],**kw);seq.append(rv(1,o.y))
    s=np.sign(np.concatenate(seq));d=int(((s[:-1]<0)&(s[1:]>0)).sum())
    X=-o.y[0];i=np.argmax((X<1.1)|(X>1.3)) if len(X) else 0
    return o.y[:,-1],d
def side(c):
    y,d=shot(c); return (-y[0]>1.2),d,y
import sys
S0=float(sys.argv[1]);print('start',S0)
for lo,hi in((-4.60,-4.50),(-2.22,-2.15),(-.19,-.15),(.24,.28)):
    a,b=side(lo)[0],side(hi)[0]
    if a==b: print(lo,hi,'no bracket',side(lo),side(hi));continue
    for _ in range(30):
        m=(lo+hi)/2
        if side(m)[0]==a:lo=m
        else:hi=m
    print('connection c=%.9f'%lo,'dips',side(lo)[1])
