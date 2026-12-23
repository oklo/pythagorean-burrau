"""Independent, exact incoming boxes. Run with python3 -B referee_start.py.

No project imports or data. A coefficient is a polynomial in x = cos(s),
possibly times sin(s). Its parity is implicit in its index. Use U = V/2.
"""
from fractions import Fraction as Q
from math import comb, lcm


def trim(a):
    while a and not a[-1]:
        a.pop()
    return a


def plus(a, b, factor=1):
    c = a + [Q(0)] * max(0, len(b)-len(a))
    for i, v in enumerate(b):
        c[i] += factor*v
    return trim(c)


def times(a, b, two_sines=False):
    if not a or not b:
        return []
    out = [Q(0)] * (len(a)+len(b)-1)
    for i, v in enumerate(a):
        for j, w in enumerate(b):
            out[i+j] += v*w
    return plus(out, [0, 0]+out, -1) if two_sines else trim(out)


def weight(a):
    return plus(a, [Q(0)]+a)


def average_even(a):
    return sum((v*Q(comb(2*i, i), 4**i)
                for i, v in enumerate(weight(a)[::2])), Q(0))


def solve(rhs, odd):
    # 4 df/ds = (1+x) rhs. For odd f, differentiate sin(s) x^i
    # to get (i+1) x^(i+1) - i x^(i-1). Solve from highest degree.
    r = [v/4 for v in weight(rhs)]
    if not odd:
        return trim([Q(0)] + [-v/(i+1) for i, v in enumerate(r)])
    f = [Q(0)]*(len(r)-1)
    for j in range(len(r)-1, 0, -1):
        f[j-1] = r[j]/j
        if j >= 2:
            r[j-2] += (j-1)*f[j-1]
    assert not r or not r[0]
    return trim(f)


def binomial(j):
    return Q((-1)**j*(2*j+1)*comb(2*j, j), 4**j)


def build(n):
    # 4 U_{k,Lambda} = [Phi - (1+eps*d_eps/2) U^2]_{k-3}.
    u = [[Q(1)]]
    source = [[]]
    for k in range(1, n+1):
        f = solve(source[k-3] if k >= 3 else [], k % 2)
        a = []
        if k % 4 == 0:
            j = k//4
            a = [binomial(j)*comb(2*j, i)/16**j for i in range(2*j+1)]
        for i in range(1, k//2+1):
            prod = times(u[i], u[k-i], i % 2 and (k-i) % 2)
            a = plus(a, prod, -Q(k+2, 2 if 2*i == k else 1))
        if k % 2 == 0:
            f = plus(f, [average_even(a)/(k+2)-average_even(f)])
        u.append(f)
        a = plus(a, f, -(k+2))
        assert k % 2 or not average_even(a)
        source.append(a)

    # 4 T_{k,Lambda} = [1 - U - eps^4 U d_eps T]_k.
    t = [[]]
    def forcing(k):
        h = [-v for v in u[k]]
        for b in range(1, min(len(t), k-2)):
            i = k-3-b
            h = plus(h, times(u[i], t[b], i % 2 and b % 2 == 0), -b)
        return h
    for k in range(1, n-2):
        f = solve(forcing(k), k % 2 == 0)
        if k % 2:
            f = plus(f, [average_even(forcing(k+3))/k-average_even(f)])
        t.append(f)
        assert k % 2 == 0 or not average_even(forcing(k+3))
    assert u[4] == [Q(-5,128)] and t[1] == [Q(5,128)]
    assert average_even(t[5]) == -Q(57,81920)
    return u, t


def errors(u, t, e):
    # Bound the products before summing over pairs of orders.
    n = len(u)-1
    a = [sum(map(abs, row)) for row in u]
    b = [sum(map(abs, row)) for row in t]
    assert sum((i+1)*v*e**i for i,v in enumerate(a) if i) < 1
    assert sum(i*v*e**(i+3) for i,v in enumerate(b)) < 1
    m = n-2
    j = (m+3)//4
    # |R_v| <= cv eps^(m+4), |R_time| <= ct eps^m
    cv = 2*abs(binomial(j))*e**(4*j-m)/4**j
    cv += sum((i+j+2)*v*w*e**(i+j-m)
              for i,v in enumerate(a) for j,w in enumerate(a) if i+j >= m)
    ct = sum(a[i]*e**(i-m) for i in range(m,n+1))
    ct += sum(j*v*w*e**(i+j+3-m)
              for i,v in enumerate(a) for j,w in enumerate(b) if i+j+3 >= m)
    # Use the looser 2 eps^-4 time derivative bound and v >= 1.99 eps.
    K = Q(200,199)
    d = K*cv/(m+1)
    return d*e**(m+1), K*(ct+d)*e**(m-3)/(m-3)


def pi_bounds():
    # pi/4 = atan(1/2) + atan(1/3)
    low = high = 0
    for r in (2,3):
        low += sum(Q(4*(-1)**i, (2*i+1)*r**(2*i+1)) for i in range(160))
        high += Q(4,321*r**321)
    return low, low+high


def bisect(co, left, right, denominator):
    # Sign of a rational polynomial on the grid, after clearing denominators.
    scale = lcm(*(v.denominator for v in co))
    integers = [int(v*scale)*denominator**(len(co)-1-i) for i,v in enumerate(co)]
    def sign(x):
        h = 0
        for c in reversed(integers):
            h = x*h+c
        return h
    assert sign(left) < 0 < sign(right)
    while left+1 < right:
        q = (left+right)//2
        if sign(q) < 0:
            left = q
        else:
            right = q
    assert sign(left) < 0 < sign(right)
    return Q(left,denominator), Q(right,denominator)


def apocenter(u,t,root,k):
    # At y=root^2 the true time is >= -root^3/3, later than -k pi/2.
    lo, hi = pi_bounds()
    assert root**2 >= 40 and 2*root**3 < 3*k*lo
    dv, dt = errors(u,t,Q(1,root))
    grid = root*10**76
    def bracket(p):
        g = [-Q(1,3), 0, 0, p] + [sum(row) if i%2 else 0
                                    for i,row in enumerate(t) if i]
        return bisect(g, 0, grid//root, grid)
    a = bracket(k*hi/2+dt)[0]
    b = bracket(k*lo/2-dt)[1]
    assert 0 < a < b <= Q(1,root)
    def speed(q):
        return 2*sum(sum(row)*q**(i+1) for i,row in enumerate(u) if i%2==0)
    return (1/b**2, 1/a**2, -speed(b)-dv, -speed(a)+dv), (dv,dt)


def decimal(q, upper):
    unit = 10**72
    v = -(-q*unit//1) if upper else q*unit//1
    return ('-' if v<0 else '') + f'{abs(v)//unit}.{abs(v)%unit:072d}'


if __name__ == '__main__':
    u,t = build(96)
    assert all(isinstance(c, Q) for table in (u, t) for row in table for c in row)
    for root, k, max_v, max_t in [(12, 429, Q('7e-74'), Q('2e-70')),
                                 (14, 600, Q('3e-80'), Q('1.4e-76'))]:
        box, (dv,dt) = apocenter(u,t,root,k)
        assert dv < max_v and dt < max_t
        endpoints = [decimal(v, i%2) for i,v in enumerate(box)]
        yl, yh, wl, wh = map(Q, endpoints)
        assert yl <= box[0] < box[1] <= yh and wl <= box[2] < box[3] <= wh
        print(f'k={-k}  error estimates (rounded) dv={float(dv):.4g} dt={float(dt):.4g}')
        print(*endpoints)
