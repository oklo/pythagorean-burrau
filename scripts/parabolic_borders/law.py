# ordinary numerics near the border u* ~ 0.3913 (body 1 just escapes for u>u*, returns for u<u*)
import subprocess, re, math, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
def run(us, rf=20, ne=2, tm=4000, exe='./edged'):
    out = []
    ch = [us[i::5] for i in range(5)]
    f = lambda c: subprocess.run([exe, str(rf), str(ne), str(tm)] + ['%.17g' % u for u in c], capture_output=True, text=True).stdout.strip().split('\n') if c else []
    with ThreadPoolExecutor(5) as ex:
        for r in ex.map(f, ch): out += [x for x in r if x]
    d = {}
    for l in out:
        ev = [dict(p.split('=') for p in e.split()[1:] if '=' in p) | {'body': re.search(r'body(\d)', e).group(1)} for e in l.split(' | ')[1:] if e.startswith('ev')]
        tu = [dict(p.split('=') for p in e.split()[1:]) for e in l.split(' | ')[1:] if e.startswith('turn')]
        d[float(l.split()[0])] = (ev, tu)
    return d
# 1. the 3/2 law
us = [0.39134 - x for x in (0.0002, 0.00026, 0.00033, 0.00042, 0.00055, 0.0007, 0.0009, 0.0012, 0.0016)]
d = run(us, ne=2, tm=1500)
T = np.array([float(d[u][1][0]['t']) for u in us]); U = np.array(us)
# (T-t0)^(-2/3) should be smooth and vanish at u*; fit quadratic with t0 free
from scipy.optimize import least_squares
f = lambda p: (p[0] * (p[1] - U) * (1 + p[2] * (p[1] - U) + p[4] * (p[1] - U) ** 2)) ** -1.5 + p[3] - T
r = least_squares(lambda p: f(p) / T, [30, 0.39134, 0, 1, 0], x_scale=[10, 1e-4, 10, 1, 1000], xtol=1e-15, ftol=1e-15)
p = r.x
print('u* fit = %.8f' % p[1], ' max relative misfit %.1e' % max(abs(f(p) / T)))
for a, b in zip(range(8), range(1, 9)):
    print('delta %.5f -> %.5f  local exponent of T: %.4f' % (p[1] - U[a], p[1] - U[b], math.log(T[a] / T[b]) / math.log((p[1] - U[a]) / (p[1] - U[b]))))
# 2. does the outcome of the second meeting repeat with the clock?
Tm = lambda u: (p[0] * (p[1] - u) * (1 + p[2] * (p[1] - u) + p[4] * (p[1] - u) ** 2)) ** -1.5 + p[3]
def pairn(u):
    e = d0[u][0][0]; mm = 2.0  # masses 2 and 3: (1-u^2)+(1+u^2)=2
    return math.sqrt(mm / float(e['sma']) ** 3)
from scipy.optimize import brentq
S = lambda u: 0.1964 if False else None
probe = run([0.3875, 0.3885, 0.3895, 0.3905], ne=1, tm=50)
c = np.polyfit([x - 0.389 for x in sorted(probe)], [math.sqrt(2 / float(probe[x][0][0]['sma']) ** 3) for x in sorted(probe)], 2)
cyc = lambda u: 2 * Tm(u) * np.polyval(c, u - 0.389) / (2 * math.pi)   # pair cycles during the excursion
rows = {}
K = [100, 200, 400]; F = [i / 12 for i in range(12)]
us = {}
for k in K:
    for g in F:
        us[brentq(lambda u: cyc(u) - k - g, 0.380, p[1] - 1e-4)] = (k, g)
r2 = run(list(us), ne=2, tm=700)
print('outcome of second meeting: body leaving, its energy, pair angular momentum; columns = clock cycle ~100, 200, 400')
tab = {}
for u, (k, g) in us.items():
    ev = r2[u][0]
    tab[k, g] = 'b%s H=%8.4f h=%7.4f t=%.1f' % (ev[1]['body'], float(ev[1]['Hout']), float(ev[1]['h']), float(ev[1]['t']) - float(r2[u][1][0]['t']) * 2) if len(ev) > 1 else 'none'
for g in F: print('%.3f | ' % g + ' | '.join(tab[k, g] for k in K))
