# Count law: N(B) = (1/2) sqrt(rho0^3 (1+A)/(1+A+B)) B^(-3/2) + c0 + O(B). c0 from the restricted problem alone.
import numpy as np
from scipy.integrate import solve_ivp
from scipy.optimize import brentq
P=np.pi/2
def traj(h,T):
    # eccentric anomaly s from apocentre: r=(1+cos s)/2, t=(s+sin s)/4 ; dt=r/2 ds
    f=lambda s,y:[y[1]*(1+np.cos(s))/4,-2*y[0]/(y[0]**2+(1+np.cos(s))**2/16)**1.5*(1+np.cos(s))/4]
    n=2*np.pi*round(T/P);o=solve_ivp(f,(0,n),[h,0],method='DOP853',rtol=1e-12,atol=1e-13);return n/4,o.y[0,-1],o.y[1,-1]
def en(h,T=1500):
    t,z,v=traj(h,T);z=abs(z);q=5/8*1.0;return .5*v*v-2/z+q/(4*z**3)
C={}
for j,h0 in((1,1.169875),(2,2.289656),(3,3.132754),(4,3.862547)):
    a,b=h0-2e-5,h0+2e-5
    h=brentq(en,a,b,xtol=1e-14);c=[]
    for T in(400,1500):
        t,z,v=traj(h,T);c.append((t-np.sqrt(2)/3*abs(z)**1.5/np.sqrt(2))/P)
    C[j]=c[-1];print("branch",j,"h=%.7f"%h,"c0 = %.5f (T=400) %.5f (T=1500)"%tuple(c))
def N0(B):
    A=np.sqrt(1-B*B);r=A*np.sqrt(1+(B/(1+A))**2);return .5*np.sqrt(r**3*(1+A)/(1+A+B))*B**-1.5
B=np.array([.03428206909,.03457620342,.03487673768,.03518389779,.03549792081,.03581905561,.03614756363,.03648371975,.03682781313,.03718014821,.03754104569,.03791084373,.03828989912,.03867858864,.03907731050,.03948648589])
x=N0(B);k=-np.arange(16);r=x-k   # N = x + c(B) must fall by one per member
c=np.round(x[0]+C[2])-r+0  # c(B) with integer fixed by c0
print("N0(B):",np.round(x[[0,9,15]],4));print("needed c(B) for whole count:",np.round(c[[0,5,9,15]],4))
q=np.polyfit(B,c,2);print("extrapolated c at B=0: %.4f  slope %.3f"%(q[2],q[1]),"| linear fit c0 %.4f slope %.3f"%tuple(np.polyfit(B,c,1)[::-1]))
Bs=.037142;print("count at the 90-degree branch crossing B=%.6f: %.3f"%(Bs,N0(Bs)+np.polyval(q,Bs)))
