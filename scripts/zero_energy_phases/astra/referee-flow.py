"""
Independent a posteriori proof for closed phase intervals. Python integers only
in the proof. Float conversions are for the human-readable diagnostics.
Use python3 -B referee-flow.py. No data read from the submitted computations.
The tail inequalities are derived in REVIEW.md.

All scalar bounds are in units 1/S unless their scale is stated separately.
Each step has local coordinate X in [0,1], length h in psi. Z,V are arbitrary
trial polynomials, G approximates (Z^2+R^2/4)^(-3/2). The checks are on their
whole residuals with exact finite products. No derivative of the step map.
"""
from math import isqrt, factorial
from functools import lru_cache
from fractions import Fraction as F
import sys

if not __debug__:
    raise RuntimeError("Run with assertions enabled")
S = 1 << 116
N = 1 << 13                      # angular ticks per pi
D = 18                           # degree used in the trial

def ceildiv(n,d):
    assert d>0
    return -((-n)//d)

def atan1(n):
    return sum(F((-1)**j, (2*j+1)*n**(2*j+1)) for j in range(40))

p0 = 16*atan1(5)-4*atan1(239)
rho = F(16,81*5**81) + F(4,81*239**81)
PI = int(S*p0)
assert PI < S*(p0-rho) < S*(p0+rho) < PI+1
assert F(4**81,factorial(81)) < F(1,S)

def root3(x):
    a,b = 0,1
    while b**3<=x: b*=2
    while b-a>1:
        c=(a+b)//2
        if c**3<=x:a=c
        else:b=c
    return a

def incoming(m,lo,hi):
    # w^3 = [(m+alpha)*3*pi/2]^2. Bound the entire continuum at once.
    a = root3(int((F(3,2)*PI*(m+lo))**2*S))
    b = 1+root3(int((F(3,2)*(PI+1)*(m+hi))**2*S))
    assert 28*S < a <= b
    def zmag(w):return w+(5*S*S)//(64*w)
    def vel(n,d):
        return (2*S*S*(64*n*n-5*S*S))//(d*64*n*n)
    # widen even the analytic tail bounds, throughout using the smaller w
    dz=ceildiv(15*S**4,1000*a**3)
    dv=ceildiv(9*S**6,100*a**4*isqrt(a*S))
    zl,zu=-zmag(b)-1-dz,-zmag(a)+dz
    vl,vu=vel(a,isqrt(b*S)+1)-dv,vel(b,isqrt(a*S))+1+dv
    z,v=(zl+zu)//2,(vl+vu)//2
    return z,v,zu-z,vu-v

@lru_cache(None)
def binary(i,step):
    # Use floor(pi*S), hence argument error < 3 units. For exp(i*arg),
    # term error <= sum(4^j/j!) < 55 units from integer floors. Sum to 80.
    assert 0<step<=N//8
    t=((i+N//2)%N-N//2)*2*PI//N
    co=si=0
    term=S
    for j in range(81):
        p=term if j%4<2 else -term
        if j%2: si+=p
        else: co+=p
        term=term*t//(S*(j+1))
    # r=(1+cos(2*psi))/2. Local argument slope 2h < 1.
    h=PI*step//N
    c,s=co,si
    R=[]
    for j in range(D+1):
        R.append((c+(S if j==0 else 0))//2)
        c,s= -2*h*s//(S*(j+1)),2*h*c//(S*(j+1))
    # coefficient errors < 10000 units each, plus analytic remainder
    dr=(D+1)*10000+ceildiv((2*(h+2))**(D+1), S**D*factorial(D+1))
    # true h lies between h and h+2 units
    elapsed=ceildiv((h+2)*(sum(ceildiv(c,j+1) for j,c in enumerate(R))+dr),S)
    halfsq=[coeff(R,R,k)//(4*S) for k in range(D)]
    return h,R,dr,elapsed,halfsq

def coeff(A,B,k):
    return sum(A[i]*B[k-i] for i in range(k+1))

def mul(A,B):
    # exact, no rescaling
    P=[0]*(len(A)+len(B)-1)
    for i,x in enumerate(A):
        for j,y in enumerate(B):
            P[i+j]+=x*y
    return P

def norm(P):return sum(map(abs,P))

def trial(z,v,h,R,halfsq):
    # Untrusted prediction via coefficient matching. Approximate q^3 G^2=1.
    Z,V=[z],[v]
    Q,QQ,T,G,GG,B=[],[],[],[],[],[]
    for k in range(D):
        Q.append(coeff(Z,Z,k)//S+halfsq[k])
        QQ.append(coeff(Q,Q,k)//S)
        T.append(coeff(Q,QQ,k)//S)
        if k==0:
            G.append(isqrt(S**3//T[0]))
            GG.append(G[0]*G[0]//S)
        else:
            GG.append(0)
            b=sum(G[j]*G[k-j] for j in range(1,k))
            G.append(-(b*T[0]+coeff(T,GG,k)*S)//(2*G[0]*T[0]))
            GG[k]=(b+2*G[0]*G[k])//S
        B.append(coeff(R,Z,k)//S)
        Z.append(h*coeff(R,V,k)//((k+1)*S*S))
        V.append(-2*h*coeff(B,G,k)//((k+1)*S*S))
    return Z,V,G

def defects(h,R,dr,Z,V,G):
    # p=4*Q in units S^-2. Control 1-Q^3 G^2 in units 1/(64 S^8).
    p=[4*z+r for z,r in zip(mul(Z,Z),mul(R,R))]
    E=mul(mul(p,p),mul(p,mul(G,G)))
    E[0]-=64*S**8
    err=ceildiv(norm(E),64*S**7)
    assert G[0]>0 and err<S//2
    # Thus |G-Q^(-3/2)| <= err*Q^(-3/2), by sign and continuity.
    A=[-h*c for c in mul(R,V)]
    B=[2*h*c for c in mul(mul(R,Z),G)]
    for j in range(1,D+1):
        A[j-1]+=j*Z[j]*S*S
        B[j-1]+=j*V[j]*S**3
    # physical force times r has modulus <=2|r|/q and r derivative <=4/q
    return (ceildiv(norm(A),S*S)+ceildiv((2*S+h*dr)*norm(V),S*S),
            ceildiv(norm(B),S**3),err)

def step_check(i,n,state):
    z,v,ez,ev=state
    h,R,dr,dt,half=binary(i%N,n)
    assert dt>0
    Z,V,G=trial(z,v,h,R,half)
    dz,dd,eta=defects(h,R,dr,Z,V,G)
    # Symmetric candidate tube about Z. Solve the error comparison anew
    # if the first radius is insufficient. No validity assumed from trial().
    radius=ez+ceildiv(2*ev*dt,S)+2*dz+1000
    rl=max(0,R[0]-norm(R[1:])-dr)
    rh=abs(R[0])+norm(R[1:])+dr
    for _ in range(8):
        zl=max(0,abs(z)-norm(Z[1:])-radius)
        zh=abs(z)+norm(Z[1:])+radius
        q=(4*zl*zl+rl*rl)//(4*S)
        if q<=S//9000:return None
        # h and r errors, plus Q^(-3/2) relative defect times |2 h R|/q
        dv=dd+ceildiv(4*S+4*h*dr,q)+ceildiv(2*h*rh*eta,q*S)
        # exact |df/dz|=2|2 Z^2 - r^2/4| / q^(5/2)
        num=max(8*zh*zh-rl*rl,rh*rh-8*zl*zl)
        K=ceildiv(num*S*S,2*q*q*isqrt(S*q))
        # exp(dt [[0,1],[K,0]]) applied to starting radii + uniform defects
        x=ceildiv(dt*dt*K,S*S)
        if x>=S:return None
        ch=ceildiv(2*S*S,2*S-x)
        sh=ceildiv(6*S*dt,6*S-x)
        a,b=ez+dz,ev+dv
        f=ceildiv(ch*a+sh*b,S)
        g=ceildiv(ch*b*S+K*sh*a,S*S)
        if f>=radius:
            radius=f+1+f//16
            continue
        # Additional checks for the positive-mass transfer in Section 6.3
        assert norm(V)+g<120*S
        if i>=0:assert zh<=101*S
        q0=q-ceildiv(S,10**6)
        rate=max(S,ceildiv(2*S**3,q0*isqrt(q0*S)))
        cost=ceildiv((h+2)*rh*rate,S*S)
        return (sum(Z),sum(V),f,g),cost,q
    return None

def display(X):
    return ' '.join('%.10g'%(x/S) for x in X)

def certify(m,lo,hi):
    assert 0<lo<=hi<1 and m>0
    print('alpha',lo,'to',hi,'m',m,flush=True)
    i=-m*N
    X=incoming(m,lo,hi)
    cost=0
    small=S
    count=0
    while i<3*N:
        if i==0:
            print('  at zero (z v dz dv)',display(X),flush=True)
            # Also cover an extra independent perturbation of each coordinate.
            z,v,d,e=X
            X=(z,v,d+ceildiv(S,10**8),e+ceildiv(S,10**8))
        if i>=0:
            z,v,d,e=X
            if z-d>3*S//5+1 and v>e and (H:=(v-e)**2//(2*S)-ceildiv(2*S*S,z-d))>S//1000:
                print('  terminal (z v dz dv)',display(X))
                print('  psi/pi',F(i,N),'steps',count,'H lower, growth upper, q lower',display([H,cost,small]),flush=True)
                assert cost<=240*S
                return
        n=N//8 if i<-4*N else (N//32 if i<-N else N//256)
        if i<0:n=min(n,-i)
        while True:
            result=step_check(i,n,X)
            if result is not None:break
            assert n>1,(i,display(X))
            n//=2
        X,increment,q=result
        if i>=0:
            cost+=increment
            small=min(small,q)
        i+=n
        count+=1
    raise AssertionError('no test')

if __name__=='__main__':
    cases=[(32,'0.5999','0.6001'), (192,'0.34999999','0.35000001')]
    if sys.argv[1:]==['--edges']:
        cases=[(64,'0.470','0.47002'),(64,'0.91999','0.920'),
               (640,'0.29999999','0.30000001'),(256,'0.36499999','0.365')]
    elif len(sys.argv)>1:
        cases=[(int(sys.argv[1]),*sys.argv[2:])]
    for m,lo,hi in cases:certify(m,F(lo),F(hi))
    print('All selected intervals passed.')
