"""Exploration only. Estimate escape tests and amplification for a box comparison."""
import math
def trace(a, m=64, N=256):
    h=math.pi/N
    w=(1.5*math.pi*(m+a))**(2/3)
    c=5/64
    X=[-w-c/w,2/w**.5*(1-c/w**2),.014/w**3,.08/w**4.5]
    def f(x,X):
        z,v,u,q=X
        r=math.cos(x)**2
        b=r*r/4
        p=z*z+b
        return r*v,-2*r*z/p**1.5,r*q,2*r*abs(2*z*z-b)/p**2.5*u
    def dt(X,K,t):return [x+t*k for x,k in zip(X,K)]
    zeroes=0
    for i in range(-m*N,3*N):
        if i==0:initial=X[:]
        t=i*h; y=X
        A=f(t,X)
        B=f(t+h*.5,dt(X,A,h*.5))
        C=f(t+h*.5,dt(X,B,h*.5))
        D=f(t+h,dt(X,C,h))
        X=dt(X,[a+2*b+2*c+d for a,b,c,d in zip(A,B,C,D)],h/6)
        z,v,u,q=X
        zeroes+=int(z*y[0]<0)
        if z>.60 and v>0 and (H:=v*v/2-2/z)>.01:
            print('%5.3f %d %.2f [%.7g %.7g %.2g %.2g] z=%.3f v=%.3f err=[%.2g %.2g] H=%.4f errH=%.4g'%(a,zeroes,t,*initial,*X,H,2/z**2*u+v*q))
            break
    else:print('failed',a,X)
if __name__=='__main__':
    for a in [.300,.31,.32,.33,.34,.35,.36,.365,.47,.49,.5,.6,.7,.8,.9,.92]:trace(a)
