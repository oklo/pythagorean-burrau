# (a) symbolic-free check of the regularised field: compare pb.py's field with plain Newtonian accelerations at random states.
# (b) launch data: masses proportional to opposite sides. (c) whole orbit with the separate Heggie-regularised C integrator (thin).
import numpy as np,subprocess
from pb import rhs,init
rng=np.random.default_rng(3);worst=0
for _ in range(200):
    A,B=rng.uniform(.5,1.2),rng.uniform(.01,.5);M=1+A;m=np.array([A,B,1.])
    q=rng.normal(size=(3,2));v=rng.normal(size=(3,2));v-=(m@v)/m.sum()
    X=q[2]-q[0];Xd=v[2]-v[0];G=q[1]-(A*q[0]+q[2])/M;P=v[1]-(A*v[0]+v[2])/M
    acc=np.array([sum(m[j]*(q[j]-q[i])/np.linalg.norm(q[j]-q[i])**3 for j in range(3) if j!=i) for i in range(3)])
    Xdd=acc[2]-acc[0];Gdd=acc[1]-(A*acc[0]+acc[2])/M
    w=np.sqrt(complex(*X));r=abs(w)**2;z=np.conj(w)*complex(*Xd)/2   # X_s=2 w z=r Xd => z=conj(w)Xd/2
    h=Xd@Xd/2-M/r
    d=np.array(rhs(A,B)(0,[w.real,w.imag,z.real,z.imag,h,*G,*P,0]))
    # z_s = r*d/dt(conj(w) Xd/2) = r*(conj(z)/r*Xd+conj(w)Xdd)/2
    zs=(np.conj(z)*complex(*Xd)+r*np.conj(w)*complex(*Xdd))/2
    hs=r*(Xd@Xdd+M*(X@Xd)/r**3)
    ref=np.array([z.real,z.imag,zs.real,zs.imag,hs,*(r*P),*(r*Gdd),r])
    worst=max(worst,np.max(abs(d-ref)/(1+abs(ref))))
print("field check, worst relative difference",worst)
for p,B in((2.004837276775,0.036802537619920),(0.438775252808,0.037194605456052)):
    A,y=init(p,B);M=1+A;X=np.array([1,0.]);G=y[5:7]
    q1=-X/M;q3=A*X/M;s=[np.linalg.norm(G-q3),1.,np.linalg.norm(G-q1)]
    print("p=%.6f side/mass ratios"%p,s[0]/A,s[1]/B,s[2]/1.)
    g=np.degrees(np.arccos((1-p)*B/A));print("   angle at body 3 =",g)
    print("   Heggie code:",subprocess.run(['./thin',repr(B),'0','1','1',repr(float(g))],capture_output=True,text=True).stdout.strip())
