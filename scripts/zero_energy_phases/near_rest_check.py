# Separate double-precision check of near second rests (full three-body problem). Run from the repository root, e.g. with arguments 250 500.
import sys,math
from scipy.integrate import solve_ivp
def go(bv,rt):
    b=bv;A=math.sqrt(1-b*b);M=1+A;N=M+b
    def f(s,y):
        u=complex(y[0],y[1]);p=complex(y[2],y[3]);e=y[4];Z=complex(y[5],y[6]);V=complex(y[7],y[8]);r=abs(u)**2;R=u*u
        a=Z+R/M;c=Z-A*R/M;g=a/abs(a)**3;h=c/abs(c)**3;P=b*(h-g);q=.5*e*u+.5*r*u.conjugate()*P;ed=2*(p*u*P.conjugate()).real;C=-r*(1+b/M)*(A*g+h)
        return [p.real,p.imag,q.real,q.imag,ed,r*V.real,r*V.imag,C.real,C.imag]
    mx=lambda s,y:y[0]*y[2]+y[1]*y[3];mx.direction=-1
    Y0=abs(complex(A/M,-A/b));F=.5*Y0**1.5*math.sqrt(M/N);S=(F+3)*math.pi/math.sqrt(M/2)
    o=solve_ivp(f,(0,S),[1,0,0,0,-M,A/M,-A/b,0,0],method='DOP853',rtol=rt,atol=rt*1e-2,events=mx)
    for y in o.y_events[0][-4:]:
        Z=complex(y[5],y[6]);V=complex(y[7],y[8]);r=y[0]**2+y[1]**2
        print('  heavy max r %.5f |Z| %.5f Z.V %.3e  |V| %.4f  H(=ZxV) %.6f'%(r,abs(Z),(Z*V.conjugate()).real,abs(V),(Z.conjugate()*V).imag))
for n in sys.argv[1:]:
    t=[l.split() for l in open('data/zero_energy_phases/near_rests/%s.txt'%n) if l.startswith('final')][-1]
    b=float(t[4]);print(n,'b',b,'referee r_max',t[10],'H',t[13])
    for rt in(1e-12,2.3e-14):go(b,rt)
