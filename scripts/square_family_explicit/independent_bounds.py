"""Offline referee checker. Python integers for all enclosures, floats only for display.
python3 -B bounds.py                 # audit manifest, coverage, all supplied bounds
python3 -B bounds.py boxes 5 224 0 12 1 > boxes.txt  # j, first, last (0=infty), phase parts, x parts
"""
import sys, re, hashlib
from pathlib import Path
from fractions import Fraction
from functools import lru_cache
from math import isqrt, comb

S = 1 << 160
def ceildiv(n,d):
    return -((-n)//d)

class I:
    __slots__ = ('l','h')
    def __init__(self,l,h):
        assert l <= h
        self.l,self.h=l,h
    def __add__(self,b):
        b=num(b)
        return I(self.l+b.l,self.h+b.h)
    __radd__=__add__
    def __neg__(self):
        return I(-self.h,-self.l)
    def __sub__(self,b):
        return self+(-num(b))
    def __rsub__(self,b):
        return num(b)+(-self)
    def __mul__(self,b):
        if type(b) is int and b>=0:
            return I(self.l*b,self.h*b)
        b=num(b)
        p=(self.l*b.l,self.h*b.h,self.l*b.h,self.h*b.l)
        return I(min(p)//S,ceildiv(max(p),S))
    __rmul__=__mul__
    def __truediv__(self,b):
        b=num(b)
        assert b.l>0
        return I(self.l*S//(b.h if self.l>=0 else b.l),
                 ceildiv(self.h*S,b.l if self.h>=0 else b.h))
    def __rtruediv__(self,b):
        return num(b)/self
    def __pow__(self,n):
        assert type(n) is int and n>=0
        z=num(1)
        for _ in range(n):
            z=z*self
        return z
    def __repr__(self):
        return '[%.12g,%.12g]'%(self.l/S,self.h/S)
def num(x,d=1):
    if isinstance(x,I):
        assert d==1
        return x
    assert type(x) is int and type(d) is int and d>0
    return I(x*S//d,ceildiv(x*S,d))
def up(a):
    return I(a.h,a.h)
def span(a,b):
    return I(num(a).l,num(b).h)
def sym(a):
    assert a.h>=0
    return I(-a.h,a.h)
def root(x):
    x=num(x)
    assert x.l>=0
    return I(isqrt(x.l*S),isqrt(x.h*S)+1)
def odd_series(z,atan):
    # arctan z or atanh z, |z|<=0.34. Bound the entire remaining series geometrically.
    assert 100*max(abs(z.l),abs(z.h))<=34*S
    sq=z*z
    p=z
    y=num(0)
    for k in range(56):
        y+=p/(2*k+1)
        p*=(-sq if atan else sq)
    return y+sym(2*num(max(-p.l,p.h),S))
def atan(z):
    return odd_series(z,True)
pi=16*atan(num(1,5))-4*atan(num(1,239))
log2=2*odd_series(num(1,3),False)
def log(x):
    assert x.l>0
    k=x.l.bit_length()-S.bit_length()
    t=x/(1<<k) if k>=0 else x*(1<<-k)
    return k*log2+2*odd_series((t-1)/(t+1),False)
def trig(x,cos=False):
    # Taylor up to degree 37, plus geometric bound for the rest.
    assert max(-x.l,x.h)<=3*S
    y=num(0)
    t=num(1) if cos else x
    for i in range(1 if cos else 2,39,2):
        y+=t
        t=-t*x*x/(i*(i+1))
    return y+sym(num(2*max(-t.l,t.h),S))
def inverse(target):
    # Only used after adding 13 periods. Separate endpoint bisections.
    def H(t):
        z=I(t,t)
        return z+trig(z)
    lo=-3*S
    hi=3*S
    assert H(lo).h<=target.l and H(hi).l>=target.h
    ends=[]
    for lower in (True,False):
        a,b=lo,hi
        for _ in range(82):
            m=(a+b)//2
            left=(H(m).h<=target.l) if lower else (H(m).l<target.h)
            if left:a=m
            else:b=m
        ends.append(a if lower else b)
    assert H(ends[0]).h<=target.l and H(ends[1]).l>=target.h
    return I(*ends)

# Positive monomial coefficients of int_0^1 (z+(1-z)*v^2)^4 dv
pcoef=[comb(4,i)*sum((-1)**k*comb(i,k)*num(1,9-2*i+2*k) for k in range(i+1))
       for i in range(5)]
assert all(c.l>0 for c in pcoef)
def poly(t):
    return sum(c*t**i for i,c in enumerate(pcoef))
def Jint(k):
    # Integrate at the largest kappa. Monotonicity proved in REPORT.md.
    def primitives(t):
        u=-log(1-t)
        v=log(t)+u
        return (v-1/t-1/(2*t*t),v-1/t,v,u,u-t)
    terms=[k*k*(a-b) for a,b in zip(primitives(num(9,10)),primitives(k))]
    return terms[0],sum(c*v for c,v in zip(pcoef,terms))

@lru_cache(None)
def Jgrid(k):
    # Replicate the two 4000-cell upper sums for comparison only.
    n=4000
    a=b=0
    for i in range(n):
        if (i+1)*81*S*S < 100*n*k*k:continue
        z=ceildiv(9*S,10)
        if i:
            z=min(z,ceildiv(k*S,isqrt(i*S*S//n)))
        a+=ceildiv(S*S,S-z)
        # p(z/S) using the positive monomial expansion
        p=sum(ceildiv(c.h*z**j,S**j) for j,c in enumerate(pcoef))
        b+=ceildiv(p*S,S-z)
    return num(a,2*n*S),num(b,2*n*S)

K=16
def param(x):
    t=x*x/4
    b=x/(1+t)
    A=(1-t)/(1+t)
    M=2/(1+t)
    N=(2+x)/(1+t)
    invY=x/((1-t)*root(1+t))
    return b,A,M,N,invY

def segment(x,i,n):
    return I(x.l+(x.h-x.l)*i//n,x.l+(x.h-x.l)*(i+1)//n)

def domain(m,n):
    assert m>=26 and (n==0 or n>=m)
    return span(num(1,n*n) if n else 0,num(1,m*m))

def bounds(j,x,replicate=False):
    b,A,M,N,invY=param(x)
    B=up(b)
    kap=K*invY
    km=up(kap)
    assert km.h<num(24,1000).l
    w=root(M/2)
    a=A/M**2
    V=root(2*N)
    # b log(1/kappa) is increasing on this short interval. Evaluate only at max x.
    bx,_,_,_,iy=param(up(x))
    blog=(B*num(1001,1000) if replicate else bx)*log(1/(K*iy))
    i3=(2*kap+num(2,3))/(64*V)
    if not replicate:
        i3=root(1-kap)*(2+4*kap)/(3*64*V)
    E,psi,delta,lam=B/8,B,25*B,num(101,100)
    for iteration in range(50):
        rho=(1+E)**2
        T=2*E*(1+E)+rho*psi
        q=rho/(M*K)
        assert q.h<S
        eps=B**2*rho**3/(K*M**2)+5*(rho/M)**4/(K**2*(1-q)**2)
        al=3*a*rho**2/2+eps
        be=9*a*T**2/2+eps
        ga=3*a*rho*T+eps
        assert be.h<al.l
        w2=a*(rho**2+3*T**2)/2+eps
        Gh=root(rho**2+3*T**2)+3*(B*rho/M)**2/K+8*(rho/M)**3/(K**2*(1-q)**2)
        extra=16*N*(ga*lam)**2/(3*K**2)
        mx=num(max((al/3).h,w2.h),S)
        Ce=M**2/A*(2*mx*(num(10000001,10000000) if replicate else 1)+32*(ga*lam)**2/(9*K**2))
        pre=root(rho)*(Ce+rho*Gh)/(2*w)
        cc=1/w+4*delta
        bi=lam*(4*B+2*blog)/(6*N)
        J=pre*lam*(2*bi+cc*B*i3)
        drift=2*ga*lam**2/(3*K*K)
        rhs=[B*pre*(2*lam*i3+cc/K**3),B/M+drift,(2+E)*(2*J+cc*E),1/root(1-(al+extra)/K**2)]
        if iteration>=18 and all(y.h<t.l for y,t in zip(rhs,[E,psi,delta,lam])):
            break
        inflate=num(1001,1000) if replicate else num(10001,10000)
        E,psi,delta=[up(y*inflate) for y in rhs[:3]]
        lam=up(1+(rhs[3]-1)*inflate+num(1,10**15))
    else:raise ArithmeticError("no strict bootstrap")
    assert E.h<num(18,10**6).l and psi.h<num(8,10**4).l
    # Averaging
    g=root((1-kap)/K)
    mu=root(1+(be+extra)/K**2)
    nu=1+al/K**2+32*N*(ga*lam)**2/(9*K**2)+8*mu**2
    G0=num(2189,10000)/(2*w)
    err=(rho-1)*(3*rho**2+num(5,8))
    z=root(km/(1-km))
    F=span(3*(pi/2-atan(z))+z/(1+z*z),3*pi/2)
    br=2*g+root(invY)*F
    top=root(invY)*(num(2,3)+3*atan(num(1,3))+num(3,10))
    mid=br-top
    assert mid.l>0
    exactA,exactB=Jint(km)
    if replicate:
        ja,jb=Jgrid(km.h)
        assert exactA.h<ja.l and exactB.h<jb.l
    else:
        ja,jb=exactA,exactB
    # Preserve the original repeated uses of N in comparison mode.
    ibp=G0*N*nu*lam*2*jb/((2*N)**2*K**2) if replicate else G0*nu*lam*jb/(2*N*K**2)
    osc=lam**3*(3*a*N/2*((G0+err*cc)*mu*ja/(2*N*K**2)
            +ibp+err*mu*lam*mid/(3*N*V))
            +(be*mid/6+extra*g)/V)
    rate=span(1-2*(be+extra)/K**2,lam**3)
    excess=5*a*mid*rate/(32*V)+sym(osc)+span(-(be*top/6+extra*g)/V,lam**3*(al*top/6+extra*g)/V)
    # Energy at K, subtract the centrifugal term only once.
    pk=poly(km)
    if replicate:
        pk=sum(num(comb(4,i),9-2*i)*km**i for i in range(5))
    v0=V*g
    idd=N*nu*lam*2*g*pk/(K**4*V) if replicate else nu*lam*v0*pk/K**4
    oscH=3*a*N/2*((G0+err*cc)*mu*v0/K**4+G0*idd+2*err*mu*lam/(3*K**3))
    oscH+=N*be/(3*K**3)+extra*N*g*g/K**2
    Hmean=-5*a*N*(1-kap**3)/(16*K**3)
    vr=root(v0**2+2*(Hmean+sym(oscH))-span(0,extra*v0**2/K**2))
    # Clock
    t=up(x*x/4)
    c1=num(3,32)/root((1+x/2)**5)
    c1=span(c1,num(3,32))
    c2=span(-3*(1+t)/16-t*(1+t)**2/4,num(-3,16))
    df=root(x)*(c1+c2*(1-span(0,x)/4+c1*x*x))/2
    fall=64*(num(2,3)+kap/5+3*kap**2/28*span(1,1/root((1-kap)**5)))/V
    phase=2*pi*(num(j,8)+df)+root(8*M)*(excess+sym(delta)-fall)
    vt=sym(N*ga*lam*i3/K)
    angle=-atan(b/M)+sym(drift)
    return dict(E=E,delta=delta,Psi=psi,vr=vr,phase=phase,excess=excess,osc=up(osc),
                A=A,b=b,M=M,w=w,angle=angle,vt=vt,e=-M+sym(B*Ce/K**3))

def boxes(j,m,n,ns,nx):
    assert 4<=j<=7 and ns>0 and nx>0
    print(ns*nx)
    for k in range(nx):
        b=bounds(j,segment(domain(m,n),k,nx))
        # Translate by 13 turns; the simultaneous sign change of (u,p) is immaterial.
        phase=inverse(b['phase']+26*pi)
        sp=trig(b['angle'])
        cp=trig(b['angle'],True)
        W=b['vr']
        T=b['vt']
        for i in range(ns):
            z=segment(phase,i,ns)/2
            rad=up(num(z.h-z.l+2,2*S))
            z=num((z.l+z.h)//2,S)
            cu=trig(z,True)
            su=trig(z)
            E=sym(b['E'])
            pad=E+sym(rad**2/2)
            row=[b['A'],E,cu+pad,b['w']*E,b['w']*(pad-su),b['e'],
                 K*sp,K*cp,-W*sp+T*cp,-W*cp-T*sp,b['b'],-rad*su,-rad*b['w']*cu]
            print(*(p for r in row for p in (r.l//(S>>48),ceildiv(r.h,S>>48))))

def parse_logs():
    logs=Path('logs')
    manifest=(logs/'SHA256SUMS').read_text().splitlines()
    entries={}
    for row in manifest:
        digest,name=row.split()
        assert name not in entries and re.fullmatch(r'(single|tail)_[0-9_]+\.txt',name)
        assert hashlib.sha256((logs/name).read_bytes()).hexdigest()==digest
        entries[name]=(logs/name).read_text().splitlines()
    assert sorted(entries)==sorted(f.name for f in logs.glob('*.txt'))
    singles=set()
    tails={}
    metrics=[]
    for f,lines in entries.items():
        if f.startswith('single'):
            assert len(lines)==1
            r=re.fullmatch(r'PASS m=(\d+) steps=(\d+) margin=(\S+) Z=(\S+) min_dist2>=(\S+) why=0',lines[0])
            m=int(r[1])
            assert f=='single_%d.txt'%m and int(r[2])>0 and Fraction(r[4])>2
            singles.add(m)
            metrics.append((f,Fraction(r[3]),Fraction(r[5]),int(r[2])))
            continue
        assert len(lines)==2
        r=re.fullmatch(r'PASS j=([4-7]) m in \[(\d+),(inf|\d+)\] pieces=(\d+) least_margin=(\S+) min_dist2>=(\S+) steps=(\d+)',lines[1])
        j,m,n=int(r[1]),int(r[2]),int(r[3]) if r[3]!='inf' else 0
        assert f=='tail_%d_%d_%d.txt'%(j,m,n) and (n==0 or m<=n)
        assert int(r[7])>=int(r[4])>0
        metrics.append((f,Fraction(r[5]),Fraction(r[6]),int(r[7])))
        assert lines[0].startswith('j=%d m1=%d m2=%d K=16 '%(j,m,n))
        d=dict(field.split('=') for field in lines[0].split())
        tails[j,m,n]=(int(r[4]),d)
    assert min(min(a,b) for _,a,b,_ in metrics)>0
    for j,res in [(4,4),(5,7),(6,2),(7,5)]:
        assert (4*res**3-res)%8==j
        start=min(m for a,m,n in tails if a==j and n==0)
        for k in range(4,start):
            if k%8==res:
                assert k in singles or any(a==j and m<=k and (n==0 or k<=n) for a,m,n in tails)
    assert all(m>=4 for m in singles)
    print('SHA256 verified',len(entries),'singles',sorted(singles),'tails',len(tails),
          'pieces',sum(v[0] for v in tails.values()),'steps',sum(row[3] for row in metrics))
    for i in (1,2):
        t=min(metrics,key=lambda t:t[i])
        print(('min margin','min d^2')[i-1],t[0],float(t[i]))
    return singles,tails

def audit():
    singles,tails=parse_logs()
    keys=['E','delta','vr','phase']
    worst={k:Fraction(0) for k in keys}
    inner={k:0 for k in keys}
    for (j,m,n),(pieces,d) in sorted(tails.items()):
        comparison=bounds(j,domain(m,n),True)
        own=bounds(j,domain(m,n))
        for k in keys:
            logval=list(map(Fraction,d[k].strip('[]').split(',')))
            def endpoints(out):
                return ([Fraction(out[k].l,S),Fraction(out[k].h,S)] if len(logval)==2
                        else [Fraction(out[k].h,S)])
            err=max(abs(a-b) for a,b in zip(logval,endpoints(comparison)))
            if len(logval)==1:err/=logval[0]
            worst[k]=max(err,worst[k])
            v=endpoints(own)
            if v[-1]<=logval[-1] and (len(v)==1 or v[0]>=logval[0]):inner[k]+=1
        if m in (26,28,29,31,224,632) or (j==7 and m==70):
            print('j,m,n',j,m,n)
            for k in keys:print(k,d[k],comparison[k],own[k])
    print('max replica deviations (relative for scalars)',{k:float(v) for k,v in worst.items()})
    print('tighter within printed',inner)
if __name__=='__main__':
    if len(sys.argv)==1:audit()
    else:
        assert sys.argv[1]=='boxes'
        boxes(*map(int,sys.argv[2:]))
