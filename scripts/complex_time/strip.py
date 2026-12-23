# ordinary numerics: calm lines and complex collisions
import warnings; warnings.filterwarnings('ignore')
import numpy as np, ctimeflow as C
def rel(A, B, mm):                    # right triangle legs A,B hyp 1, body 3 at the right angle; masses mm
    C.SQ = [complex(1.0), complex(A), complex(B)]
    # body1 opposite side A: r23=A ; r13=B ; r12=1
    C.SQ = [1 + 0j, B + 0j, A + 0j]
    return np.array([[0, B], [A, 0], [0, 0]], complex), np.zeros((3, 2), complex), mm
def sing(X, V, m):                    # nearest singularity from the coefficients, if a single one dominates
    x, v = C.coeffs(X, V, m); out = []
    for i in range(3):
        for s in range(2):
            c = v[i, s]; k = C.O - 2
            f = lambda k: c[k] / c[k - 1]
            # c_k/c_{k-1} = (1/z)(1-(g+1)/k): two orders eliminate g
            inv = k * f(k) - (k - 1) * f(k - 1); out.append(1 / inv)
    out = np.array(out); z = np.median(out.real) + 1j * np.median(out.imag)
    return z, np.abs(out - z).max()
def survey(name, start, T, ys):
    found = []
    X0, V0, m = start(); s0 = list(C.SQ)
    for sx in np.linspace(0, T, 41):
        C.SQ = list(s0); X, V = C.go(X0, V0, m, 0j, sx + 0j)
        z, e = sing(X, V, m)
        for y in ys:
            Y, W = C.go(X, V, m, 1j * (y - ys[1] + ys[0]) if y > ys[0] else 0j, 1j * y); X, V = Y, W
            z, e = sing(X, V, m); t = sx + 1j * y + z
            if e < 2e-3 and abs(z) < .6 and t.imag > 1e-3 and not any(abs(t - f) < 5e-3 for f in found): found.append(t)
    found.sort(key=lambda t: t.real); print(name, 'complex collisions seen from below:', ' '.join('%.3f%+.3fi' % (t.real, t.imag) for t in found if -.01 <= t.real <= T + .01))
if __name__ == '__main__':
    k, B, T = 1.020257362, 0.538079307, 1.342430; A = np.sqrt(1 - B * B); mm = (A ** k, B ** k, 1.0)
    P = lambda: rel(A, B, mm)
    X, V, m = P(); X, V = C.go(X, V, m, 0j, T + 0j); print('periodic k=1.0203 orbit: speed at T', np.abs(V).max()); q = list(C.SQ)
    for tau in (.5, 2., 10.):
        C.SQ = list(q); Y, W = C.go(X, V, m, 0j, 1j * tau); print('  line through the stop, tau=%g: imaginary part %.1e, size %.2f' % (tau, np.abs(Y.imag).max(), np.abs(Y).max()))
    X1, V1, m = P(); X1, V1 = C.go(X1, V1, m, 0j, .6 * T + 0j); q1 = list(C.SQ)
    Y, W = C.go(X1, V1, m, 0j, .02j); print('  line through an ordinary moment (0.6T), tau=0.02: imaginary part %.1e' % np.abs(Y.imag).max())
    ys = np.arange(0.02, .42, .02)
    survey('periodic orbit,', P, T, ys)
    survey('3-4-5 (scaled to hypotenuse 1),', lambda: rel(.6, .8, (.6, .8, 1.0)), T, ys)
