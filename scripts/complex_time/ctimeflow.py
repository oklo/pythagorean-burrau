# ordinary numerics: the release continued to complex time (complex Taylor steps along a path)
import numpy as np, sys
O = 40
def coeffs(X, V, m):
    # X,V: (3,2) complex; returns Taylor coefficients
    x = np.zeros((3, 2, O + 1), complex); v = np.zeros((3, 2, O + 1), complex); x[:, :, 0] = X; v[:, :, 0] = V
    P = [(0, 1), (0, 2), (1, 2)]; r2 = np.zeros((3, O + 1), complex); q = np.zeros((3, O + 1), complex)
    for k in range(O):
        a = np.zeros((3, 2), complex)
        for e, (i, j) in enumerate(P):
            d = x[j, :, :k + 1] - x[i, :, :k + 1]
            r2[e, k] = sum(np.dot(d[s], d[s][::-1]) for s in (0, 1))
            if k == 0: q[e, 0] = SQ[e] ** -3
            else:
                l = np.arange(k); q[e, k] = np.sum((-1.5 * (k - l) - l) * r2[e, k - l] * q[e, l]) / (k * r2[e, 0])
            f = np.array([np.dot(d[s], q[e, :k + 1][::-1]) for s in (0, 1)])
            a[i] += m[j] * f; a[j] -= m[i] * f
        x[:, :, k + 1] = v[:, :, k] / (k + 1); v[:, :, k + 1] = a / (k + 1)
    return x, v
def branch(X):                        # continue r_ij by continuity (complex square roots)
    global SQ
    for e, (i, j) in enumerate([(0, 1), (0, 2), (1, 2)]):
        s = np.sqrt(complex(np.sum((X[j] - X[i]) ** 2))); SQ[e] = s if abs(s - SQ[e]) <= abs(s + SQ[e]) else -s
def rad(x):
    c = np.abs(x).max(axis=(0, 1)); return min(c[k] ** (-1.0 / k) for k in (O - 3, O - 2, O - 1, O))
def go(X, V, m, t0, t1, rec=None):
    t = t0
    while abs(t1 - t) > 1e-15:
        x, v = coeffs(X, V, m); h = t1 - t; H = 0.35 * rad(x)
        if abs(h) > H: h = h / abs(h) * H
        for s in range(1, 5):         # follow the square-root branch in small substeps
            branch(sum(x[:, :, k] * (h * s / 4) ** k for k in range(O + 1)))
        X = sum(x[:, :, k] * h ** k for k in range(O + 1)); V = sum(v[:, :, k] * h ** k for k in range(O + 1)); t += h
        if rec is not None: rec.append((t, X, V, rad(x)))
    return X, V
def release(a, b, c):                 # masses = opposite sides; body 3 opposite c
    y = (a * a + b * b - c * c) / (2 * a); X = np.array([[y, np.sqrt(b * b - y * y)], [a, 0], [0, 0]], complex)
    global SQ; SQ = [complex(c), complex(b), complex(a)]; return X, np.zeros((3, 2), complex), (a, b, c)
def KU(X, V, m):
    return sum(.5 * m[i] * np.sum((V[i]) ** 2) for i in range(3)), m[0] * m[1] / SQ[0] + m[0] * m[2] / SQ[1] + m[1] * m[2] / SQ[2]
if __name__ == '__main__':
    X, V, m = release(3., 4., 5.); X, V = go(X, V, m, 0, 0); U0 = KU(X, V, m)[1].real
    print('3-4-5 along imaginary time t=i*tau')
    for tau in (1, 2, 5, 20, 100):
        X, V, m = release(3., 4., 5.); X, V = go(X, V, m, 0j, 1j * tau); K, U = KU(X, V, m)
        print(' tau=%5g  largest imaginary part of positions %.1e  sides %s  K+U0 = %.5f  U = %.5f' % (tau, np.abs(X.imag).max(), np.round([s.real for s in SQ], 3), K.real + U0, U.real))
