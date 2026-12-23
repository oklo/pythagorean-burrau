"""Integer bounds for the real trajectories in REPORT.md. Run python3 -B verify.py."""
from math import isqrt

N = 96
U = 1 << 288

def up(a, b):
    assert a >= 0 and b > 0
    return (a + b - 1) // b

def norm(x, y):
    return isqrt(x*x + y*y)

def conv(x, y, k):
    return sum(x[i]*y[k-i] for i in range(k+1))

def tail(x, y):
    # Bound product coefficients of degrees >= N-1 in absolute sum.
    total = acc = 0
    j = len(y)
    for i, a in enumerate(x):
        while j > max(0, N-1-i):
            j -= 1
            acc += abs(y[j])
        total += abs(a)*acc
    return total

def step(m, sign, R, V, ep, ev, H, exclude_rest=False):
    # R,V are centers in units 1/U. ep,ev bound the largest Euclidean
    # vector errors in these same units. H/U is the physical time step.
    c = m[2]
    X = [[x, H*vx//U] for (x,y),(vx,vy) in zip(R,V)]
    Y = [[y, H*vy//U] for (x,y),(vx,vy) in zip(R,V)]
    S = [[] for _ in m]
    Q = [[] for _ in m]
    defect = [0]*3
    for k in range(N-1):
        for i in range(3):
            x,y,s,q = X[i],Y[i],S[i],Q[i]
            s.append(conv(x,x,k) + conv(y,y,k))
            if k == 0:
                q.append(isqrt(U**8 // s[0]**3))
            else:
                b = sum((2*k+j)*s[j]*q[k-j] for j in range(1,k+1))
                a = 2*k*s[0]
                q.append(-b//a)
                defect[i] += abs(a*q[k] + b)
        den = c * U**3 * (k+1)*(k+2)
        for Z in X,Y:
            g = [conv(z,q,k) for z,q in zip(Z,Q)]
            for i in range(3):
                f = sum(m)*g[i] - m[i]*sum(g)
                Z[i].append(sign * H*H*f // den)

    # Bound the defects along the real polynomial paths, including the tails.
    low = None
    force = 0
    for i in range(3):
        x,y,s,q = X[i],Y[i],S[i],Q[i]
        r = norm(x[0],y[0])
        d = sum(map(abs,x[1:])) + sum(map(abs,y[1:]))
        lo,hi = r-d, r+1+d
        assert lo > 0
        low = lo if low is None else min(low,lo)
        stail = tail(x,x) + tail(y,y)
        B = defect[i] + 8*N*(tail(s,q) + stail*sum(map(abs,q)))
        dq = up(2*(r+1)**3 + hi*B, 2*lo**3)
        force = max(force, hi*dq + tail(x,q) + tail(y,q))
    # sum of absolute coefficients of the edge force operator < 4
    err = N*(N+1)*(N+2) + up(4*H*H*force, U**3)
    floor = low * 99 // 100
    # Bound h^2 times the Lipschitz constant by L/U.
    L = up(8*H*H*U**2, floor**3)
    assert L < 2*U
    e1 = up(H*ev,U) + 2
    peak = up((2*ep + 2*e1 + err)*U, 2*U-L)
    assert low-peak > floor > 0
    if exclude_rest:
        # u-derivative of the true scaled coordinate differs from P'
        # by at most e1+ae. On the very first step use the sign of P''.
        ae = err + up(L*peak,U)
        if V == [(0,0)]*3:
            assert ev == 0 and X[0][1] == 0
            assert -2*X[0][2] > ae + sum(j*(j-1)*abs(X[0][j]) for j in range(3,N+1))
        else:
            assert any(abs(p[1]) > e1+ae+sum(j*abs(p[j]) for j in range(2,N+1))
                       for p in X+Y)
    ev = up((e1 + err + up(L*peak,U))*U,H) + 2
    R = [(sum(x),sum(y)) for x,y in zip(X,Y)]
    def velocity(x):
        return sum(j*b for j,b in enumerate(x))*U//H
    V = [(velocity(x),velocity(y)) for x,y in zip(X,Y)]
    return R,V,peak,ev,floor

def jacobi(P, b, c):
    return tuple((b*z-c*y)//(b+c) for y,z in zip(P[1],P[2]))

def close_pass():
    m = (3,4,5)
    R = [(3*U//5,0),(0,-4*U//5),(-3*U//5,4*U//5)]
    V = [(0,0)]*3
    ep,ev = 2,0
    t = n = 0
    success = False
    while 100*t < 42*U:
        r = min(norm(*p) for p in R)-ep
        H = isqrt(r**3//U)//16
        assert H > 0
        R,V,ep,ev,_ = step(m,-1,R,V,ep,ev,H,True)
        t += H
        n += 1
        if success or not 3*U < 10*t < 4*U:
            continue
        x,y = R[0]
        u,v = V[0]
        lo,hi = norm(x,y)-ep,norm(x,y)+1+ep
        slow,fast = norm(u,v)-ev,norm(u,v)+1+ev
        dot = abs(x*u+y*v) + ep*fast + ev*hi
        outer = norm(*jacobi(R,4,5))-ep-2
        speed = norm(*jacobi(V,4,5))+ev+3
        # Scale length by current radius and mass by 9/5.
        if (lo > 0 and slow > 0 and 1000*hi < 5*U and outer > 40*hi
                and 20*speed**2*hi < 9*U**3
                and 96*18*U**3 < 500*slow**2*lo
                and 500*fast**2*hi < 104*18*U**3
                and 500*dot**2 < 9*lo*U**3):
            print('3-4-5 close pass, t and r (center, truncated at 1e-8)',
                  t*10**8//U, norm(x,y)*10**8//U)
            success = True
    assert success
    print('3-4-5 no rest to .42 in',n,'steps')

def check(m, sign, end):
    a,b,c = m
    R = [(a*U//c,0),(0,-b*U//c),(-a*U//c,b*U//c)]
    V = [(0,0)]*3
    ep,ev = 2,0
    t = n = 0
    least = U
    while t < end:
        r = min(norm(*p) for p in R)-ep
        H = min(end-t, isqrt(r**3//U)//16, r//32 if sign == 1 else end)
        assert H > 0
        R,V,ep,ev,bound = step(m,sign,R,V,ep,ev,H)
        least = min(least,bound)
        t += H
        n += 1
    assert max(ep,ev)*10**8 < U
    print(m,sign,'steps',n,'min r >',least*10**6//U,'/ 10^6',
          'final error < 2^',max(ep,ev).bit_length()-(U.bit_length()-1),flush=True)
    if sign == -1:
        assert m == (20,21,29)
        d,w = jacobi(R,b,c),jacobi(V,b,c)
        D = norm(*d)
        dot = sum(x*y for x,y in zip(d,w))
        e = ep+2
        f = ev+2
        print('D',D*10000//U,'radial',dot*10000//(D*U),'binary',norm(*R[0])*10000//U,'in units .0001 (centers)')
        assert D-e > 2*U and 2*(norm(*R[0])+1+ep) < U
        assert 10*(dot-e*(norm(*w)+1)-f*(D+1)-e*f) > 23*(D+1+e)*U
    else:
        r = min(norm(*p) for p in R)-ep
        v = [norm(*p) for p in V]
        radial = min((x*u+y*w-ep*(norm(u,w)+1)-ev*(norm(x,y)+1)-ep*ev)//(norm(x,y)+1+ep)
                     for (x,y),(u,w) in zip(R,V))
        # All future radial projections onto each current unit edge exceed 1.
        print('r, radial, speed spread',*[k*1000//U for k in (r,radial,max(v)-min(v))], 'in units .001')
        assert (radial-U)*r > 4*U**2
        assert (max(v)-min(v)-1-2*ev)*r > 8*U**2

if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    close_pass()
    check((20,21,29),-1,6*U//5)
    for triple in [(3,4,5),(20,21,29)]:
        check(triple,1,100*U)
    print('Passed')
