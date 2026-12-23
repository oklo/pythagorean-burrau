"""Ordinary numerics: is the true state at Y=16 inside the predicted box?"""
import sys,math,re,subprocess,numpy as np
from scipy.integrate import solve_ivp
m=int(sys.argv[1]);K=16.;j=(4*m**3-m)%8
n=m*m;d=4*n*n+1;b=4*n/d;A=(4*n*n-1)/d;M=1+A;w=math.sqrt(M/2)
def f(s,y):
    u=complex(y[0],y[1]);p=complex(y[2],y[3]);e=y[4];Z=complex(y[5],y[6]);r=abs(u)**2;R=u*u
    a=Z+R/M;c=Z-A*R/M;g=a/abs(a)**3;h=c/abs(c)**3;P=b*(h-g);q=.5*e*u+.5*r*u.conjugate()*P;ed=2*(p*u*P.conjugate()).real;C=-r*(1+b/M)*(A*g+h)
    return [p.real,p.imag,q.real,q.imag,ed,r*y[7],r*y[8],C.real,C.imag]
ev=lambda s,y:math.hypot(y[5],y[6])-K
ev.terminal=True
S=solve_ivp(f,(0,1e7),[0,1,0,0,-M,-A/M,A/b,0,0],method='DOP853',rtol=3e-14,atol=1e-15,events=ev)
y=S.y_events[0][0];Y=math.hypot(y[5],y[6]);vr=-(y[5]*y[7]+y[6]*y[8])/Y
Sg=2*math.atan2(-y[3]/w,y[1]);Lam=Sg+math.sin(Sg)
o=subprocess.run(['./tail',str(j),str(m),str(m),'16','1'],capture_output=True,text=True).stdout.splitlines()[0]
g=lambda k:[float(v) for v in re.search(k+r'=\[([-\d.e]+),([-\d.e]+)\]',o).groups()]
ph,v=g('phase'),g('vr');E=float(re.search(' E=([\\d.e-]+)',o)[1])
c=(ph[0]+ph[1])/2;L=c+(Lam-c+math.pi)%(2*math.pi)-math.pi
print(f"m={m}: phase position in box {(L-ph[0])/(ph[1]-ph[0]):.3f} (width {ph[1]-ph[0]:.3f}); vr position {(vr-v[0])/(v[1]-v[0]):.3f} (width {v[1]-v[0]:.1e}); |u_x|/E={abs(y[0])/E:.4f}; psi+b/M={math.atan2(y[5],y[6])+math.atan(b/M):.1e}; e+M={y[4]+M:.1e}")
