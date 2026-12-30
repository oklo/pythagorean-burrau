"""Independent exact/rational spot tests. No external dependencies."""
from fractions import Fraction as F
from math import gcd, lcm, sqrt, exp, pi
from pathlib import Path
import re

def saddle():
    d=F(1,40)
    r=F(391,1000)
    D=1-2*d-d*d
    c=F(274,100)
    assert r*F('.010')>=F(1,256) and r*F('.009')>=F(1,512)
    assert (c+2*d)**2<D**3*(c+(2+3*c)*d+F('.021'))**2
    assert (2*D+3*(c+2*d)*(1+d))**2<D**5*(2+3*c+F('1.72'))**2
    assert F('.019')+F('.021')/5<d
    assert (7+F('2.64'))-F('4.5')>5
    for n,a,b in [(46,'1e-18','2e-15'),(50,'1e-19','1e-17')]:
        tail=d*3*(n+1)*r**(n+1)
        assert tail<F(a) and (n+1)*tail<F(b)
        print('degree',n,'tail bounds',float(tail),float((n+1)*tail))
    # First derivative of the outgoing frequency. A=1 to first order.
    S=lambda x,n:(x-F('.5'))**(-n)+(x+F('.5'))**(-n)
    lo,hi=F('1.19840614455'),F('1.19840614456')
    assert 2*lo<S(lo,2) and 2*hi>S(hi,2)
    al=2*S(hi,1)-4*hi**2
    ah=2*S(lo,1)-4*lo**2
    xl=lo*(1-ah/2)/(2+2*S(lo,3))
    xh=hi*(1-al/2)/(2+2*S(hi,3))
    assert al<ah<0 and 0<xl<xh and S(hi,3)>F('2.25')
    kl=lo**2*(S(hi,3)-2)+(F('.5')-ah/4)*S(hi,3)-3*S(lo,4)*xh
    kh=hi**2*(S(lo,3)-2)+(F('.5')-al/4)*S(lo,3)-3*S(hi,4)*xl
    assert F('1.06705')<kl<kh<F('1.06706')
    assert (2*F('.56567'))**2*(S(lo,3)-F('2.25'))<kl**2
    assert (2*F('.56568'))**2*(S(hi,3)-F('2.25'))>kh**2
    print('outgoing frequency derivative in (0.56567,0.56568)')
    l=(1+sqrt(7))/2
    w=sqrt(float(S(lo,3))-2.25)/l
    print('approximate q, omega, spacing, clock ratio',1/(2*l),w,pi/w,exp(1.5*pi/w))
    # Compare the shared floating-point endpoints of the author's programs.
    edges=[(int(i),float(a),float(b)) for i,a,b in re.findall(
        r'set -- ([-0-9]+) ([-0-9.]+) ([-0-9.]+)',Path('batch.sh').read_text())]
    assert edges[:2]==[(-1,0,1),(1,0,1)]
    arr=Path('panels.cpp').read_text().split('Cut cuts[]={')[1].split('};')[0]
    cuts=[list(map(float,x.split(','))) for x in re.findall(r'\{([^}]+)\}',arr)]
    assert len(cuts)==4 and len(edges)==7
    x=-8
    for i,(a,b,m,l,r,_,_) in enumerate(cuts):
        assert edges[2+i]==(0,x,a)
        assert a<m-l<m+r<b
        for name in ('panel-%d'%i,'gap-%d-0'%i,'gap-%d-1'%i):
            assert list(map(float,Path(name+'.log').read_text().splitlines()[0].split()[1:]))==[m-l,m+r]
        x=b
    assert edges[-1]==(0,x,8)
    print('all coarse and gap endpoints agree')

