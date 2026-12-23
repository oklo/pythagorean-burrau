# Unit |q3-q1|=1 at launch. masses (A,B,1), sides r23=A/B, r31=1, r12=1/B; p=(q2-q1).(q3-q1); p=1 right angle at body 3, p=1/2 isosceles.
# state wx wy zx zy h gx gy px py ; X=q3-q1=w^2, dt=|w|^2 ds
import numpy as np
from scipy.integrate import solve_ivp
def init(p,B):
    A=np.sqrt(1-(2*p-1)*B*B);M=1+A
    return A,np.array([1,0,0,0,-M,p-1/M,np.sqrt(1/B**2-p*p),0,0,0.])
def rhs(A,B):
    M=1+A;a=A/M;b=1/M;nu=1+B/M
    def f(s,y):
        wx,wy,zx,zy,h,gx,gy,px,py,t=y;r=wx*wx+wy*wy;X=wx*wx-wy*wy;Y=2*wx*wy
        ux,uy=gx+b*X,gy+b*Y;vx,vy=gx-a*X,gy-a*Y;c1=(ux*ux+uy*uy)**-1.5;c3=(vx*vx+vy*vy)**-1.5
        Fx,Fy=B*(vx*c3-ux*c1),B*(vy*c3-uy*c1)
        return [zx,zy,.5*h*wx+.5*r*(wx*Fx+wy*Fy),.5*h*wy+.5*r*(wx*Fy-wy*Fx),2*((wx*zx-wy*zy)*Fx+(wx*zy+wy*zx)*Fy),r*px,r*py,-r*nu*(A*ux*c1+vx*c3),-r*nu*(A*uy*c1+vy*c3),r]
    return f
def flow(p,B,S,**k):
    A,y=init(p,B);return solve_ivp(rhs(A,B),(0,S),y,method='DOP853',rtol=1e-13,atol=1e-15,**k)
def res(q):
    y=flow(*q).y[:,-1];return np.array([y[2],y[3],y[5]*y[7]+y[6]*y[8]])
def newton(q):
    q=np.array(q,float);h=np.array([1e-5,1e-10,1e-6])
    for i in range(8):
        r=res(q);J=np.column_stack([(res(q+h*e)-res(q-h*e))/(2*h[j]) for j,e in enumerate(np.eye(3))]);d=-np.linalg.solve(J,r);q=q+d
        print("   ",i,q,"res",np.abs(r).max())
        if abs(d[0])<1e-10:break
    return q,J
if __name__=="__main__":
    for g,B in((92.123529939,0.0368025390341),(88.806855002,0.0371945709023)):
        c=np.cos(np.radians(g));A=B*c+np.sqrt(1-B*B*(1-c*c));p=(1/B**2-(A/B)**2+1)/2
        ev=lambda s,y:y[5]*y[7]+y[6]*y[8] if s>50 else -1.
        ev.direction=-1;ev.terminal=True   # outer maximum after crossing
        S=flow(p,B,400,events=ev).t[-1]
        print("angle",g,"p",p,"S",S)
        q,J=newton((p,B,S));s=np.linspace(0,q[2],400001);o=flow(*q,dense_output=True);Y=o.sol(s);r=Y[0]**2+Y[1]**2
        l=2*(Y[0]*Y[3]-Y[1]*Y[2]);A,_=init(q[0],q[1])
        i=np.flatnonzero((r[1:-1]<r[:-2])&(r[1:-1]<r[2:]))+1
        X=Y[0]**2-Y[1]**2;Z=2*Y[0]*Y[1];d12=np.hypot(Y[5]+X/(1+A),Y[6]+Z/(1+A));d23=np.hypot(Y[5]-A*X/(1+A),Y[6]-A*Z/(1+A))
        print(" p=%.12f B=%.15f S=%.11f t=%.6f"%(*q,Y[9,-1]),"J=\n",J,"cond",np.linalg.cond(J))
        print(" pericentres",len(i),"min|l| there %.3e"%abs(l[i]).min(),"l signs changes",int((np.diff(np.sign(l[i]))!=0).sum()),"min r %.2e"%r.min(),"d12,d23 min",d12.min(),d23.min(),"first l:",l[i][:5],"last l",l[i][-6:])
