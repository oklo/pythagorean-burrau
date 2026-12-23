# exact rational derivatives, reduced mod p: independent check of shadow.cpp
from fractions import Fraction as Q
import math
def series(a,b,c,x,y,K):
    # masses a,b,c opposite sides; right-angle-free: body3 at 0, body2 at (a,0), body1 at (x,y); returns time derivatives at release
    m=[Q(a),Q(b),Q(c)];X=[[[Q(x)],[Q(y)]],[[Q(a)],[Q(0)]],[[Q(0)],[Q(0)]]];V=[[[Q(0)],[Q(0)]] for _ in range(3)]
    side={(0,1):Q(c),(1,2):Q(a),(0,2):Q(b)};q={p:[] for p in side};r2={p:[] for p in side}
    for k in range(K):
        for (i,j) in side:
            d=[[X[j][s][n]-X[i][s][n] for n in range(k+1)] for s in (0,1)]
            r2[i,j].append(sum(d[s][n]*d[s][k-n] for s in (0,1) for n in range(k+1)))
            if k==0:
                assert r2[i,j][0]==side[i,j]**2;q[i,j].append(1/side[i,j]**3)
            else:q[i,j].append(sum((Q(-3,2)*(k-l)-l)*r2[i,j][k-l]*q[i,j][l] for l in range(k))/(k*r2[i,j][0]))
        for i in range(3):
            for s in (0,1):
                acc=Q(0)
                for j in range(3):
                    if j!=i:
                        p=(min(i,j),max(i,j));acc+=m[j]*sum((X[j][s][n]-X[i][s][n])*q[p][k-n] for n in range(k+1))
                X[i][s].append(V[i][s][k]/(k+1));V[i][s].append(acc/(k+1))
    return X
def md(q,p):return q.numerator*pow(q.denominator,-1,p)%p
for (a,b,c) in ((3,4,5),(5,12,13),(8,15,17),(20,21,29),(7,24,25)):
    X=series(a,b,c,0,b,38);out=[]
    for p in (7,11,13,17,19,23,29,31,37):
        if a*b*c%p==0:out.append('%d:divides'%p);continue
        v=[[md((X[i][s][k]-X[2][s][k])*math.factorial(k),p) for i in(0,1) for s in(0,1)] for k in(2,p+1)]
        out.append('%d:%s'%(p,'repeats' if all((v[0][i]*v[1][j]-v[0][j]*v[1][i])%p==0 for i in range(4) for j in range(4)) else 'no'))
    print((a,b,c),' '.join(out))
