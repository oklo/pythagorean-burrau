# ordinary numerics: align one full clock cycle of second-meeting outcomes at different depths near u*
import math, numpy as np
src = open('law.py').read().split('# 2. does')[0].replace("print('delta", "0 and print('delta")
exec(src)
from scipy.optimize import brentq
def T1(us, tm):                       # measured turn times
    r = run(us, ne=2, tm=tm); return r
# first-turn time from depth: use measured T only; clock cycles = 2 T / P*, P* = pair period at the border
A = run([0.3911, 0.39125, 0.3913], ne=1, tm=60)
a = np.polyfit([x - 0.3913 for x in sorted(A)], [float(A[x][0][0]['sma']) for x in sorted(A)], 1)[1]
P = 2 * math.pi * math.sqrt(a ** 3 / 2)
Tm = lambda u: (p[0] * (p[1] - u) * (1 + p[2] * (p[1] - u) + p[4] * (p[1] - u) ** 2)) ** -1.5 + p[3]
n = 60; G = np.arange(n) / n; C = {}
for K in (250, 500, 1000, 2000):
    us = [brentq(lambda u: 2 * Tm(u) / P - K - g, 0.386, p[1] - 1e-6) for g in G]
    r = run(us, ne=2, tm=5 * K * P)
    C[K] = [(int(r[u][0][1]['body']), float(r[u][0][1]['Hout']), float(r[u][0][1]['h'])) if len(r[u][0]) > 1 else (0, 0, 0) for u in us]
def interp(c, x):                     # nearest sample on the circle
    i = int(round(x * n)) % n; return c[i]
ref = C[2000]
for K in (250, 500, 1000):
    best = None
    for s in np.arange(0, 1, 1 / 60):
        e = [abs(math.atan(x[1]) - math.atan(y[1])) + abs(x[2] - y[2]) + (x[0] != y[0]) for x, y in ((interp(C[K], g + s), interp(ref, g)) for g in G)]
        m = np.median(e)
        if best is None or m < best[0]: best = (m, s, sum(interp(C[K], g + s)[0] == interp(ref, g)[0] for g in G))
    print('cycle ~%d vs ~2000: best shift %.3f, median mismatch %.3f, same body leaves in %d of %d' % (K, best[1], best[0], best[2], n)); C[K, 's'] = best[1]
C[2000, 's'] = 0
print('phase | leaving body, energy, pair ang. mom. at depth 250, 500, 1000, 2000')
for g in G[::3]:
    print('%.2f | ' % g + ' | '.join('b%d %8.3f %7.3f' % interp(C[K], g + C[K, 's']) for K in (250, 500, 1000, 2000)))
prompt = [sum(1 for x in C[K] if x[1] > 0) / n for K in (250, 500, 1000, 2000)]
print('fraction escaping at the second meeting:', prompt, ' P*=%.6f a*=%.6f' % (P, a))
print('alignment-free: pair angular momentum when body 2 leaves with energy H, on the regular arc')
for K in (250, 500, 1000, 2000):
    c = C[K]; row = []
    for H0 in (-.3, 0, .5, 1, 2, 5):
        v = [c[i][2] + (H0 - c[i][1]) / (c[(i+1) % n][1] - c[i][1]) * (c[(i+1) % n][2] - c[i][2]) for i in range(n) if c[i][0] == c[(i+1) % n][0] == 2 and c[i][1] <= H0 < c[(i+1) % n][1] and c[i][1] > -1 and c[i][2] > .2 and c[(i+1) % n][2] > .2]
        row.append(' '.join('%.4f' % x for x in v) or '-')
    print('%5d' % K, ' | '.join(row))
