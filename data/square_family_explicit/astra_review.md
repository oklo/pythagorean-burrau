# Verdict — GAP, repairable

**FATAL — none found.** I found no counterexample, missing case or error that invalidates the conclusion. With the qualifications below I get the claimed collision-or-escape dichotomy. I also obtained a second computer-assisted verification covering **all** the stated integers, using the same analytic strategy and a separate interval integrator with no CAPD dependency. I would revise the proof before publication.

| Severity | Finding | Repair |
|---|---|---|
| GAP | §4's assertion that \(b\log(1/\kappa)\) increases for \(\kappa<1/e\) is false that close to the cutoff. An endpoint argument for this product alone also does not control all the other factors. | Use the derivative below on the actual domain \(\kappa<0.024\), or prove the 1.001 comparison used in `tail.cpp:14`. Enclose the other factors on the whole interval, including zero for the unbounded ranges. |
| GAP | §5 and `tail.cpp:46–49` invoke monotonicity of the integrand but the integration domain shrinks as \(\kappa\) increases. The time comparison, angular remainder and conversion of the averaging error also need their constants spelled out. | Insert the derivative test and estimates below. They justify the existing sums on the logged domain. An even simpler implementation can retain all cells and cap the argument at 0.9. |
| GAP | A solution for \(S\) modulo \(2\pi\) gives two signs for the Levi-Civita variables. A literal claim that every lifted state belongs to a piece is too strong. | Specify that coverage is up to \((u,p)\mapsto(-u,-p)\), prove equivariance, and choose the representative in the inverted interval. No second run is needed. |
| GAP | The supplied logs record successes but do not bind them to a build, exact arguments or CAPD contracts. Raw double additions and recomputed subdivision boundaries deserve explicit justification. | Archive the version, flags, source/binary hashes, commands and full-precision checks. Use shared endpoints and interval radii, zero vectors explicitly, assert the side conditions below. I give slack arguments for these inputs and separate reproducible evidence. |
| COSMETIC | Several diagnostics need clearer labels. `least_margin` measures only the radial \(\delta\). `coverage.py` accepts prefixes, uses a finite sentinel and only prints anomalies. `boxcheck.py` samples a few coordinates. | Name both escape margins, round logged lower bounds down, check complete records and true infinite ends, fail on anomalies, and describe §7 as a numerical spot check. Fix the usage comment at `tail.cpp:2` to say `[order [tol]]`, with verbosity via `VB`. |

The supplied PASS records imply the theorem **conditional on** execution of the displayed programs with the stated interval semantics. The independent check below does not use those records to determine its initial enclosures or its stopping decisions.

## What I verified

### §1 — geometry, dynamics and the lift

Use the short side for length and the hypotenuse for mass. The gravitational time unit absorbs their scaling. Put body 3 at the origin, body 2 at \((1,0)\) and body 1 at \((0,A/b)\). Their opposite lengths are \(1,A/b,1/b\), proportional to \(b,A,1\). Thus the two vectors from the heavy bodies to 1 are \(Z+R/M,Z-AR/M\). Subtracting the heavy accelerations gives the displayed \(P\), in that order of signs, and subtracting their mass-weighted acceleration from that of 1 gives
\[
 Z''=-(1+b/M)\{A\Phi(Z+R/M)+\Phi(Z-AR/M)\}.
\]
This agrees with \(-N(\Phi+Q)\). With \(x=m^{-2},\ t=x^2/4\), the parameters are
\[
 (b,A,M,N)=\frac{(x,1-t,2,2+x)}{1+t},\qquad
 Y_0^2=A^2(M^{-2}+b^{-2})=(1-t)^2(1+t)/x^2 .
\]
In particular \(b/M=x/2\). The initial direction measured from the positive vertical toward the right is \(-\arctan(b/M)\).

Write \(p=\dot u\). Then \(r=|u|^2\), \(R'=2p/\bar u\), \(2|p|^2-M=er\). Differentiating the velocity and substituting the last identity gives \(\dot p=eu/2+r\bar u P/2\). Work by \(P\) gives \(\dot e=2\Re(pu\bar P)\). The constraint has zero derivative under these equations. They extend smoothly to \(u=0\) away from the light body. An earlier zero ends the classical solution and suffices for the theorem. Otherwise the time change is strictly increasing. With \(P=0\), \(e=-M\), so \(u=i\cos(w_0s)\), \(p=-iw_0\sin(w_0s)\), \(w_0^2=M/2\), and integrating \(r\) gives the stated clock.

### §2 — multipoles

Let \(d=R\cdot Z/Y\) and let \(d_\perp\) be its signed transverse companion. For \(c=h/Z\) the two binomial factors of the field have exponents \(-1/2,-3/2\). Taking absolute coefficients gives the convolution for \((1-z)^{-2}\), hence \(k+1\) at degree \(k\). For the potential both exponents are \(-1/2\) and the majorant coefficient is 1. The weighted field and potential use the common moment
\[
 (A+(-A)^k)/M^{k+1}.
\]
It vanishes at 1 and equals \(a=A/M^2\) at 2. The field polynomial of degree two is \((3c^2+6c\bar c+15\bar c^2)/8\). Thus the radial and transverse numerators after weighting and multiplying by \(Y^2\) are
\[
 a(-3r^2/2+9d^2/2),\qquad -3a d d_\perp .
\]
These give the stated double angles, including the negative sine. Degree three contributes at most \(4Ab^2\rho^3/(M^4K)\le b^2\rho^3/(M^2K)\) since \(4A\le M^2\). Higher moments are bounded by \(M^{-k}\). For \(q=\rho/(MK)<1\), \(\sum_{j\ge0}(j+5)q^j\le5/(1-q)^2\). This gives exactly \(\epsilon\) in §2. Consequently \(-\mathrm{al}\le Y^2 q_r\le\mathrm{be}\), \(|Y^2 q_r+3ar^2/2|\le\mathrm{be}\), and \(|Y^2 q_t|\le\mathrm{ga}\) with the displayed constants. The potential polynomial gives \(a(3d^2-r^2)/2\) after multiplication by \(Y^3\). Its remainder fits the same \(\epsilon\), proving \(w_2\).

For \(P/b\) the linear field is \(-D\Phi(Z)R\), of norm \(\sqrt{r^2+3d^2}/Y^3\). The quadratic difference factor is \((A^2-1)/M^2=-b^2/M^2\). Higher factors are bounded by \(2/M^k\), starting with \(2(3+1)=8\). This gives all three terms of \(G_h\). Require \(q<1\) explicitly. It is below 0.032 on the verified boxes.

### §§3–4 — outer motion and bootstrap

Write \(V=\sqrt{2N}\), \(D=Y^{-3}-Y_0^{-3}\). Radial projection, torque, and work give
\[
 Y''=L^2/Y^3-N(1+q_r)/Y^2,\quad L'=-Nq_t/Y,\quad
 H'=-N(Y'q_r/Y^2+Lq_t/Y^3).
\]
Resolve the velocity into radial and transverse components to get \(Y'^2=v_0^2+2\Delta H-L^2/Y^2\). On an inward leg assume \(v_0/|Y'|\le\lambda\). Substitution \(z=\sqrt{1/Y-1/Y_0}\) gives
\[
 I_3=\frac{2g}{V}(Y_0^{-1}+g^2/3)
 \le\frac{2g}{VY}\le\frac{8g}{3VY},\qquad |L|\le N\,\mathrm{ga}\,\lambda I_3.
\]
In particular \(I_3(K)=\sqrt{1-\kappa}(2+4\kappa)/(3VK^{3/2})\), below the quoted upper bound. Using the looser \(8/3\) gives the drift by integrating \(|L|\lambda/(Y^2v_0)\), at most \((2/3)\mathrm{ga}\,\lambda^2(K^{-2}-Y_0^{-2})\).

