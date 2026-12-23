import numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import fsolve
def end(B,k,T,dense=False):
    A=np.sqrt(1-B*B);m=np.array([A**k,B**k,1.]);q=np.array([[B,0],[0,A],[0,0.]])
    q=q-(m@q)/m.sum()
    def f(t,y):
        r=y[:6].reshape(3,2);a=np.zeros((3,2))
        for i in range(3):
            for j in range(3):
                if i!=j:x=r[j]-r[i];a[i]+=m[j]*x/(x@x)**1.5
        return np.r_[y[6:],a.ravel()]
    s=solve_ivp(f,(0,T),np.r_[q.ravel(),np.zeros(6)],method='DOP853',rtol=1e-13,atol=1e-15);y=s.y
    R=min(np.hypot(*(y[2*i:2*i+2]-y[2*j:2*j+2])).min() for i,j in((0,1),(0,2),(1,2)));return y[:,-1],R,m
B,k,t=0.538079307,1.020257361969,3.40099398*0.538079307**1.5
def F(p):
    y,_,m=end(*p);v=y[6:].reshape(3,2);X=y[4:6]-y[0:2];V=v[2]-v[0];return [V[0],V[1],v[1]@(y[2:4]-(m[0]*y[0:2]+m[2]*y[4:6])/(m[0]+m[2]))]
p=fsolve(F,[B,k,t],xtol=1e-13);y,R,m=end(*p);print("independent: B,k,t",p,"max speed at rest",abs(y[6:]).max(),"closest approach",R);q=y[:6].reshape(3,2);print("rest sides",[np.hypot(*(q[i]-q[j])) for i,j in((1,2),(0,2),(0,1))],"launch",np.sqrt(1-p[0]**2),p[0],1)