def det(rows):
    # Fraction-free elimination, also applicable over Q.
    m=[list(row) for row in rows]
    d,sgn=1,1
    for i in range(len(m)-1):
        k=next((k for k in range(i,len(m)) if m[k][i]),None)
        if k is None:return 0
        if k!=i:m[k],m[i]=m[i],m[k];sgn=-sgn
        for k in range(i+1,len(m)):
            for j in range(i+1,len(m)):
                a=m[k][j]*m[i][i]-m[k][i]*m[i][j]
                if type(a) is int and type(d) is int:
                    assert a%d==0
                    m[k][j]=a//d
                else:m[k][j]=a/d
        d=m[i][i]
    return sgn*m[-1][-1]

def monomials(U,V):
    A=[(i,h) for i in range(U) for h in range(V) if i<2 or h<3]
    D=len(A)
    assert D==3*U+2*V-6
    assert sum(i for i,h in A)==3*U*(U-1)//2+V-3
    assert sum(h for i,h in A)==V*(V-1)+3*(U-2)
    assert len(set(3*i-2*h for i,h in A))==D
    return A

def counts():
    for U in range(2,24):
        for V in range(3,27):monomials(U,V)
    for n in [1,2,5,10,50,100,500,1000,10000]:
        U,V=2*n,3*n
        D,S,R=12*n-6,6*n*n-3,9*n*n+3*n-6
        assert 3*S-2*R==3-6*n
        a=F(2*R,D*(D-1))
        c=F(2*(V-1),D-1)
        assert a>F(1,8) and c>a and c>F(1,2)
        print('n %5d D %6d  Q %.9f  eps %.9f  triple %.9f %.9f'%
              (n,D,a,3*a/2,2*a/3,c/18+4*a/9))
    # Integer hits deliberately dense at cubes of consecutive divisors.
    for n in (1,2,3):
        U,V=2*n,3*n
        A=monomials(U,V)
        d=len(A)
        cubes=range(128,128+d)
        Q=lcm(*cubes)**2
        J=128**3
        assert max(cubes)**3<=2*J and J**2<=Q**3
        def matrix(pairs):return [[j**i*y**h for i,h in A] for j,y in pairs]
        for sign in (-1,1):
            pts=[(k**3,Q+sign*(Q//(k*k))) for k in cubes]
            base=det(matrix(pts))
            assert base and det(matrix([(j,y-Q) for j,y in pts]))==base
            # Small variation (1/k^2) around a noninteger ordinate.
            center=F(5,3)
            pts=[(k**3,center+F(sign,k*k)) for k in cubes]
            raw=det(matrix(pts))
            assert raw and det(matrix([(j,y-center) for j,y in pts]))==raw
            cleared=[]
            scale=1
            for (j,y),row in zip(pts,matrix(pts)):
                r=y.denominator**(V-1)
                assert all((v*r).denominator==1 for v in row)
                cleared.append([int(v*r) for v in row]);scale*=r
            assert det(cleared)==raw*scale
        print('model +/- at %d points, integer determinant bits %d, rational clearing and shifts passed'%(d,base.bit_length()))
    # Distinct exponents fail if both (0,0),(2,3) are included.
    assert det([[1,k**6*F(1,k**6)] for k in (2,3)])==0
    # Exhaustive small primitive triples from c and the smaller leg.
    from math import isqrt
    seen=set();parities=set()
    for c in range(2,1601):
        for a in range(1,isqrt(c*c//2)+1):
            z=isqrt(c*c-a*a)
            if a*a+z*z!=c*c or gcd(a,z)>1:continue
            assert a*a>=c
            t=F(c+z,a)
            p,r=t.numerator,t.denominator
            g=gcd(2*p*r,p*p-r*r)
            assert g in (1,2)
            parities.add(g)
            assert (g*a,g*z,g*c)==(2*p*r,p*p-r*r,p*p+r*r)
            assert p*p<=2*c and r*r*c<=2*a*a
            assert t not in seen;seen.add(t)
    assert parities=={1,2}
    print('primitive triples through 1600',len(seen),'both common factors verified')
if __name__=='__main__':
    saddle()
    counts()