Split \(\Delta H=H_r+H_t\) by the two work terms. Inward motion gives
\[
 -\mathrm{al}\,D/3\le H_r/N\le\mathrm{be}\,D/3,\qquad
 |H_t|/N\le\tfrac43(\mathrm{ga}\lambda)^2\int_Y^{Y_0}z^{-6}\,dz
 \le\tfrac43(\mathrm{ga}\lambda)^2g^2/Y^4 .
\]
Also \(L^2/(2NY^2)\le(16/9)(\mathrm{ga}\lambda)^2g^2/Y^4\). Since
\(D=g^2(Y^{-2}+1/(YY_0)+Y_0^{-2})\le3g^2/Y^2\), the claimed bounds on \(Y'^2/v_0^2\) follow. Indeed \(28/9\) suffices in place of \((16/3)N\) in `extra`. This covers **both** angular terms even when they have the same adverse sign.

After removing the centre-of-mass energy the conserved quantity is
\[
 (A/M)e+(bM/N)(H-NW).
\]
The outer potential is \(-bM(1/Y+W)\), fixing the minus sign. Subtraction at release gives the stated \(-M^2b/(AN)\) multiplier. Here \(\mathrm{be}\le\mathrm{al}\) is needed for the quoted radial absolute bound. It follows from \(3T^2\le\rho^2\) on these boxes. If \(C=\max(\mathrm{al}/3,w_2)\), the radial and potential parts cost at most
\(C(D+Y^{-3}+Y_0^{-3})=2CY^{-3}\). The angular part costs at most \((4/3)(\mathrm{ga}\lambda)^2Y^{-3}/K^2\), so \(32/9\) suffices. This proves \(C_e\) without secular growth.

The forced oscillator has \(f=((e+M)u+r\bar u P)/2\). Its norm is at most \(bY^{-3}\sqrt\rho(C_e+\rho G_h)/2\). With zero data, both the sine kernel for \(v\) and the cosine kernel for \(\dot v/w_0\) cost \(1/w_0\). A bound \(E\) gives \(r\le(1+E)^2\) and \(|\Im R|\le2E\sqrt\rho\) since \(|\Re u|\le E\). Thus \(|d|\le2E\sqrt\rho+\rho\Psi\), using \(|\sin\psi|\le|\psi|\). The angle bound is \(b/M\) plus drift.

For the change of measure put \(F_s=s-2\theta(s)\). The assumed clock error implies \(|F_s|\le1/(2w_0)+2\,\mathrm{del}\). For nonnegative nondecreasing \(h(\theta(s))\), integration by parts against \(dF_s\) bounds the endpoint and variation terms together by \(2\sup|F_s|h_{\rm end}\). Thus \(cc=1/w_0+4\,\mathrm{del}\). This avoids dividing by a small \(r\).

First use \(h=Y^{-3}\) to get the increasing envelope
\[
 U(Y)=(bC_f/w_0)(2\lambda I_3(Y)+cc\,Y^{-3}).
\]
Next \(\int I_3\,d\theta\le\lambda[(4/3)(1-\kappa)+(2/3)\log(1/\kappa)]/(2N)\), by integrating \(I_3/v_0\) in \(Y\). Dropping \(-4\kappa/3\) gives II. Consequently \(\int U\,d\theta\le J\) as printed. Apply the change of measure again with \(h=U\). Since \(|r-\cos^2(w_0s)|\le(2+E)|v|\), even the integral of the absolute error is bounded by \((2+E)(2J+cc\,E)\).

**Order of proof.** Fix trial bounds, including \(\lambda\), before estimating anything. At release \(Y''_0=-N(1+q_{r0})/Y_0^2<0\) and the limiting ratio is \((1+q_{r0})^{-1/2}\), below the tested \(\lambda\). The other data have strict slack. On a first-exit interval assume the four bounds and inward motion. Obtain geometry, multipoles, torque and work, speed and drift, energy, oscillator and finally clock, in that order. The four strict tests improve the assumptions simultaneously. The speed lower bound precludes a turn. The integral \(\lambda\int_K^{Y_0}dY/v_0\) is finite for each finite \(m\), and the clock bounds \(s\) there. The outer separations exceed \(K-\rho\), all regularized variables stay bounded, and continuation reaches \(K\) unless a collision already suffices. No contraction theorem for the numerical iteration is needed.

### Uniformity as the mass tends to zero

Both \(b\) and \(\kappa\) increase with \(x\) here. Direct differentiation gives
\[
 \frac{d}{db}\{b\log(1/\kappa)\}
 =\log(1/\kappa)-\frac{1+t+2t^2}{(1-t)^2}.
\]
The subtracted quantity exceeds 1 for \(t>0\). Just below \(\kappa=1/e\) the derivative is therefore negative. For all original or independent tail inputs \(x\le1/676\) up to outward rounding, \(t<5.5\cdot10^{-7}\), \(\kappa<0.024\), so the derivative is positive with ample room. The product tends to zero like \(x\log(1/x)\).

Alternatively \(b/(1/Y_0)=(1-t)/\sqrt{1+t}\) lies in \([1/1.001,1]\) even for \(t\le0.00025\). Apply monotonicity of \(z\log(1/(Kz))\) to \(z=1/Y_0\) up to the value at `x0`. Replace this endpoint \(z\) by at most \(1.001B\) **outside** the logarithm. This proves line 14 independently. Its comment suggests a check that is only implicit in line 15. All other mass factors need interval evaluation. In particular a singleton evaluation at the largest \(b\) need not bound \(1/\sqrt{2N}\) for smaller \(b\). Setting the lower endpoint of \(x\) to zero works, since there is no evaluation of \(\log 0\), division by the variable \(t\) at zero or assumption of a physical release at infinity. The four infinite runs constrain positive finite masses even though their closed boxes include zero.

### §5 — averaging and the arrival enclosure

Put \(S=2w_0s,\ c=(1+\cos S)/2,\ B(Y)=Y'Y^{-4}\). Differentiating the stated \(G_1\) gives
\[
 ( -3+\cos S+6\cos^2 S+2\cos^3 S)/16=c^3-5c/8 .
\]
At \(c=0\) the primitive vanishes. At the other stationary points put \(z=\sqrt{5/2}-1\). The absolute numerator is
\(\sqrt{1-z^2}\,[3(1+z)/16-(1-z^2)/24]\).
Squaring or substituting \(0.5811388<z<0.5811389\) bounds it by 0.21881. This also leaves room for rounding the literal 0.2189.

With \(\mu^2=1+(\mathrm{be}+\mathrm{ex})/K^2\), the radial acceleration bound above gives
\[
 |B'|\le N Y^{-6}\nu,\qquad
 \nu=1+\mathrm{al}/K^2+(32/9)N(\mathrm{ga}\lambda)^2/K^2+8\mu^2 .
\]
Indeed \(4Y'^2Y^{-5}\le8N\mu^2 Y^{-6}\), and the remaining centrifugal ratio is \(L^2/(NY)\le(32/9)(\mathrm{ga}\lambda)^2/Y^2\), with the extra \(N\) harmless. The needed integral is
\[
 I_6=(2g/V)Y^{-4}p(Y/Y_0),\qquad
 p(z)=\int_0^1[z+(1-z)v^2]^4\,dv .
\]
Expansion gives the Bernstein coefficients in §5 and the exact polynomial in line 45. It is increasing and has positive monomial coefficients \(1/9,8/63,16/105,64/315,128/315\).

The work term from \(-3ar^2/(2Y^2)\) is \(+(3/2)aN\int B r^3 ds\). Write
\(r^3=(5/8)r+G_1'+\xi\), where here the derivative is in \(s\), and
\[
 |\xi|\le D_e=(3\rho^2+5/8)(2E+E^2).
\]
The mean uses \(\int B\,d\theta=-D/3\), giving \(-5aND/16\). Integration by parts gives the **positive** final \(G_1B\) and **negative** integral of \(G_1B'\) in physical time. The initial term vanishes. For the residual, \(v_0 Y^{-4}\) increases during the fall. The same change of measure as in §4 gives
\[
 \int |B|\,ds\le\mu\left(2\lambda D/3+cc\,v_0Y^{-4}\right).
\]
This is why a factor of two enters the integrated error and why no positive lower bound on \(r\) is needed. With \(G_0=0.2189/(2w_0)\), an absolute radius for \(\Delta H+5aND/16\) is
\[
 R_H=\tfrac32aN\left[(G_0+D_e cc)\mu v_0Y^{-4}
       +G_0 N\nu\lambda I_6+\tfrac23 D_e\mu\lambda D\right]
        +N\,\mathrm{be}\,D/3+\mathrm{ex}\,N g^2/Y^2 .
\]
Line 60 uses \(D\le K^{-3}\) in the radius. Lines 61,72 keep the exact \(D\) in the mean, double both terms for the speed squared and subtract an interval from zero to \(\mathrm{ex}\,v_0^2/K^2\) for \(L^2/K^2\). There is ample angular slack. In the time estimate below the **combined** angular error already fits one copy of \(\mathrm{ex}\).

For the clock correction let \(D_v=\Delta H-L^2/(2Y^2)\). The exact mean-value formula is
\[
 |Y'|^{-1}-v_0^{-1}=-D_v\,v_0^{-3}\,\chi,\quad
 1-2(\mathrm{be}+\mathrm{ex})/K^2\le\mu^{-3}\le\chi\le\lambda^3 .
\]
This follows by differentiating the inverse square root and using convexity for the lower bound. On positive \(D_v\) one can use \(\chi\le1\). This last fact is essential for the negative endpoint in line 56.

Write \(B_I=\int_I (Y^{-2}+Y^{-1}/Y_0+Y_0^{-2})\,dY/g\), with increasing limits of \(Y\). Then \(\int_I D\,dY/v_0^3=B_I/(2NV)\). Substituting \(w^2=Y_0/Y-1\) gives
\[
 B_{[Y,Y_0]}=2g+Y_0^{-1/2}\{3\arctan w+w/(1+w^2)\}.
\]
The brace increases to \(3\pi/2\), with derivative \((4+2w^2)/(1+w^2)^2\). Thus the smallest \(w\) from the largest \(\kappa\) is valid for the lower end even for the infinite tails. Let \(B_T\) be the top part with \(w=1/3\), and \(B_M=B_{[K,Y_0]}-B_T\). Lines 41–44 enclose this subtraction in the right direction.

On the main part \([K,0.9Y_0]\), write \(J_a,J_b\) for the two dimensionless integrals of §5. The integrals of \(Y^{-4}/v_0^2\) and \(I_6/v_0^3\) there are respectively \(J_a/(2NK^2)\) and \(2J_b/((2N)^2K^2)\). Also \(\int_K^{Y_0}Y^{-2}dY/g=2g(K)\). Hence the main mean is \((5/32)aB_M/V\) times the displayed interval for \(\chi\), with symmetric error radius at most
\[
 \lambda^3\left\{\frac32aN\left[
 \frac{(G_0+D_e cc)\mu J_a}{2NK^2}
 +\frac{2G_0N\nu\lambda J_b}{(2N)^2K^2}
 +\frac{D_e\mu\lambda B_M}{3NV}\right]
 +\frac{\mathrm{be}\,B_M/6+\mathrm{ex}\,g(K)}{V}\right\}.
\]
The top contribution lies between
\(-(\mathrm{be}\,B_T/6+\mathrm{ex}\,g(K))/V\) and
\(\lambda^3(\mathrm{al}\,B_T/6+\mathrm{ex}\,g(K))/V\).
Bounding each angular integral by the whole leg costs extra width. These are exactly the factors and endpoints in lines 53–56. The split avoids integrating a nonintegrable absolute oscillatory estimate through release.

**Moving cutoff.** Put \(a_1=0.9\), \(h=1/(1-z)\) or \(p(z)/(1-z)\). For \(k=\kappa>0\),
\[
 J(k)=k^2\int_k^{a_1} h(z)z^{-3}dz,\qquad
 J'(k)/k=\int_k^{a_1}h'(z)z^{-2}dz-h(a_1)/a_1^2 .
\]
For the first integrand \(h'\ge1\), and \(1/0.024-1/0.9>40>10/0.81\). For the second \(h'\ge1/9+8/63=5/21\) by the positive coefficients. The integral is then \(>9.65\), whereas \(p(0.9)<0.764\) makes the endpoint \(<9.44\). Thus both whole integrals increase throughout the **actual** domain, and \(J(0+)=h(0)/2\). For wider inputs this test should be repeated.

At fixed maximum \(k\), the substitution \(\tau=(K/Y)^2\) gives half the integral of \(h(k/\sqrt\tau)\) from \((k/a_1)^2\) to 1. Line 47 discards only cells whose upper right endpoint is below a lower cutoff bound. Otherwise it uses the full cell, a lower left endpoint in the square root and the cap \(a_1\) rounded upward, including cell zero. The resulting scalar upper argument is valid by monotonicity. Interval evaluation of \(p\) there and addition before extracting the upper endpoint give upper sums. The unused interval evaluation named `hh` changes nothing. In fact for the logged nonsingleton ranges \(k<0.0033\), so the cutoff is inside the first cell and none are skipped. The derivative proof also covers the small rounding intervals for singletons.

### §5 — the large clock and its reduction

The complete monopole time is \(\pi Y_0^{3/2}/(2V)\), by \(Y=Y_0\sin^2 t\). Multiplication by \(4w_0=\sqrt{8M}\) gives \(2\pi F\). Since \(M/N=1/(1+x/2)\) and \(Y_0^2=x^{-2}G\), the formula for \(F\) follows. The second derivative of \((1+x/2)^{-1/2}\) is \((3/16)(1+x/2)^{-5/2}\), giving the two bounds for \(c_1\).

Write \(G=1-d,\ d=t+t^2-t^3\). Then \(t\le d\le t+t^2\). Taylor's remainder in \((1-d)^{3/4}\) is nonpositive and has magnitude at most \(d^2\), since \((3/32)(1-d)^{-5/4}<1\) here. Dividing the change by \(4t=x^2\) gives exactly the two bounds for \(c_2\). The lower bound decreases with \(t\) since \((t+t^2)^2/(4t)=t(1+t)^2/4\). Use the upper endpoint and extend continuously to zero. Multiplication of the two expansions uses \(m^3 x^2=\sqrt x\) and leaves the indicated \(dF\) after subtracting \((4m^3-m)/8\). This avoids reduction of a huge floating-point phase.

For the last fall integrate \(K^{3/2}z^{1/2}(1-\kappa z)^{-1/2}/V\) over the unit interval. The second-order Taylor term has coefficient \(3/8\) times a factor in \([1,(1-\kappa)^{-5/2}]\). Integration gives \(2/3,\ 1/5,\ 3/28\) as in line 68. Full time **minus** last fall **plus** actual excess, with symmetric clock error, gives line 70 because \(4w_0\theta=S+\sin S\) up to that error. For even \(m\), \(j=-m\bmod8\). For odd \(m\), \(j=4-m\bmod8\). Thus \(m=4,7,2,5\bmod8\) maps to \(j=4,5,6,7\), respectively.

### Source audit of tail.cpp

Line numbers refer to the supplied files. I assume finite outward interval operations, including elementary functions, correct powers and interval constants, ordinary IEEE binary64 for scalar operations, and the CAPD set contract detailed below.

* **1–15.** Integer inputs here are exactly representable. The endpoint order for \(x\), formulas for \(A,M,N,b,1/Y_0\), and lower clipping at zero are valid. \(B\) is an upper bound, not necessarily \(b(x_0)\). The log argument uses a positive point near the upper end, as required. The tests on \(\kappa,x_0\) are sufficient on these data with the §4 repair. The checks alone do not specify a valid general parameter domain for arbitrary command-line arguments. `bb` and `Bk` at lines 12–14 are unused or redundant.
* **16–37.** The trial constants are guesses. Only the four strict comparisons matter. Every formula through line 34 agrees with the preceding derivation. Taking the larger of the two **upper** endpoints for \(C\) is safe, and the factor \(1.0000001\) increases it. The \(b\) weight appears once, inside both terms of `intI3`, then on the other term of `intE`. The bound \(\lambda\) occurs twice where needed. `sg` is tested on its upper end. The final \(E,\Psi\) in the logs are below \(1.8\cdot10^{-5},8\cdot10^{-4}\) respectively, implying \(q<0.032,\ 3T^2<\rho^2\). Make these assertions in the loop. A successful iteration at or after 40 breaks **before** the update, so all later coefficients match the accepted trial. Even iteration 79 cannot silently accept an updated untested vector.
* **38–61.** The interval for \(g\) is positive. The preceding §5 derivation checks `brK`, `brT`, `brM`, both upper sums, `nu`, `osc`, `excess` and `H2`. The use of `Up` is appropriate for nonnegative error radii, including the evaluation of \(p\) on \([0,\kappa_{\max}]\) in line 59. This last natural interval is wide but safe. Mean terms need both endpoints and retain them. `ga_` is unused.
* **62–76.** The nonzero upper `tt` in the denominator is justified by monotonicity of the remainder bound. The upper endpoint \(-3/16\) is exact and is assigned again with the correct direction. `m3x2` is \(\sqrt x\). The returned “phase” is a bound on \(S+\sin S\), before inversion. The inward speed is the **positive** magnitude. With \(\psi\) measured clockwise from vertical, write \(n=(\sin\psi,\cos\psi)\), \(t_\psi=(\cos\psi,-\sin\psi)\). Then \(Z=K n,\ Z'=-v_r n+v_t t_\psi\), \(v_t=-L/K\). The signed transverse interval is symmetric. Its radius \(N\,\mathrm{ga}\,\lambda I_3(K)/K\) uses the stated upper bound for \(I_3\).
* **77–85.** On each \(x\)-cell the code recomputes the mean energy, monopole speed, \(b\), and central direction. Global angular, transverse and oscillation radii still apply. The three outputs are \(Z_x,Z'_x,Z'_y\) in exactly the preceding signs. The residual is \(o_k-s_k(b-b_m)\). A secant of numerically chosen midpoints is admissible because **any finite** \(s_k,b_m\) work if the same values are restored. The interval hull of all residuals for each coordinate is sufficient. It can lose their mutual dependence without losing any actual state. \(Z_y=K\cos\psi\) is enclosed independently. No precision claim about differentiation of the residuals is required.
* **86–94.** \(h(S)=S+\sin S\) is strictly increasing since \(1+\cos S\) is nonnegative and vanishes only at isolated points. Lines 88–89 are searches. The two directed tests at 90 certify the bracket even near a flat derivative. The integer count in every log is positive. As \(h(S+2\pi k)=h(S)+2\pi k\), subtraction of a whole turn multiplies the nominal \(u,p\) by the same minus sign. The true deviations may be negated too. The field transforms by that same sign on its first four coordinates and is unchanged elsewhere. \(R,R'\), both distances and all escape tests are invariant. Thus one of the two representatives is covered even if the particular lift starting at \(i\) is absent.
* **95–107.** Put \(z=s_m/2,\ d=(S-s_m)/2,\ |d|\le s_r/2\). The nominal imaginary components are \(\cos z-d\sin z,\ -w_0(\sin z+d\cos z)\) up to radii \(q_2=s_r^2/8,w_0 q_2\). The real errors are at most \(E,w_0E\), and the imaginary errors add the same amounts. For a set interpreted as \(mid+C r+I\,box\), column 0 is this shared \(d\), column 1 feeds \(p_x\), column 2 feeds \(u_x\), column 3 feeds the \(p_y\) error including recentering. The second box feeds the entire \(u_y\) error including recentering. Column 4 gives \(-M\pm B C_e/K^3\) after the centre is added. Columns 5 to 8 supply the residuals and \(Z_y\). Column 9 restores all three slopes from the **same** deviation \(b-b_m\) and supplies \(b\) itself. The initial assignments of `c0[6]` and `c0[8]` are overwritten intentionally. This construction relies on zero initialization of the dynamic vectors, matrix identity initialization, and a constructor that encloses interval coefficients, including any recentering it performs. The matrix \(C\) need not be inverted. The residual basis is the identity.
* **108–111.** A failed piece increments `bad` before any early break. With positive piece count, PASS therefore requires every piece to pass. `worst` is the minimum radial energy surplus only. There is no printed lower bound on the slack in (E).

**Floating-point joins.** For a fixed rounding mode and consistent evaluation the repeated endpoint expressions are identical, with outer endpoints explicitly included. Since the library can change the rounding mode, it is preferable to carry each right boundary over as the next left one. I also checked the following reserves for the actual sizes, assuming correctly rounded elementary scalar arithmetic without unsafe compiler rewrites.

1. The logged phase widths exceed 0.003 and counts are 8 through 165. Thus the ideal spacing in \(S\) is at least \(0.003/(2\cdot165)\) by \(h'\le2\). The capped search moves each endpoint by less than 51. Therefore \(|lo|,|hi|<135,\ hi-lo<103\). Each computed boundary differs from its ideal one by less than \(2\cdot10^{-13}\) using \(2^{-52}\) per basic operation (one subtraction, multiplication, division, addition). The radius uses the larger rounded half span, with relative padding \(10^{-7}\), giving more than \(4.5\cdot10^{-13}\) extra on each side at the minimum spacing. Halving is exact here. This covers rounding at the joins and the midpoint choice.
2. Line 101 uses `sym(E+qq)` with a raw double sum. Prefer `sym(Up(I(E)+I(qq)))`. Even for arbitrary IEEE rounding direction the possible shortfall is below \(2\cdot10^{-15}\) here, since \(s_r<6.5\). For the actual motion one can replace \(2/3+2\kappa_{\max}\) in the upper estimate of \(I_3(K)\) by \(2/3+4\kappa_{\max}/3\), with all other upper factors fixed. This saves at least \(2B(1/2)(2\kappa_{\max}/3)/(64\cdot2.01)>4\cdot10^{-13}\) in the bound on \(v\), using \(C_f/w_0\ge1/2,\ B>2.5\cdot10^{-6},\ \kappa_{\max}>4\cdot10^{-5}\). Thus the rounded sum cannot exclude the real trajectory. This reserve applies to the actual trajectories. To guarantee enclosure of every corner of the stated abstract error box as well, use the interval sum above.
3. A recomputed \(x\)-boundary differs from the exact affine interpolation by \(<3\cdot10^{-18}\) on \([0,0.0015]\) by the same four-operation estimate. Even a gap of \(10^{-17}\) is harmless here. To see this without assuming small slopes, bracket a missed \(x\) by covered endpoints on either side. At either endpoint the *unsubtracted* output boxes still contain the actual three components. Indeed \(b/M=x/2\), and the tighter \(2\) in place of \(8/3\) in \(I_3\) leaves drift slack at least \(\mathrm{ga}\lambda^2/(6K^2)>7\cdot10^{-7}\). In the speed squared only the central expression
   \[
   2N(1-\kappa)/K-(5/8)aN(1-\kappa^3)/K^3
   \]
   varies locally. Its derivative has magnitude below 10 on this domain (\(|N'|<2,\,|\kappa'|<17,\,|a'|<1\) in \(x\)). The strict \(0.21881\) estimate for the primitive alone leaves over \(10^{-10}\) in the speed squared radius from the endpoint term of line 60, using \(aN>0.49,\ v_0(K)>0.49\). The transverse radius is global. Finally \(b(x)\) increases, so for each coordinate the two residuals formed with the **same actual component** bracket the desired residual, whatever the slope. The hull includes it. Shared partition points would make this extra argument unnecessary.

### common.h, single.cpp and the terminal theorem

* Lines 13–17 use \(r=u_x^2+u_y^2\), \(R/M=(u_x^2-u_y^2,2u_xu_y)/M\), the two correct displacements and squared distances raised to \(-3/2\). Subtraction is field from 3 minus field from 2. This assumes the CAPD autodiff overload for a real exponent.
* Lines 18–20 implement the real and imaginary parts of \(\bar u P\), and \((p_xu_x-p_yu_y,p_yu_x+p_xu_y)\cdot P\) times two. Both physical outer equations have the factor \(r\). The acceleration multiplier is \(-r(1+b/M)\), and \(\dot b=0\). The interval parameters \(A,1/(1+A)\) contain the true constants for each initial \(b\). Forgetting their correlation enlarges the family. The solver must propagate uncertainty in these parameters, not freeze them at their midpoints. The later tests may use \(A=\sqrt{1-b^2}\) because only the physical subset is required.
* Lines 29–37 request one validated step at a time, evaluate the solution curve over its full reported domain, and check both light-heavy squared distances with the original signs. This requires a curve enclosure for the entire set with remainder over the last step. The positive lower bound on both is sufficient. No test for \(u=0\) is required along the way. A collision there already proves the assertion. The width limit, horizon and exceptions can cause inconclusive runs. None counts as success.
* Lines 24–28 use \(Y^2>4\) as an extra restriction, strictly positive radial velocity, \(\eta=9M/10,\ R=M/\eta,\ s_0=Y-R\), and \(\delta=Y'^2/2-N/s_0>0\). The upper endpoint of \(e+b\sqrt{2MR}/(\sqrt{2\delta}\,s_0^2)\) must be below the **lower** endpoint of \(-\eta\). The final \(r>0\) is necessary for applying the classical test at that instant. Every direction of comparison agrees with `ESCAPE_CRITERIA.md`.
* I checked that criterion itself. The field Jacobian has operator norm \(2/|z|^3\). The segment between the two separations stays at least \(Y-r\) away from zero. Thus \(|e'|\le2br|R'|/(Y-r)^3\), and the weighted outer equation gives \(|Z''|\le N/(Y-r)^2\). While \(e<-\eta\), \(r<R\) and \(r|R'|<\sqrt{2MR}\). While also \(Y'>0\), the derivative of \(Y'^2/2-N/(Y-R)\) is nonnegative by radial projection. Hence \(Y'\ge v=\sqrt{2\delta}\). Integration of \(2b\sqrt{2MR}(s_0+vt)^{-3}\) gives precisely \(b\sqrt{2MR}/(v s_0^2)\). Strict (E) closes both inequalities. On a finite interval the outer acceleration stays bounded, and \(r^2\) has bounded derivative. If its limiting value is positive the equations continue. Otherwise the binary collides. In the global alternative the bounded binary separates linearly from body 1, which therefore escapes in the barycentric frame.
* `single.cpp:3–5` forms \(n=m^2,d=4n^2+1\) and the correct rational \(b,A,M\). With zero-filled storage the state is \((0,1,0,0,-M,-A/M,A/b,0,0,b)\). The widths and stopping horizon only restrict success. Inputs must be exact integers as intended. `atof` and truncated or limited-precision output cannot prove that fact by themselves.

### Supplied logs and coverage

I ran `python3 -B coverage.py logs` and independently checked the file set, every SHA-256 entry in `logs/SHA256SUMS`, full PASS record syntax, positive counts, radial margins and distance bounds, consistent file names and tail headers, and \(K=16\). The 101 records comprise 13 singles and 88 tails with 1,839 pieces. They report 544,013 total steps. The smallest printed radial margin is \(2.385727284\cdot10^{-6}\) at \(j=7,m=37\). The smallest printed squared distance is 0.01742762113 at \(j=4,m=28\) from the tail. Decimal printouts are diagnostics. The strict decisions use internal endpoints.

| \(m\bmod8\) | \(j\) | Release | Singleton tails, stride 8 | Joined intervals |
|---|---|---|---|---|
| 4 | 4 | 4,12,20,28 | 28 through 316 | 316,365,447,632,∞ |
| 7 | 5 | 7,15,23 | 31 through 63 | 70,74,79,84,91,100,111,129,158,224,∞ |
| 2 | 6 | 10,18,26 | 26 through 66 | same as class 7 |
| 5 | 7 | 5,13,21 | 29 through 69 | same as class 7 |

Every consecutive pair of endpoints in the last column gives a closed logged range, with an unbounded final range. The next eligible integers after 63, 66, 69 are 71, 74, 77. This proves the join at 70. Both 26 and 28 have both methods. There are additional shared endpoints between tails. The script's “covered twice” is specifically the intersection of the two methods. \(m=2\) is the only missing positive member of the four classes and is excluded in the theorem.

The finite loop in `coverage.py` through 4999 suffices **in conjunction** with an actual `inf` record below 5000 for each \(j\). A finite upper endpoint of \(10^9\) could fool its sentinel test, but none occurs. My check keeps infinity distinct and tests all eligible smaller integers up to the actual unbounded start. The supplied SHA file covers text logs, not source, executables, library, flags or command lines. A printed `PASS` cannot retrospectively certify a particular build.

### Independent bounds and comparison

`bounds.py` uses integer endpoints on a \(2^{-160}\) grid. Products and quotients use integer floor and ceiling, square roots use `isqrt`, logs use powers of two and the atanh series, and arctangents use small arguments and a geometric tail. Machin's formula encloses \(\pi\). Sine and cosine use Taylor series with geometric remainder for arguments of magnitude at most 3. Decimal comparisons use fractions. Floats only format diagnostics.

The comparison mode uses the printed formulas and separate upper grid sums. The independent mode uses the exact \(I_3(K)\) expression, a smaller strict bootstrap inflation, the actual endpoint product with the logarithm, the positive monomial polynomial and **analytic** integration of both \(J\)'s. In detail, primitives of \(z^{i-3}/(1-z)\) for \(i=0,\ldots,4\) are
\[
 L-1/z-1/(2z^2),\quad L-1/z,\quad L,\quad -\log(1-z),\quad -\log(1-z)-z,
 \qquad L=\log(z/(1-z)).
\]
The endpoint has \(k>0\) even on cells starting at zero. The smallest input to the log is never the zero lower mass endpoint. The grid sums exceeded the analytic results for every comparison. Both modes check a strict bootstrap with interval comparisons. No printed \(E,\mathrm{del}\) or phase is used as a starting guess or certified endpoint.

Across **all 88** tail records, maximum comparison-mode discrepancies were below \(9.2\cdot10^{-10}\) relative for \(E\), \(8.3\cdot10^{-10}\) relative for \(\mathrm{del}\), \(9.8\cdot10^{-11}\) absolute for either speed endpoint and \(9.9\cdot10^{-9}\) absolute for either phase endpoint. These are of the order of the last printed place. All four independent bounds fit inside the displayed bounds in every case. This comparison checks numerical consistency, not exact containment in an unprinted CAPD set.

Selected values follow. `audit.txt` gives more digits and includes the comparison mode. The clock error here is unrelated to the escape criterion's \(\delta\).

| \(j,\ m\) | Calculation | \(E\) | Clock error | \(v_r\) | \(S+\sin S\) |
|---|---|---:|---:|---|---|
| 6, 26 | log | 1.702876e-5 | .01150996 | [.494149569, .494155830] | [−81.215308, −81.111045] |
| | independent | 1.645214e-5 | .01148972 | [.494149696, .494155703] | [−81.215222, −81.111130] |
| 4, 28 | log | 1.455073e-5 | .01017905 | [.494949120, .494955323] | [−82.699143, −82.606529] |
| | independent | 1.412133e-5 | .01016143 | [.494949228, .494955215] | [−82.699069, −82.606603] |
| 7, 70–74 | log | 2.216660e-6 | .00213268 | [.499126406, .499221018] | [−79.887008, −79.855203] |
| | independent | 2.204514e-6 | .00212914 | [.499126423, .499221001] | [−79.886991, −79.855220] |
| 5, 224–∞ | log | 2.145900e-7 | .000270756 | [.499841028, .499929125] | [−81.379079, −81.362402] |
| | independent | 2.143302e-7 | .000270296 | [.499841030, .499929123] | [−81.379074, −81.362407] |
| 4, 632–∞ | log | 2.693439e-8 | .000041012 | [.499910753, .499926944] | [−82.155120, −82.150861] |
| | independent | 2.690910e-8 | .000040941 | [.499910754, .499926944] | [−82.155117, −82.150864] |

### Independent validated integration

I wrote `validate.cpp` from the equations using the C++17 standard library. It has no CAPD includes and does not call the supplied programs. `sweep.py` defines its own finite partition. All 13 integrations from rest passed in 283,602 steps. All **2,972** boxes at \(K=16\) passed in 597,047 steps. Some exploratory Cartesian boxes grew too wide, particularly near \(j=4,m=28\). Retaining the common phase displacement and splitting \(x\) and phase resolved them. No failed subbox is omitted in the final partition.

| Test | Pieces | Minimum light-heavy distance squared | Minimum radial \(\delta\) | Minimum slack in (E) |
|---|---:|---:|---:|---:|
| Release 4 | 1 | .02384 | 4.1314 | .8122 |
| Release 5 | 1 | .23410 | .0006036 | .1337 |
| Release 7 | 1 | .11808 | .68270 | .2358 |
| All releases | 13 | .02325 | .0006036 | .08910 |
| \(j=4,\ m\ge100\) | 320 | .02103 | 4.4324 | .19999 |
| \(j=5,\ m\ge70\) | 264 | .11419 | .70718 | .19996 |
| \(j=6,\ m\ge70\) | 364 | .19605 | .00002627 | .18118 |
| \(j=7,\ m\ge70\) | 640 | .24120 | .000002917 | .19005 |
| All tails, including singleton tails | 2,972 | .01731 | .000002917 | .11755 |

Numbers in this table are shortened downward with room for print rounding. The independent singleton tails use stride 8 in \(28\ldots92,\ 31\ldots63,\ 26\ldots66,\ 29\ldots69\) for \(j=4,5,6,7\). They join the four unbounded ranges shown above. The latter divide \([0,1/m_{\min}^2]\) into 16, 12, 14, 20 closed cells respectively, and each cell uses 20, 22, 26, 32 phase pieces respectively. The finite release list is the one above. This gives full coverage via a different partition from the submitted logs.

#### Validation method and assumptions

1. The Python code adds 13 whole turns to the clock interval and verifies the inverse bracket by directed bisections. Shared integer boundaries cover both subdivisions. The initial set is an independent coordinate box plus one common linear phase generator in \(u_y,p_y\), using the second derivative bounds above. The radial and signed transverse speed, direction, position, \(b\) and \(A\) are simply enclosed on each \(x\)-cell. There is no fitted mass slope. Export rounds out to multiples of \(2^{-48}\) with numerators of magnitude at most \(2^{53}\), exactly imported in binary64. The release cases start directly from rational interval data.
2. `validate.cpp` uses IEEE binary64 with dynamic rounding toward \(+\infty\), sign reversal for lower endpoints, strict compilation, no contraction, and gradual underflow. A lower square root is obtained by rounding \(x/\mathrm{sqrt}_{up}(x)\) down. There are startup checks on rounding, square root and subnormals and checks against invalid operations, overflow, division by zero and rounding-mode change. As with any hardware interval computation, correctness assumes the indicated compiler and hardware semantics.
3. For a proposed positive step \(h\), enclose the entire initial set by \(X\). Grow a tube \(T\) until \(X+[0,h]f(T)\) lies strictly inside it on the nine evolving coordinates, with \(b\) constant. The inverse powers require positive lower bounds for both squared separations throughout \(T\). The first-exit argument gives existence and containment for the entire step. Failed trials are shortened. Step-size tolerances affect only which proved steps are used.
4. `expand` recursively computes coefficients \(y^{(k)}/k!\) by convolution. For a squared distance series \(d\) it uses \(w_0=d_0^{-3/2}\) locally and
   \[
    w_k=-\sum_{i=1}^k(k+i/2)d_iw_{k-i}/(kd_0)
   \]
   from \(d w'=-3d'w/2\). Integration divides each field coefficient by \(k+1\). The step is the degree-19 polynomial plus \(h^{20}\) times the interval order-20 coefficient calculated over \(T\). Taylor's theorem permits a different intermediate point for each coordinate.
5. Represent a set by \(m+\sum g_j[-1,1]\). Evaluate the polynomial at \(m\) with interval \(A\), and its derivative with respect to the initial state by interval forward differentiation over \(X\) at fixed but arbitrary \(A\). The mean-value theorem encloses the polynomial variation. For derivative interval \(J\) and chosen point matrix \(L\), keep \(Lg_j\) and enclose \((J-L)(X-m)\), the centre error and the Taylor remainder by new axis generators. The last state coordinate is copied. Floating point error in the generator products is covered per row by \(10^{-13}\sum_k |L_{ik}|\sum_j |g_{jk}|+10^{-280}\). At most 20 rounded operations per dot product give relative accumulation below \(5\cdot10^{-15}\) against the sum of absolute terms. Even charging a subnormal absolute error per operation over all columns is far below the additive allowance.
6. For long release runs `compress` chooses approximate directions \(Q\) in the first nine coordinates. It encloses each projection radius by \(\sum_j |(Q^T g_j)_i|\) with interval products, adds back the interval defect \((I-QQ^T)(X-m)\) and generator rounding errors and boxes \(b\) separately. The algebra works for arbitrary finite \(Q\), so numerical orthogonality is unnecessary. A run succeeds only upon a strict interval escape test with \(r>0\), reporting both the radial margin and \(-\eta\) minus the upper side of (E).

#### Reproduction

I used Python 3.14.6 and Apple clang 21.0.0 on arm64, offline. Run from this directory with assertions enabled. The commands below regenerate the independent outputs. The sweep uses four single-threaded integrators and has a 420-second per-job timeout. The complete release run took about two minutes and the final sweep about 100 seconds here.

```sh
python3 -B coverage.py logs
python3 -B bounds.py > audit.txt
TMPDIR="$PWD" clang++ -std=c++17 -ffp-model=strict -ffp-contract=off -O3 -Wall -Wextra validate.cpp -o validate
./validate 4 5 7 10 12 13 15 18 20 21 23 26 28 > releases.txt
python3 -B sweep.py > sweep.txt
```

I also tested the exact supplied range for \(j=5,m\ge224\). All 12 pieces passed with radial margin above 0.72 and slack in (E) above 0.1999, recorded in `check224.txt`. To reproduce it pipe `python3 -B bounds.py boxes 5 224 0 12 1` into `./validate`. The final sweep already covers this range within \(j=5,m\ge70\). `checks/` contains the individual tail results and a manifest, `releases.txt` the release results, and `sweep.txt` the counts and minima. A sweep tuple starts with \((j,m_1,m_2,\#S,\#x)\), where a zero upper argument means infinity. The next entries are piece count, total steps, minimum squared distance, radial margin and slack in (E). Step times and decimal margins are summaries. Rerunning the inequalities is the verification.

## What I did not check

* CAPD was unavailable. I did not build or execute the submitted C++, inspect the actual CAPD source or verify its rounding, real powers, trigonometry, vector defaults, doubleton constructor, parameter treatment, solver and dense solution curve semantics. I cannot authenticate the original executables, compiler options or invocations from these files.
* The separate calculation implements the same analytic argument. It remains subject to code review and the stated numerical assumptions. I did not use a proof assistant or independently certify the hardware.
* I did not rerun `boxcheck.py`, the alternative field or the discarded coarse runs, or compare absent companion documents. `boxcheck.py` uses ordinary integration and reconstructs a phase from two components. Its printout alone does not test membership of the entire correlated state. The §7 claims are unnecessary for the argument above.
* I do not decide whether the physical trajectory experiences a heavy-heavy collision on its way to an outgoing regularized state. Either outcome meets the theorem. No conclusion is drawn for \(m=2\) or other classes.
