"""Independent numerical checks (ordinary arithmetic) of the review of COMPLEX_TIME.md.
State: positions q (3x2), velocities, and the three continued roots r_ij as ODE variables."""
import numpy as np
from scipy.integrate import solve_ivp

PAIRS = [(0, 1), (0, 2), (1, 2)]

def start(a, b, c):
    m = np.array([a, b, c], float) / c
    q = np.array([[0, b / c], [a / c, 0], [0, 0]], complex)
    q -= (m[:, None] * q).sum(0) / m.sum()
    r = np.array([np.sqrt(((q[j] - q[i]) ** 2).sum()) for i, j in PAIRS])
    return m, np.concatenate([q.ravel(), np.zeros(6, complex), r])

def rhs(m, y):
    q, v, r = y[:6].reshape(3, 2), y[6:12].reshape(3, 2), y[12:]
    acc = np.zeros((3, 2), complex)
    dr = np.zeros(3, complex)
    for k, (i, j) in enumerate(PAIRS):
        d, w = q[j] - q[i], v[j] - v[i]
        acc[i] += m[j] * d / r[k] ** 3
        acc[j] -= m[i] * d / r[k] ** 3
        dr[k] = (d * w).sum() / r[k]
    return np.concatenate([v.ravel(), acc.ravel(), dr])

def go(m, y, path):
    """Continue along straight segments through the listed complex times."""
    for z0, z1 in zip(path, path[1:]):
        s = solve_ivp(lambda u, y: (z1 - z0) * rhs(m, y), (0, 1), y, method='DOP853', rtol=1e-12, atol=1e-13)
        assert s.success, (z0, z1, s.message)
        y = s.y[:, -1]
    return y

def edges(y):
    q = y[:6].reshape(3, 2)
    return np.array([q[j] - q[i] for i, j in PAIRS])

print('A. 20-21-29 at t=1.2 (Astra: D>2, D\'>2.3, r23<1/2)')
m, y = start(20, 21, 29)
y = go(m, y, [0, 1.2]).real
q, v = y[:6].reshape(3, 2), y[6:12].reshape(3, 2)
D = q[0] - (m[1] * q[1] + m[2] * q[2]) / (m[1] + m[2]); W = v[0] - (m[1] * v[1] + m[2] * v[2]) / (m[1] + m[2])
print('   D=%.4f D\'=%.4f r23=%.4f' % (np.hypot(*D), D @ W / np.hypot(*D), y[14]))

print('B. 3-4-5 close pass of masses 4,5 before 0.4, and a loop round the zero of r23^2 above it')
m, y0 = start(3, 4, 5)
s = solve_ivp(lambda t, y: rhs(m, y), (0, .4), y0, method='DOP853', rtol=1e-12, atol=1e-13, dense_output=True)
ts = np.linspace(.3, .4, 200001); r = s.sol(ts)[14].real
k = r.argmin(); t0 = ts[k]; print('   t0=%.7f r0=%.6f' % (t0, r[k]))
base = go(m, y0, [0, t0])
# Regularised Newton: near the branch point r^2 ~ C (t-t*)  =>  t* = t - r^2/(d r^2/dt) iterated.
z, y = t0, base
z1 = t0 + 1j * r[k] ** 1.5 / np.sqrt(m[1] + m[2]) * .5
y = go(m, y, [z, z1]); z = z1
for _ in range(60):
    dr = rhs(m, y)[14]; step = -y[14] / (2 * dr)
    if abs(step) < 1e-9: break
    y = go(m, y, [z, z + .5 * step]); z += .5 * step
print('   t* ~ %.8f %+.8fi, |t*-t0|=%.2e, r12=%.3f r13=%.3f' % (z.real, z.imag, abs(z - t0), abs(y[12]), abs(y[13])))
zs = z + 1e-12
R = .3 * abs(z - t0); th = np.linspace(-np.pi / 2, 3 * np.pi / 2, 25)
loop = [z + R * np.exp(1j * t) for t in th]
a = go(m, base, [t0, loop[0]]); b = go(m, a, loop); c = go(m, b, loop)
print('   after one loop: r23 ratio %s, position change %.2e; after two: %.2e' % (np.round(b[14] / a[14], 6), abs(b[:6] - a[:6]).max(), abs(c[:6] - a[:6]).max()))

print('C. High passage: from 0 up to iY, across to x+iY; compare with X(Y)-ixA')
for Y in (50., 200., 800.):
    up = go(m, y0, [0, 1j, 10j, 1j * Y]); x = 1.3
    ac = go(m, up, [1j * Y, x + 1j * Y])
    A = up[6:12] * 1j          # dX/ds with t=is
    print('   Y=%4.0f  |difference|*Y = %.4f   largest |Im r^2| at x+iY = %.1f' % (Y, abs(ac[:6] - (up[:6] - 1j * x * A)).max() * Y, abs((ac[12:] ** 2).imag).max()))

print('D. Repulsive limiting edge speeds (must not be all equal)')
for t in ((3, 4, 5), (5, 12, 13), (20, 21, 29), (9, 40, 41), (119, 120, 169)):
    mm, w = start(*t); w = go(mm, w, [0, 1j, 10j, 1000j]); v = (w[6:12] * 1j).real.reshape(3, 2)
    print('  ', t, np.round([np.hypot(*(v[j] - v[i])) for i, j in PAIRS], 4))
