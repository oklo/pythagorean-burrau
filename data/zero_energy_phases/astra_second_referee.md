# Referee report on the clock and escape windows

**Recommendation — accept with small corrections.** I found no fatal defect. The complete two-window result still relies on the submitted interval program under its stated arithmetic model. I checked the source and reproduced its output. My separate integer calculation proves escape on six closed intervals, including all four endpoints, without using that program's data, interpolation, frame transport or remainder algorithm. I also independently enclosed both saddle speeds. None of this settles the measure of infinite returns.

I used the classical, collision-free meaning of a period and the short-side units of §1. A collision terminates the classical question even if regularization permits further motion. Line numbers below refer to the supplied files. I used the other notes only for context.

## Findings by severity

* **FATAL — none found.**
* **REPAIRABLE — clarify the index in the computable diagonal (§7.2, lines 429–435).** The last construction directly supplies budgets depending on the individual \(n\). If the same bound is to be used for *every* \(n\le X\) in the sample, there is a missing step. For \(2^d\le X<2^{d+1}\), use the minimum of the computed block bounds from \(\lfloor d/2\rfloor\) through \(d\). It tends to infinity, is computable, and costs only a negligible initial segment. Details below. This preserves the claimed asymptotics.
* **MINOR — the identification \(x=n\) in convention 1 needs \(n\ge2\).** Counterexample at \(n=1\) is \((3,4,5)\). The designated shorter leg gives \(b=3/5,\ u=1/3,\ x=3/2\). Actual \(F=0.7214842566\ldots\), whereas \(\mathcal F(1)=0.3134720179\ldots\). Discard one term for density estimates and use the correct leg in finite checks. This makes no difference to Theorem A.
* **MINOR — `branches.py` line 32 says \(u=-1\).** With the paper's positive incoming \(u\) this must read \(u=1\), at \(t=-1/3\). Literally \(z'=(y-2x)/u\) at \(-1\) would give the opposite signs, e.g. positive speed on the plus branch. The executed subtraction and (9) use \(+1\).
* **MINOR — specify the scope of the analytic graph at line 82 and the metric in (24).** The graph describes parabolic escape on the current outward leg. The proof uses precisely this restriction. Distances between phase fractions in D should be circular, or the finite list on the closed interval should include both representatives of the seam when needed.

## 1. Positive-mass estimates for A

Write \(H=|Z'|^2/2-N/Y\) in this section only. Useful coarse bounds are
\[
 1.99<M\le2,\quad 2\le N<2.01,\quad 1-\omega\le b^2,\quad
 \omega^{-1}<1.01,\quad (2b)^{-1}<Y_0<2/b,\quad M^2/(AN)<2.01.
\]
Here \(1-A=b^2/(1+A)\). With the heavy positions at \(0,1\), the light position is \(1-iA/b\), so \(Z=A/M-iA/b\). The heavy offsets in the two light-to-heavy vectors are \(+R/M,-AR/M\). Subtracting the heavy accelerations gives the tide in (10), and the heavy centre accelerates oppositely to the light body with ratio \(b/M\). This yields the factor \(N/M\) in its relative acceleration.

In the complex chart \(R'=2U_s/\bar U\). Substitution of this and \(2|U_s|^2=M+e|U|^2\) in the relative equation yields \(U_{ss}=eU/2+|U|^2\bar U P/2\). Differentiating the physical energy gives \(e_s=2\Re(U_sU\bar P)\). The derivative of \(2|U_s|^2-M-e|U|^2\) vanishes in the extended field, so the constraint survives passage through zero. The reference motion has \(s\)-period \(\pi/\omega\) for \(R\), physical period \(\pi/(2\omega)\). Integrating \(dY/(\sqrt{2N}\,g)\) from 0 to \(Y_0\) by \(Y=Y_0\sin^2\xi\) gives \(t_m\) as stated and \(\omega t_m=TF\).

### Long fall, (12)–(15)

Stop at a first classical collision if one occurs. The bootstrap gives \(|U|\le1.01,\ |R|\le1.1\), offset magnitudes below \(.56\), and all field segments at radius at least \(.96Y\). The eigenvalues of \(D\Phi\) are \(1,-2\) divided by distance cubed. Differentiating gives three terms bounded by 3 and one by 15 in units of inverse fourth power of distance. The weighted linear offset is zero. The coefficients for the remainder and the tide are therefore
\[
  12(2.01)(.56)^2/.96^4 <8.91<10,\qquad
  2(1.1)/.96^3 <2.49<4 .
\]
These prove (12). At release the radial acceleration is strictly more negative than \(-1/(2Y_0^2)\), enough to initiate \(v_b\ge g\) by Taylor expansion.

Since \(|L'|\le10Y^{-3}\), substituting \(S^{-1}=g(S)^2+Y_0^{-1}\) gives
\[
 \int_Y^{Y_0}\frac{dS}{S^3g(S)}=2g/Y_0+2g^3/3\le 2g/Y .
\]
Thus \(|L|\le20g/Y\), and \(L^2/Y^3\le400/Y^6\le Y^{-4}\). The radial equation has absolute error at most \(11Y^{-4}\), so 13 is safe. Integrating \(d(v_b^2)/dY=2Y''\) gives the sharper error \((26/3)(Y^{-3}-Y_0^{-3})\le26g^2/Y^2\). The lower and upper squared coefficients in (13) can be taken as \(4-26/400\) and \(4.02+26/400\). This improves the speed bootstrap.

The conserved energy in Jacobi coordinates is \((A/M)e+(Mb/N)(H-NW)\) up to centre-of-mass motion. The inverse-distance Hessian has norm \(2/|X|^3\), so \(|W|\le .56^2/.96^3\,Y^{-3}\). In \(H\) the radial kinetic error contributes at most \(13/(3Y^3)\) and the tangential kinetic term at most \(200/Y^5\). Hence \(|\Delta H|\le 4.834Y^{-3}<6Y^{-3}\), and
\[
 |e+M|\le2.01(6+2\cdot2.01)bY^{-3}<50bY^{-3}.
\]
The oscillator forcing has coefficient at most \(25(1.01)+2(1.01)^3<28<40\). The exact energy cancellation matters since even a small constant frequency error can accumulate over this long flight.

Set \(B=s-2\theta\). The clock bootstrap gives \(|B|\le2+1/(2\omega)<3\). Integrating \(h\,dB\) by parts costs at most \(6h(s)\) for increasing nonnegative \(h\). For \(h=Y^{-3}\) the physical integral is at most \(2Y^{-3/2}\) by the torque integral. The sine and cosine kernels cost at most 1.01, giving \(40(1.01)(4+6)bY^{-3/2}<800bY^{-3/2}\) for each error. For \(h=Y^{-3/2}\), the physical integral is bounded by
\[
 \log\frac{1+\sqrt{1-20/Y_0}}{1-\sqrt{1-20/Y_0}}
 \le \log(4Y_0/20)\le 2\log(10/b).
\]
Multiplication by \(3\cdot800b\) after conversion to \(s\) gives at most \(24000b\log(10/b)\), sufficient for (14). All inequalities improve strictly once away from release. The integral of \(1/g\) is finite and (14) prevents an infinite \(s\)-interval at finite \(\theta\). On any finite \(s\)-interval the extended variables stay bounded with outer distances positive, so there is no missing continuation case on the fall.

For (15), rotate the fields by the instantaneous angle to put \(Z\) on the negative vertical. No time differentiation of this rotation is involved. The resulting \(R\) differs from \(C^2\) by at most \(1.1D+2400b\) by (14). For the field after removal of its constant and linear terms the bounds in units \(Y^{-4}\) are
\[
 12(.56)^2/.96^4<5,\qquad 24(.56)/.96^4<16.8
\]
for value and offset derivative. The two weights \(NA/M,N/M\) differ from 1 by at most \(2b\) each. Compare the remainders first with unit weights at the actual offsets and then with the equal-mass horizontal offsets. Constant terms are radial, linear terms cancel in each weighted pair, and the reference tangential force is zero. The coefficient is bounded by
\[
 20b+2(16.8)[.51(1.1D+2400b)+b]<40(D+5000b).
\]
Here \(D\) is the running supremum, so it may be frozen at the upper time in the integrals. Torque gives \(80(D+5000b)g/Y\). Integrating \(|\beta'|=|L|/Y^2\) with \(v_b\ge g\) gives \(D\le\arctan(b/M)+40(D+5000b)/Y^2\), hence \(D\le557b<1000b,\ |L|\le10^6bg/Y\).

### Clock comparison, (16)–(17)

On the restricted incoming leg, (6) follows by division by \(dY/dt\) with the sign retained. Integrating from infinity gives \(4/Y-1/(2Y^3)\le v_*^2\le4/Y\). In particular
\[
 0\le v_*^{-1}-\sqrt Y/2 \le 1/(16Y^{3/2})\quad (Y\ge20),
\]
using \((1-x)^{-1/2}\le1+x\) here. This is more than enough for the stated \(Y^{-1/2}\) timing error.

At \(Q=b^{-1/4}\), rationalizing the reciprocal-speed difference from the finite radial fall gives coefficient \(26/(1.9\cdot2\cdot3.9)<10\) multiplying \(1/(S^2g)\). Its integral without the coefficient equals \(2g(Q)\). On \(0\le S\le Q\), the remaining radial integrand is \(\sqrt S(2N)^{-1/2}(1-S/Y_0)^{-1/2}\). The coefficient differs from \(1/2\) by at most \(2b+2bS\), giving the claimed \(10bQ^{5/2}\). Thus the time error at \(Q\) is bounded by \(21Q^{-1/2}+10bQ^{5/2}<40b^{1/8}\). For squared speeds the error is at most
\[
 (26+.5)Q^{-3}+4b/Q+2N/Y_0<50Q^{-3}.
\]

With \(a=T\{F\},\ t=\theta-t_m+a,\ \psi=\omega s-\pi\lfloor F\rfloor\), the identity \(t_0=\omega D_0-T\lfloor F\rfloor\) gives
\[
 t_0(\psi)-t=\omega(D_0-\theta)+(1-\omega)(t_m-\theta).
\]
By (13), \(\theta\le \sqrt{2N}\,t_m/1.9<2t_m\) on this fall. The bound \(10^5 b\log(10/b)+10\sqrt b<100\sqrt b\) follows. The physical derivative of \(r^2\) is \(-4\sin\psi\cos\psi\) with continuous zero at the cusps. Since \(\partial_{r^2}f=(3Y/4)(Y^2+r^2/4)^{-5/2}\), multiplying the Lipschitz constant 2 by \(3/(4Y^4)\) and the time mismatch \(100\sqrt b+E\) gives the second term in (17) with slack. For the direct radial comparison, (15) makes each offset error less than \(3000b\). The coefficient of \(b/Y^2\) from the direct force and centrifugal correction is bounded by
\[
 4/.96^2+2.01(6000)/(20\cdot .96^3)+10^{12}b/20^4<687.
\]
Thus \(10^8\) is ample. The use of \(r^2\) here is important.

Integrating twice, first for the squared speed and then for time, gives
\[
\begin{split}
 B_v(Y)&=50Q^{-3}+2\cdot10^8 b/Y+(400\sqrt b+4E)/(3Y^3),\\
 E&\le40b^{1/8}+2Q^{-1/2}+(2\cdot10^8/15)bQ^{3/2}
       +(400\sqrt b+4E)/(15\sqrt{20}).
\end{split}
\]
Indeed \(Y/Y_0\le 2b^{3/4}\) ensures both speeds exceed \(1.8/\sqrt Y\), and \(1/(2\cdot1.8^3)<.1\) gives the multiplier \(Y^{3/2}/10\) on \(B_v\). The coefficient of \(E\) is below .06, so the paper's \(100b^{1/8}+E/4\) and (16) follow. At 20, \(E\le10^{-46}\) even with (16)'s loose constant, and \(B_v(20)/(3.6/\sqrt{20})<10^{-44}\).

The section comparison uses the restricted state at the **actual** \(\psi\), hence at physical time \(t_0(\psi)\). Moving the restricted state that short physical time costs less than \(10^{-44}\) in each component since position and velocity derivatives are bounded by 1 there. Angular position costs at most \(20D\), velocity costs \(v_bD+|L|/20\). These imply \(10^{-42}\) total and \(10^7b\) horizontal bounds. No Lipschitz inverse of the binary clock is used. Its continuous inverse on compact intervals suffices for convergence of the hit phase, even at a binary collision. After the sign change of \(U,U_s\), comparison on a regular compact continuation uses a smooth system in \(\psi\) and an initial error \(O(b^{1/8})\) at that same phase. This last rate is needed in D.

### The explicit approach to the apocentre, (18)–(19)

For \(y=-z\) the differential inequality \(y''\ge-2/w^2=w''\) holds whenever \(y\ge w\). The tail construction gives \(y-w,y'-w'\ge0\) initially, and the comparison continues while \(t\le0,\ a>0\). At \(\alpha=.300\) the minima of \(w\) through times 0 and \(-1\) exceed 1.25 and 2.6 respectively, by cubing. The time at the hit differs from \(a-20^{3/2}/3\) by at most \(20^{-1/2}+10^{-42}\), hence lies between \(-31\) and 0 in reference time. Since \(|2t_0-\psi|\le.5\), it takes less than 65 in \(\psi\) to reach zero. Including a further 10 gives less than 80 in \(s\).

Under the joint bootstrap in §5.3,
\[
 |P|\le2b/.009^2<30000b,\qquad |e_s|\le8|P|\le240000b.
\]
Including the section error gives \(|e+M|<2\cdot10^7 b\). For the other two errors in (18), the oscillator formula costs at most
\[
 1.01[1600+80(2\cdot10^7+4\cdot30000)]b<2\cdot10^9 b .
\]
This closes the inner bounds and permits the much looser \(10^{14}b\). The offsets differ from \(\pm\mathcal R/2\) by at most \(3\cdot10^{14}b\) and the clock factor differs from \(\mathcal R\) by at most \(10^{15}b\). The position error rate in (19) is bounded by \(130\cdot10^{15}b\). The acceleration error rate divided by \(b\) is at most
\[
 3\cdot10^{15}/.009^2+4/.009^2+4(3\cdot10^{14})/.009^3<2\cdot10^{21}.
\]
Both are below \(10^{26}b\) in absolute error.

With outer error at most .01, the vertical distances to reference primaries are at least 2.59 up to \(t_0=-1\), then at least 1.24. The force Lipschitz constants \(4/2.59^3<1,\ 4/1.24^3<4\) and the velocity block give an integrated bound \(30+4<35\) since \(\mathcal R\,d\psi=dt_0\). Actual and intermediate distances thus comfortably exceed .009. The speed bootstrap follows from \(2/\sqrt y+.01\). Using \(\exp(1)<11/4\) gives
\[
 (10^{-42}+65\cdot10^{26}b)e^{35}<2.4\cdot10^{-27},\qquad
 (10^7+65\cdot10^{26})b e^{35}<1.55\cdot10^{43}b.
\]
The second estimate compares the horizontal equation to zero at the same vertical height. The symmetry holds for every height along the trajectory. The \(10^{-25}\) error alone would be too large for the next Gronwall step.

### From the scalar certificate to (22) and infinite time

Use the actual vertical position and velocity at \(\psi=0\) as scalar data. The inclusion follows from the previous bound and the enlargement in `certify`. The initial discrepancy is now at most \(10^{45}b\). On the proposed \(10^{-10}\) tube the distance vector to either reference primary has length below 102. Its perturbation, including the offset changes, is at most \(10^{-10}+3\cdot10^{14}b\). The squared separation can decrease by less than \(3\cdot10^{-8}<10^{-6}\). This gives \(q-10^{-6}>.009^2\) with the certified lower bound, and the speed bound 120 leaves room up to 130. Both (18) and (19) therefore hold up to any first exit. A field Lipschitz bound before the clock multiplier is \(\max(1,4/(q_{\min}-10^{-6})^{3/2})\). After multiplication by the clock factor this is bounded by twice the stepwise integrand used in (21). The accepted time is below \(3\pi<10\). Consequently
\[
  (10^{45}+10^{27})b e^{480}<8\cdot10^{-145}<10^{-100}.
\]
There can be no first exit. The energy gradient is bounded, for instance by 140 in the dual maximum norm near the terminal box, and \(v>0\) has a margin from \(v^2/2> .000099\). These facts give all three strict inequalities (22).

For the continuation put \(d=10^{-6}\). Each heavy vertical offset has magnitude less than \(d\) until the bootstrap fails. The vertical projection gives \(Z_y''\ge-N/(Z_y-d)^2\). At the accepted endpoint the loss in switching potentials is bounded by
\[
 \frac{2d}{.58(.58-d)}+\frac{N-2}{.58-d}<6\cdot10^{-6}.
\]
The derivative of the new energy is \(Z_y'[Z_y''+N/(Z_y-d)^2]\), nonnegative on the outgoing leg. Thus the energy stays above \(5\cdot10^{-5}\) and the speed exceeds .009. This also gives \(|P|\le2b/(Z_y-d)^2\).

To check physical time against \(s\), the constraint with \(-3<e<-1\) implies \(|U|,|U_s|\le2\) and \(|U||U_s|\le M/\sqrt8<1\) by maximizing \(\rho(M-\rho)/2\), \(\rho=|U|^2\). Differentiating \(\Re(\bar U U_s)\) gives \(M/2+e\rho+\Re(\bar U^2\rho P/2)\), with last term bounded by \(8|P|\). On any complete \(2\pi\) block,
\[
 3\int\rho\,ds\ge\pi M-2-16\pi\sup|P|>.3.
\]
At the start of block \(j\), \(Z_y-d\ge.57+.0009j\). Counting even a partial block at full length gives
\[
 \int|P|ds\le4\pi b[.57^{-2}+(.0009\cdot.57)^{-1}]<24535b<10^5 b.
\]
It follows that \(\int|e_s|ds\le8\cdot10^5 b\). For \(W=\Im U\), write \(W_{ss}=eW/2+J_W\), \(|J_W|\le4|P|\). Then
\[
 (D_W^2)_s=2W_sJ_W-e_s W^2/2,\qquad
 D_W^2=W_s^2-eW^2/2,\qquad W^2\le 2D_W^2.
\]
Dividing by \(2D_W\) gives \(D_W'\le4|P|+|e_s|D_W\), also as an upper derivative at zero by the norm inequality. Starting below \(2\cdot10^{14}b\), one gets \(D_W\le(2\cdot10^{14}+4\cdot10^5)b\exp(8\cdot10^5 b)<10^{16}b\). Hence \(|\Im R|\le4\sqrt2D_W<d\). Energy and inclination both improve strictly. No outer singularity can occur in this tube. Bounded acceleration and the inner bounds preclude finite-\(s\) blowup. Either a classical collision intervenes or the blocks give unbounded physical time and vertical escape. The same estimates work with any fixed positive outbound margins on a regular hyperbolic orbit after reflection as needed, using a late section, small enough inclination, and \(O(b)\) in the block sum with orbit-dependent constant.

## 2. Arrival, convexity and the tail boxes

Differentiating \(w^{-m}\) twice gives \(2m(2m+3)w^{-m-3}\), with both boundary terms zero at \(-\infty\). Thus (5) holds. At \(h=0\) the forcing difference is between 0 and \(3/(4w^4)\). In \(\sup w|h|\) this costs .075 and the Lipschitz factor tends to .4. The \(O(w^{-1})\) incoming condition eliminates both homogeneous integration constants. A larger fixed ball can be treated farther back. Positivity of the real iterates and their time derivative corrections follows by \(f(t,w+h)\ge-2/w^2\) for \(h\ge0\).

**Both signs in §6.1 are correct.** For all \(.299\le\alpha\le.920\) and \(t\le0\),
\[
 w\ge(3\cdot.299\pi/2)^{2/3}>1.25,\quad
 f_y=\frac{2(2y^2-d_r)}{(y^2+d_r)^{5/2}},\quad
 f_{yy}=\frac{6y(3d_r-2y^2)}{(y^2+d_r)^{7/2}},\quad d_r=r^2/4.
\]
Since \(d_r\le1/4\) and the truncated solution also stays above \(w\), the signs are positive and negative. At the finite initial time \(w_{aa}=-2w^{-2}\), \((w')_{aa}=-8w^{-7/2}\). Consequently \(q=y_{aa}\) starts with both \(q,q'<0\). As long as \(q\le0\), \(q''=f_yq+f_{yy}y_a^2\le0\). The cone persists. The truncated Picard iterates on the tail converge for fixed iteration number by dominated convergence (force difference bounded by a constant times \(w^{-4}\) before integration), and their geometric error is uniform, also for the velocity by one integration. Finite continuation gives pointwise limits at every requested time. Concavity of \(y,y'\) passes to limits without differentiating a limit in \(a\). Negating **both** gives convex \(z,v\), unchanged by the positive linear rescaling \(a=T\alpha\).

For (20), linearize by divided differences between \(y\) and \(p_0=w+c/w\), \(c=5/64\). Both are at least \(w\), so \(0\le A_1\le4/w^3\). Expand
\[
 f(t,p_0)=-2p_0^{-2}+(3/4)r^2p_0^{-4}+\mathcal E,\qquad
 |\mathcal E|\le(15/64)p_0^{-6}.
\]
Replacing the first term by \(-2w^{-2}+4cw^{-4}\) costs \(6c^2w^{-6}\), replacing \(p_0^{-4}\) by \(w^{-4}\) in the next costs at most \(3cw^{-6}\), and \((c/w)''=10cw^{-4}\). Thus the residual leading coefficient is \(3r^2/4-6c=(3/4)(r^2-5/8)\), remainder constant \(0.50537109375<.51\).

With \(s_1=2\psi,\ x=1+\cos s_1,\ dt=x\,ds_1/4\), differentiating the proposed \(G_1=\sin s_1\,x(5+2x)/96\) gives \(r^2-5/8\) in physical time. Its half-cycle integral is \(\int_0^2 x^2(5+2x)\,dx/384=1/18\). The primitive can therefore be centred to norm \(1/36\). Cusp times cause no boundary jump. With \(p=w^{-4}\), two integrations by parts have boundary \(p(t)G_2(t)\) and integral against \(-2p'+(t-s)p''\). Both \(p',p''\ge0\), yielding \(4p/36\). Differentiating the original integral once gives boundary \(pG_1-p'G_2\) and integral against \(p''\), hence \(2p'/36\) at apocentre.

The linear integral operator with the actual \(A_1\) contracts in weights \(w,w^3\) with factors \(4/10,4/54\). The stronger solution belongs to the weaker space and uniqueness identifies it. The position and apocentre velocity coefficients are at most
\[
 \frac{.51/54+1/(12\cdot28)}{1-4/54}<.013415,\qquad
 \frac{.51+4(.014)}9+\frac1{3\cdot28}<.074794 .
\]
Here \(\int_{-\infty}^t w^{-6}ds=w^{-9/2}/9\) and \(p'=8w^{-11/2}\). At \(w=28\) the stated .014 and .08 give radii below \(6.38\cdot10^{-7},2.46\cdot10^{-8}\), and at 44 below \(1.644\cdot10^{-7},3.218\cdot10^{-9}\). These fit the four literals. At apocentre the velocity centre must be \(2w^{-1/2}(1-c/w^2)\), as coded.

## 3. Audit of `window.cpp`

I read lines 1–244. The table groups my checks by contiguous source ranges. I found no unsound accepted step under the hypotheses in §6.2. The replay is a reproducibility check. Its agreement with the submitted log alone would not establish inclusion.

| Lines | Check |
|---|---|
| 1–17 | Binary64 and assertions checked at build time. The rounding mode, compiler transformation rules and correctly rounded operations remain run assumptions. Single-double intervals are points. |
| 18–32 | Addition, negation, four-corner product and positive reciprocal/square root enclose. Even a product interval for a square straddling zero is safe, though it can lose positivity. The proof of padding is below. |
| 33–47 | Reduction modulo 2048 gives the same \(2\psi\bmod 2\pi\), including the negative half-cycle. The recurrences divide by \((2k-1)2k\) and \(2k(2k+1)\). Even the degree-40 Lagrange error \(\pi^{41}/41!\) is below \(7.23\cdot10^{-30}\). For \(r=\cos^2\psi\), \(r_\psi=-\sin(2\psi)\) and \(r_{\psi\psi}=2-4r\) give exactly these normalized coefficients. |
| 48–68 | Convolutions use only known coefficients. In \(2qg'+3q'g=0\) the coefficient at degree \(k-1\) gives \(2kq_0g_k=-\sum_{i=1}^k(2k+i)q_i g_{k-i}\). Both state recurrences include the factor \(r\) and divide by \(k+1\). |
| 69–76 | For each fixed \(r_0\), expand the first velocity coefficient around the tested point \(m\). Its derivative in \(z\) is \(-2r_0(r_0^2/4-2z^2)g/q\). The segment to \(m\) lies in the starting interval. The interval for \(r_0\) is used in both terms, so no missing derivative in \(r\) occurs. |
| 77–94 | Solving \(qW=(q-3z^2)g\) coefficient by coefficient gives the force derivative series \(-2rW\). The Horner loop with its final multiplication gives either \(\sum_{1}^{11} h^j X_j\) or exactly the enclosure of \(h^{12}X_{12}\). The latter uses the whole tube. |
| 95–105 | `varjet` applies the variational recurrence to degree 11, including the input column at degree zero. Only degrees through 10 of the field derivative are needed. These are derivatives of the actual finite polynomial coefficients in the initial state. |
| 106–134 | `box` takes an axis-aligned hull. `makeFrame` adds transformed recentring error before symmetrizing. Any nonsingular new basis works. Both inverse operations enclose the determinant. See below. |
| 136–156 | Negative indices are reduced correctly. The enlargements in \(r,r_\psi\) use bounds 1 and 2, the clipping to \([0,1]\) is valid, and all higher coefficients follow. A proposed radius needs no prior accuracy. On the position tube, \(\lvert v_\psi\rvert \le2r/q\) since \(\lvert z\rvert \le\sqrt q\). Thus the resulting velocity box holds up to a possible first position exit. Strictly smaller required displacement precludes exit. Positive \(q\) and bounded states give continuation. The tests imply \(q>.00010,\ \lvert z\rvert \le101,\ \lvert v\rvert \le120\). The upper endpoint in the cost computation encloses (21). |
| 157–168 | Taylor's theorem applies componentwise in smooth \(\psi\) even at \(r=0\) with \(q>0\). Replacing the ordinary output by a rotated one is valid by the separate argument below. The discarded preliminary bound and remainder-size cutoff can only reject a step. There is no mutation of the live path or frame before a possible `false` return. |
| 169–191 | The cube brackets are checked by outward cubing, so a bad proposal can cause failure but cannot certify a bad root. The square, signed position and velocity formulas match (20). Starts are at integer mesh indices \(-mP\). Each successful increment is positive, and a skipped zero would trip the assertion. `growth` for this path is discarded at zero. |
| 192–212 | Secants are formed for the two coordinates independently. The new growth count starts at zero and the initial frame encloses the entire enlarged rectangle. Only a tested node below \(3P\) can return success, giving \(\psi<3\pi\), even if a last attempted step overshoots. The width check is solely a rejection filter. The terminal test has the claimed slack, since the actual tests use \(z_{\min}>.6,\ v_{\min}>0,\ H_{\min}>.0001\), with margins to .59 and .000099. |
| 213–244 | Dyadic bisection of \([0,1]\) to depth 14 is exact. Both children must pass on a successful subdivided cell. The loops use nodes 93–184 and 299–365, all initialized afresh within the array. Cell ranges are exactly \([94,184]/200\) and \([300,365]/1000\). The integer indices, counters and depths fit their types. Both calls must succeed. |

**Rounding.** Put \(u=2^{-53}\), and let \(a\) be the computed endpoint before padding. The error relative to \(|a|\) costs at most \(u/(1-u)\) times \(|a|\) plus a subnormal allowance below \(10^{-322}\) for these operations. Selecting an extremum is safe by monotonicity of rounding. The pad before the last rounding is at least \((1-u)(4u|a|+10^{-200}-10^{-322})\) up to another negligible subnormal allowance. Multiplication by the power of two is exact away from underflow. The final rounding costs at most \(u(|a|+\mathrm{pad})+10^{-322}\). The net displacement covers the original error, including cancellation and underflow. The magnitude guards leave ample overflow margin. Negative zero makes no difference. The run uses nearest binary64 literals for the two \(\pi\) endpoints, hexadecimal `0x1.921fb54442d18p+1` and `0x1.921fb54442d1ap+1`. The Machin series bounds in `referee-bounds.py` check the bracket. For portability these could be written in hex directly. The rounded `0.000001` is low by \(4.53\cdot10^{-23}\) or less. Even at the smallest accepted \(q\), the downward padding on the subtraction exceeds this deficit by over two orders of magnitude. The rounded `1e-8` used here is slightly high. The actual vertical errors also have enormous slack.

**Rotated step.** For a fixed exact mesh step let \(P_h\) include the constant term. The current centre \(c\) is a point, the coordinate intervals \(X\) are symmetric and \(B=\left(\begin{smallmatrix}a&-b\\b&a\end{smallmatrix}\right)\). All segments \(c+tBX,\ 0\le t\le1\) lie in the computed hull. For each true input,
\[
  P_h(c+Bx)=P_h(c)+\int_0^1 DP_h(c+tBx)B x\,dt .
\]
The two column enclosures from `varjet` enclose the integrated columns by convexity of intervals. The mean-value substitution in `jet` encloses the **values** of the exact series. The variational recursion differentiates the defining equations of those coefficients, avoiding any differentiation of an interval midpoint or of the implemented interval extension. The true state remainder is added separately from the whole tube, so no variational remainder is missing. With the newly selected \(a,b\), the inverse is
\[
 (a^2+b^2)^{-1}\begin{pmatrix}a&b\\-b&a\end{pmatrix}.
\]
Both transported columns and the displacement between the provisional interval centre (including remainder) and the stored point use this inverse. Multiplication by an interval matrix and subsequent symmetrization can enlarge dependencies harmlessly. There is no reliance on exact normalization of the chosen basis.

**Secants.** Write \(f_j\) for a true scalar coordinate at equally spaced fractions. The slope to the right at any subcell is bounded below by the preceding secant, while convexity places the graph below its own chord. Thus for \(0\le s\le1\),
\[
 f_k+s(f_k-f_{k-1})\le f(k+s)\le f_k+s(f_{k+1}-f_k)
\]
in grid units. This is valid also for negative slopes. Intervalizing the two expressions separately over the subcell encloses their respective extrema. Repeated occurrences of \(f_k\) merely widen the result. The left neighbours .465 and .299 are in the proved range. The two enclosures may be combined as a rectangle even when the two extrema occur at different fractions.

### Independent polynomial residual check

`referee-flow.py` is self-contained. It uses exact integers with unit \(2^{-116}\), rational arithmetic, a Machin bracket for \(\pi\), and integer square and cube root bounds. It begins with the entire selected phase interval at \(-m\pi\), using **wider** tail coefficients .015 and .09 after the derivation above. It adds independent \(10^{-8}\) radii at zero. No submitted output or node values enter. The following displayed bounds are rounded conservatively from the two logs.

| Closed fractions | \(m\) | terminal \(\psi/\pi\) | \(H_z\) above | cost below | \(q\) above after zero |
|---|---:|---:|---:|---:|---:|
| .29999999–.30000001 | 640 | 537/256 | .00119 | 52.46 | .0780 |
| .34999999–.35000001 | 192 | 29/16 | 1.495 | 84.97 | .0296 |
| .36499999–.365 | 256 | 453/256 | 3.221 | 146.18 | .00930 |
| .470–.47002 | 64 | 47/64 | 13.42 | 150.09 | .00417 |
| .5999–.6001 | 32 | 7/8 | 1.567 | 12.74 | .0966 |
| .91999–.920 | 64 | 165/128 | .00105 | 7.57 | .2493 |

Here is the justification of this second algorithm. Normalize the step to \(0\le X\le1\). The true angular length differs from its approximation \(h\) by at most two units. At a reduced angle of magnitude at most \(\pi\), summing 81 sine/cosine terms gives a base value error below 5000 units. Each recursively floored term has error bounded by \(\sum 4^j/j!<55\) units at the rounded argument, the argument error is below 3 units, and \(4^{81}/81!<2^{-116}\). Local sine/cosine coefficient propagation has multiplier at most \(2h/(j+1)<1\), with less than 6 new units of error at each order. The 10000-unit allowance per coefficient plus a Lagrange remainder bounds \(|R-r|\) by `dr` for the degree-18 forcing polynomial. Integrating \(R\) with this allowance bounds physical elapsed time \(\Delta\).

The predictions \(Z,V,G\) can be arbitrary polynomials. All products used for their verification are full integer convolutions. With \(Q=Z^2+R^2/4\), the coefficient 1-norm of \(Q^3G^2-1\) bounds its supremum by \(\eta<1/2\). Since \(G(0)>0\), \(G\) stays positive and \(|G-Q^{-3/2}|\le\eta Q^{-3/2}\). The same norm bounds the defects of \(Z_X-hRV,\ V_X+2hRZG\). The corrections for the length, forcing and inverse power use \(|r|\le1,\ |rf|\le2|r|/q,\ |\partial_r(rf)|\le4/q\), with \(q\) bounded below on all comparison segments. In real units, for length error \(\delta h\) and forcing error \(\delta r\), the extra position and velocity allowances are
\[
 (\delta h+h\delta r)\|V\|_1,\qquad
 (2\delta h+4h\delta r+2h\sup|R|\,\eta)/q_{\min}.
\]
The position tube bounds \(|f_z|\) by \(K\) using the interval for \(2z^2-r^2/4\). Up to first exit the two absolute errors are bounded by the nonnegative matrix exponential
\[
 \exp\left(\Delta\begin{pmatrix}0&1\\K&0\end{pmatrix}\right)
\]
applied to the initial radii plus the defect bounds. This follows by variation of constants since the multiplier of the matrix is the nonnegative physical clock rate, and the length in \(X\) is 1. For \(x=K\Delta^2<1\) the even series is bounded by \(1/(1-x/2)\) and the upper off-diagonal by \(\Delta/(1-x/6)\), by term ratios. The lower off-diagonal is \(K\) times the upper. A strict radius test closes the tube. This calculation uses neither a frame nor a derivative of the predictor. The routine also checks the tube bounds and sums (21) after zero. Float conversions serve only for display. The small ordinary Runge–Kutta probe is exploratory and has no weight in the certificates.

## 4. The arithmetic example in A

The inverse parameter \(u=b/(1+A)=q/p\) gives \(M=2/(1+u^2),\ N=M(1+u)\), and \(Y_0=(1-u^2)\sqrt{1+u^2}/(2u)\). Substitution gives (23) with \(x=1/(2u)\). For a direct remainder bound set \(t=1/x\le1/2\). With \(s=t^2/4\), the product \((1-s)^{3/2}(1+s)^{3/4}\) lies between \(1-3s/2\) and 1, by combining the powers or using convexity of the first factor. The last factor differs from \(1-t/4\) by at most \(3t^2/32\). After multiplying by \(x^{3/2}/2\) the error is smaller than \(2/\sqrt{x}\).

For \(x=m^2+\ell/2,\ m\ge100,\ |\ell|\le2\sqrt m\), put \(h=\ell/(2m^2)\). Then \(|h|\le m^{-3/2}\). The quadratic expansion of \((1+h)^{3/2}\) has error at most \(|h|^3\), and the constant approximation to \((1+h)^{1/2}\) costs at most \(|h|\). Consequently
\[
 F=\frac{4m^3+(3\ell-1)m}{8}+\frac{3\ell^2}{64m}+\mathcal E,\qquad
 |\mathcal E|\le 2/\sqrt{x}+\tfrac12 m^{-3/2}+\tfrac18 m^{-1/2}<10/\sqrt m.
\]
With \(m=9k^2,\ \ell=4k+1\), indeed \(2m^2+\ell=162k^4+4k+1\). For odd \(k\), the numerator of the first term is \(4+14\equiv2\bmod8\). The second term is \(1/12+1/(24k)+1/(192k^2)\). Thus at the stated cutoff the phase is within \(5/k\) of \(1/3\), with no wrap. Also \(b=2p/(p^2+1)<2/p<1/m^2<10^{-400}\). Odd \(p\) gives integral halves differing by 1, hence primitivity. The checker also evaluates \(F^4\) as a rational directly from §1, bounding \(10^{18}F\) by two successive integer square roots. The first allowed odd \(k=10^{101}+1\) and two other large tests all give \(\lfloor10^{18}\{F\}\rfloor=333333333333333333\).

## 5. Theorem B

### Tails and ordinary events

In the tail contraction one can take \(|a-a_0|\le\eta(a_0-t_{\rm end})\) for small fixed \(\eta\) and \(t_{\rm end}\) sufficiently negative. Indeed the complex \(w/w_0\) stays uniformly close to 1, \(h/w_0=O(w_0^{-2})\), and the force denominator stays in a sector about the positive real axis after division by \(w_0^2\). The strict ball and contraction inequalities persist with the real weight. Uniform convergence on smaller disks gives analytic dependence in \(a\). The disk radius at the observation time is comparable to \(w^{3/2}\), so Cauchy bounds \(h_a=O(w^{-5/2})\). Thus \(y_a=2w^{-1/2}+O(w^{-5/2})>0\). The velocity integral is analytic by the same convergence. Absolute observation phases are fixed, so the cusp in \(t\) introduces no differentiation in a moving forcing phase. The \(\psi\)-flow is analytic through a binary collision with \(z\ne0\).

For any final zero-speed escape, integrating (6) out to infinity gives the same inverse-speed bounds as above, hence \(t=Y^{3/2}/3+\text{constant}+O(Y^{-1/2})\). Inversion costs \(O(Y^{-1})\) in position. Reversal and choice of side give exactly the incoming class. At a late fixed outgoing section, the intercept is determined analytically by position by the nonzero derivative. All nearby solutions escaping parabolically on this leg have intercepts within a uniform \(O(Y^{-1/2})\) of the monopole estimate, where the derivative has the same sign. This rules out a second local sheet *for this final leg*. A return followed much later by escape would not pass the same itinerary test.

Ordinary zeros are simple since a zero with zero velocity gives the identically zero local solution. An arrival coming from below has positive velocity increasing until its first crossing or collision. In particular a globally regular parabolic departure with no crossing is impossible. After the final zero, a turn gives a new crossing or a collision. Indefinite monotone outward motion must be unbounded by strict inward acceleration on compact nonzero height ranges. Its speed has a limit, positive exactly when the open outward \(H_z>0\) test is eventually reached.

### Similarity dynamics and saddle test

Near the first singular epoch, integrating \(8/u^4\) against \(u^2du/\sqrt{1-u^2}\) gives \(v=O(1/u)\), and integrating once more gives convergence of \(z\) with error \(O(u^2)\). A zero limit bounds both \(x\) and \(y\) in (7). Direct differentiation yields
\[
 u^4 z''=(1-u^2)\dot y-(1-2u^2)y-2x .
\]
Thus the signs in (7) hold. For \(\mathscr E=(1-u^2)y^2/2-G(x)\), the derivative is \((1-u^2)y^2\), forcing a bounded orbit's limit set into \(y=0,\ G'=0,\ u=0\). Connectedness gives one saddle or the origin. At \(x=0\) the transverse polynomial is \(\lambda^2-\lambda+14\), so the only stable direction is the invariant \(u\)-axis. A first collision of an arriving orbit cannot be on it by uniqueness. At \(x=\pm l\) one has \(G''=9/2\), with transverse eigenvalues \((1\pm\sqrt{19})/2\) in addition to \(-1\). The vector field is analytic on a genuine open neighborhood allowing negative \(u\). The analytic stable manifold theorem applies, and the fixed small \(u>0\) entry section is transverse to the flow. The sign of \(z\) is fixed in a sufficiently small such neighborhood. Infinite zeros cannot accumulate at a finite time.

On the unstable branches, \(G-11/4\ge0\) and the energy increment \(J\) is positive after departure. Hence \(y\) cannot reverse, \(dJ/dd=|y|\), and \(d=10\) is attained transversely. The vector field has at most linear growth on the collision face. This proves the reduction (8) without assuming uniqueness from a singular scalar initial value.

**Integer certificate.** In `branches.py` lines 3–10 the stored \(L\) is \(\lfloor S\sqrt3/2\rfloor\). With its truncated abscissa the two denominators bracket the true root at that abscissa, and the two floors lose less than two units. The additional 40 covers moving \(x\) by one unit since \(|2x|+2|x|/(x^2+1/4)^{3/2}<40\) here. Lines 12–31 handle the extrema at distances \(l,2l\) on the minus branch with room for truncation. The initial minimum is exact. Monotonic \(J\) gives the lower Euler step, while \(D_*^2\le2(U+hD_*+M_*)\) gives the stated upper root. Integer square root followed by floor division and one unit upward suffices even for that upper step. Lines 32–43 restore the signed speed and subtract \(2x\) using the correct endpoints. The sign typo in the comment is harmless.

For an independent comparison, `referee-saddles.py` uses \(w_c=\sqrt{x^2+1/4}\) and
\[
 G-11/4=(w_c-1)^2(1+2/w_c).
\]
It encloses this product over a whole step of size \(2^{-14}\) by interval ranges for \(w_c\). With constant potential difference \(A_c\) the comparison flow from \(J_0\) increases by \(h\sqrt{2(J_0+A_c)}+h^2/2\). Equivalently, differentiate \(\sqrt{2(J+A_c)}\) to bound its slope above or below by 1 using the appropriate constant bound. A zero lower radicand uses increment zero. Integer rounding at scale \(2^{70}\) gives
\[
 -.542650<v_+<-.542575,\qquad -.030572<v_-<-.030486 .
\]
Both strictly verify (9).

The remaining duration \(1/3\) changes speed by at most \(1/96\) while \(|z|\ge8\), with displacement at most \((.544+1/96)/3\). This improves the distance bound on either branch. Both velocities remain negative. For the plus sign \(B_*<-.541\sqrt8<-1\). For the minus sign \(0<B_*<.032\sqrt{11}<1/5\). Reflection preserves this signed invariant, time reversal negates it and positive scaling preserves it. The two sets and their negatives are disjoint. An outgoing orbit tending to a Lagrange saddle would reverse in log time to the corresponding unstable branch or equilibrium. The equilibrium has \(z(0)=0\), excluded here.

On the outgoing model the energy derivative is \(-\dot x^2\). If \(x\) is bounded this also bounds \(\dot x\) and forces convergence to an equilibrium. Only zero remains, with eigenvalues \((-1\pm i\sqrt{55})/2\). The nontrivial solution winds with angular speed bounded away from zero in linear focus coordinates, giving arbitrarily many transverse zeros. Unbounded \(x\) reaches a large \(|x|\) with \(x\dot x\ge0\). Then \((2x+\dot x)^2/2\ge2x^2>2/|x|\), already enough for strict escape.

### Off-manifold exits and global continuation

A stable manifold alone would not exclude returning sheets of collisions. Here a fixed late entry can be chosen so that nearby points on the local stable manifold stay in the saddle neighborhood. For any off-manifold sequence tending to the given point, first exit times tend to infinity. A limit exit point has an entire past in that small neighborhood, hence is a nonstationary local unstable point in \(u=0\). After passing to a branch subsequence, finite flow to \(d=10\) and its transverse hit give convergent data there. With \(u=\epsilon\) at the hit, scaled time relative to the epoch is \(\pm\int_0^U s^2(1-\epsilon^2s^2)^{-1/2}ds\) using unsigned magnitude \(U=u/\epsilon\). Signed \(U\) gives regular equations through zero, since the limiting \(z(0)\) is separated from zero. At later ordinary model zeros the primaries are separated. Thus convergence holds to any fixed finite model test. In original time the test is within \(O(\epsilon^3)\) of the epoch. This proves both the exclusion of other sheets at this epoch and the escape-or-many-zeros alternative for nearby off-manifold arrivals. A pullback of one analytic defining equation at a fixed entry now suffices.

I checked the continuation on the **line** using
\[
 z(t;a+T)=z(t-T;a).
\]
This follows by uniqueness at infinity. Increasing \(a\) by \(T\) shifts a prescribed event by one binary period. A fixed absolute epoch or gap remains a real restriction on the line. More directly the real tail construction works on \(a-t\ge K\) with a universal large \(K\), since \(0\le r\le1\) uniformly. For \(a>c_{j+1}+K\) the orbit is regular and strictly negative through \(c_{j+1}\). This proves the whole-line obstruction without any unjustified uniformity in the pointwise notation (4).

* For a fixed first collision epoch, an interval of membership has constant finite prior count by tail control, simplicity and the stable sign near the endpoint in time. At a finite parameter endpoint an earlier first collision would yield either strict escape before the prescribed epoch or arbitrarily many earlier zeros along a subsequence. Both contradict membership. Regularity through the prescribed epoch is open. The limit therefore collides there and the analytic identity theorem extends the interval. Neither a finite endpoint nor the whole line is possible.
* For fixed total count \(k\ge1\) and last gap, local continuation through the last zero to the late analytic graph works in both directions because nearby members already have all \(k\) zeros by the observation time. At a finite parameter endpoint, a first collision through the upper gap boundary is excluded by the same dichotomy, including at that boundary since the total count is bounded and strict escape is forbidden at **any** time. Compactness through the boundary preserves all zeros with no mergers, disappearance into the past or contact with regular binary epochs. From a positive distance on the last outward leg the limit cannot turn transversely while the members are still outgoing. It cannot subsequently collide without turning. It escapes, and openness excludes a positive terminal speed. Thus this endpoint too is a member and analytic extension applies. Fixing the gap prevents loss of the last leg at infinite time.

In each case local analytic sets on a line with no intervals consist of isolated points. Taking countable unions is legitimate. A simultaneous regular brake has the pair at an apocentre with \(z\ne0,\ v=0\). Reflection gives a parabolic future, establishing its inclusion. These arguments bound no measure of the infinite-crossing alternative.

## 6. Theorem C

### Distribution in thin regions

The factor left after removing \(x^{3/2}/2\) in (23) is analytic in \(1/x\) near 0. Thus \(\mathcal F''(x)\sim(3/8)x^{-1/2}\), including a uniform two-sided bound on the tails needed here. On \(D\le n<2D\), ignoring \(n=1\), the second derivative estimate with frequency \(h\ne0\) gives
\[
 \left|\sum e^{2\pi i h\mathcal F(n)}\right|
 \ll |h|^{1/2}D^{3/4}+|h|^{-1/2}D^{1/4}.
\]
The bound applies to partial blocks as well. Summing for fixed \(h\) proves Weyl's criterion for initial segments, and the full blocks individually have the same limiting distribution.

For convention 2 take \(R_0=\sqrt H,\ \eta=\delta/(1+\sqrt{1-\delta^2})\), \(B=\eta R_0\ge1\) eventually. For small enough \(\delta\) the smaller leg is unambiguous. Each triple recovers its reduced \(q/p=b/(1+A)\). Conversely \(q\le\eta p\) gives the short leg \(2pq\) before reduction. The gcd of the Euclid entries divides 2 by coprimality, and is 2 exactly for both odd. This gives precisely the two radial cutoffs in the submission. In particular, dropping both-odd parameters would lose the main contribution at the thinnest edge. For example when \(H=400,\ \delta=.1\), all four eligible primitive triples have odd short leg, as also checked by direct leg enumeration in `referee-bounds.py`.

A uniform count lower bound can be made explicit in two regimes. For \(1\le B\le B_0\), use \(q=1\) and odd \(1.1R_0\le p\le1.3R_0\). This gives \(\gg R_0\gg_{B_0}\eta R_0^2\), even at the endpoint. For \(B>B_0\) use \(p\le.9R_0\), where the radial cut is automatic eventually. Summing \(\lfloor\eta p\rfloor\) gives area \(.9^2\eta R_0^2/2\) up to \(O(R_0)\). Removing divisibility by each \(2\le d\le D\) costs at most the area times \(\sum_{d\ge2}d^{-2}<1\) plus \(O_D(R_0)\). In the full bounding rectangle the large-divisor cost is at most \(2\eta R_0^2\sum_{d>D} d^{-2}\). Choose fixed \(D\) large then \(B_0\) large. The same rectangle gives the matching upper order.

After discarding \(p<\varepsilon R_0\) at relative cost \(O(\varepsilon^2)\), apply truncated Möbius inversion to the numerator with the parity-dependent cutoffs left in place. Its omitted contribution is \(O(\eta R_0^2/D)\) even for thin rows, since the product of the counts of positive multiples is bounded by the product of the unrounded quotients. For each fixed \(d\le D\) and \(q\) divisible by \(d\), parity splits \(p\) into at most a bounded number of progression intervals of step at most \(2D\). The absolute second derivative in \(p\) is comparable to
\[
 |h|R_0^{-1/2}q^{-3/2}
\]
with constants depending on \(\varepsilon\). Passing to a progression multiplies the derivative by the square of its step. The resulting bound per row divided by \(R_0\) is
\[
 O_{\varepsilon,h,D}\big(R_0^{-1/4}q^{-3/4}+(q/R_0)^{3/4}\big)
 =O_{\varepsilon,h,D}(R_0^{-1/4}+\eta^{3/4})=o(1).
\]
There are at most \(\sqrt2\eta R_0\) rows, including when that number stays bounded. Divide by the count lower bound, take the height limit first, then send \(D\) to infinity and \(\varepsilon\) to zero. No growing-row assumption or monotonicity of \(\delta\) enters. The assertion for arbitrary allowed cutoffs follows.

### Periods, passage count and uniformity

A classical period \(P>0\) repeats the labelled rest data. Uniqueness gives time symmetry at 0 and then at \(P/2\). In any collision-free segment \(U\ne0\), so a rest forces \(U_s=0\) and \(V=0\). The initial decrease of \(Y\) excludes a rest through the section. Near a limiting binary collision \(|U_s|\) tends to 1, which precludes a false limiting brake from a degenerate time conversion.

For an infinitely crossing limit choose a finite regularized segment extending past \(J+1\) chosen crossings and past \(t-a=L+1\). There can be no simultaneous brake there by B and reflection. On the compact segment, outer distances and \(|U_s|+|V|\) have strictly positive minima. Each crossing supplies three ordered times with a strict two-sided dip in \(z^2\), on pairwise disjoint subintervals. All these *finite* tests persist by §5.3, including convergence of the elapsed time offset via the regularized clock. If the hit phase varies, extend the compact comparison slightly at the starting end. At the circle seam use a neighboring lift and the corresponding sign of \(U\). An earlier collision suffices throughout.

For the true classical trajectory, \(Y^2=Z\cdot Z\) is analytic even if \(Z=0\) at a nonsingular point. It is nonconstant by the initial fall. A minimum inside each dip is isolated and strict by analyticity. The positions need never cross any given line and the heavy labels remain unchanged. Up to the endpoint there is no brake, so the time inequality is impossible. **After** the endpoint all \(J+1\) strict minima are already strictly before any brake. Thus every later brake fails the count inequality, even if the next excursion were arbitrarily long. This proves exclusion for the **union** in (2) with no uniform-in-time trajectory approximation.

A hyperbolically escaping restricted limit has a strict test at finite time and the all-time bootstrap with fixed margins, so also has a transferring neighborhood. Together the two types of neighborhoods cover a full-length open set by B. Finite closed subarcs inside it approximate unit length from below and admit a common small mass bound by compactness. Their boundaries have measure zero. Weak convergence of phases and convergence \(b\to0\) in probability suffice by subtracting the probability of exceeding that bound. Dependence between the phase and mass is harmless. In particular (1) has length \(.065+.450=103/200\). The same reasoning on just the escape set proves the conditional density-one result.

For general sampling sequences the diagonal follows by choosing successively large indices after which the failure probability at fixed equal budget \(j\) is below \(1/j\). For computability in convention 1 the finite-list search needs only semidecisions for strict inclusions. The tail contraction has a strict effective factor below \(1/2\) for sufficiently large \(w\), including 100 by bounding \(4/(w-1/w)^3\). Its truncated integrals and omitted tails can be controlled by (5) and one integration. The monotone clock inverse can be enclosed by searching for strict brackets on either side, even at a flat point. The \(Y=20\) crossing is transverse in physical time. Equations (13)–(17) give shrinking effective errors including the speed and angle. On each compact regular tube the interval Euler estimates in the submission follow from bounded first derivatives and a bounded second time derivative, with the width recursion summing to \(O(d_0+d_{\rm param}+h)\) on the fixed segment. Small trial extensions and strict positive distance tests cover the compact orbit. For escape, the numerical margin \(9\cdot10^{-5}\) in (22) must be replaced by an arbitrary positive rational margin as allowed at line 434. The sum bound in §6.3 then has computable constants. These facts justify a dovetailed open cover search.

Let \(j_d\) be the submitted computable block choice. Every fixed \(j\) qualifies eventually, since a finite successful list appears at a finite search step and dyadic equidistribution applies to its finite union. The actual membership tests are algebraic, even at rational interval endpoints. Thus \(j_d\to\infty\) with exceptions at most \(2\cdot2^d/j_d\) per sufficiently late block. If the budget is to depend on the upper sample limit \(X\), set
\[
 g(X)=\min_{\lfloor d/2\rfloor\le r\le d}j_r,\qquad d=\lfloor\log_2 X\rfloor .
\]
Apply monotonicity in the budget and sum the full-block bounds, including a partial last block at full cost. The failure proportion is bounded by \(2^{\lfloor d/2\rfloor-d}+4/g(X)\) eventually. This supplies the clarification noted above.

## 7. Theorem D

I checked separately the degenerate case, where fixed-time continuous dependence without a rate would be inadequate.

1. **Finiteness.** For a fixed first collision epoch and fixed prior count, any accumulating member sequence on a compact lift interval has a member limit. An earlier singularity is excluded by the escape-or-many-zeros dichotomy, and local stable membership preserves the count. The last-gap argument above works for arbitrary member sequences with fixed gap and count. Closed discrete subsets of the compact interval are finite. The uniform incoming tail bounds the epochs from below. A regular brake reflects at nonzero height, so at most \(J\) earlier crossings give at most \(2J\) in total, with the last time bounded by twice the upper brake time minus the uniform past bound. This leaves finitely many relevant gaps and counts. These facts give the finite set \(S\). If it were empty the compactness step below already excludes every sufficiently thin qualifying orbit.
2. **Contradiction sequence.** Failure of every power bound allows \(b_i\to0\) with distance greater than \(b_i^{1/i}\), by setting the candidate constant to 1. Extract a lift limit \(a_0\) and a brake time limit \(t_*\) between the uniform section lower bound and \(T+L\). Compare up to the first singularity of the limit if it precedes or equals \(t_*\). Otherwise strict monotonicity of the limiting clock, with uniform convergence on a slightly larger regular interval, identifies the limiting \(\psi\) by bracketing. The brake then limits to a simultaneous regular brake. Either event has at most \(J\) earlier zeros by persistence of any finite set of prior dips. Thus \(a_0/T\) modulo 1 belongs to \(S\). In particular \(\lambda=|a-a_0|\ge T\,\operatorname{dist}(\{F\},S)>0\) and \(\log(1/\lambda)=o(\log(1/b))\).
3. **Regular case.** The same-phase estimates give \(O(b^{1/8})\) for the outer state against the current restricted parameter on this compact segment. The inner errors are \(O(b)\) by the forced oscillator and bounded separations. Thus \(U_s=0\) places the brake within \(O(b)\) of \(k\pi\), and \(|v(k\pi;a)|=O(b^{1/8})\). This is the physical velocity observed at fixed \(\psi\). Its analytic germ cannot vanish identically by B. The resulting lower bound \(c\lambda^m\) contradicts the assumption (25) on the logarithms.
4. **Exit scale.** At a first triple the restricted stable defining function on the fixed entry section is analytic with finite order by B. Straighten the stable hypersurface to \(\xi=0\). Invariance gives \(\dot\xi=A\xi\), with \(A\) positive and uniformly separated from zero locally by the unstable eigenvalue. Starting at \(|\xi|\ge c\lambda^m\), the orbit must exit in at most \(C+C'\log(1/\lambda)\). Compactness of the chosen exit subsequence and transversality give bounded extra log time to \(d=10\). For the current restricted hit scale \(\epsilon\to0\) this proves (26). In particular \(b^\sigma\epsilon^{-p}\to0\) for every fixed \(\sigma>0,p>0\).
5. **Following the approach.** With the proposed two bootstraps in (27), \(|R-u^2|\le (2u+u^2/100)u^2/100\). Thus the outer comparison segments have length from the primaries at least \(c u^2\) for some \(c>0\), starting from \(u^2/2\) and allowing \(u^2/10\) in position and the smaller offset and mass errors. On bounded \(s\)-length the \(O(bu^{-4})\) tide gives (27) by the energy and oscillator equations. In particular \(b\epsilon^{-4}=o(\epsilon^2)\). For the weighted error \(D\), write \(\delta Z,\delta V\) for the differences and \(B=b\epsilon^{-4}\). In log time the position part costs \(2D+O(u)|\delta V|+O(Bu^{-2})\). The velocity part costs at most
\[
 D+O(u^{-2})|\delta Z|+O(Bu^{-2})+O(b).
\]
   Indeed \(d\psi/d\tau=O(u)\), the actual clock factor is \(O(u^2)\) and differs by \(O(B)\), and the force derivative is \(O(u^{-6})\). The offset perturbation contributes \(O(u^4u^{-6}B)\). These give an upper derivative bound \(D^+_{\tau}D\le CD+Cb\epsilon^{-6}\), sufficient even with the looser power 10. From the fixed entry \(D=O(b^{1/8})\), Gronwall costs only a fixed power of \(1/\epsilon\). Both bootstraps improve strictly.
6. **Crossing the epoch.** At \(\nu=-\arcsin(\epsilon)/\epsilon\) the scaled outer initial errors tend to zero. In \(Z/\epsilon^2,\epsilon V\) the equations use the common multiplier \(|U|^2/(\omega\epsilon^2)\). The scaled tide estimate on a tube with half the limiting outer separation continues (27), so this multiplier and \(R/\epsilon^2\) converge uniformly to \(\nu^2\). The model minimum distance is positive on any chosen compact test interval by the saddle bounds at zero and nonzero primary separation elsewhere. This closes the tube by continuous dependence, without dividing by an actual vanishing heavy distance.
7. **Contradiction after exit.** There was no earlier restricted brake by reflection. Compact-prefix convergence and then \(|\sin\psi|\) bounded away from zero with (27) exclude a true brake through the chosen test. The many-zeros alternative supplies \(J+1\) persisting dips before any later brake. In the escape alternative the strict scaled energy permits fixed small \(d_0>0\), giving initial vertical gap \(\ge c_1\epsilon^2\) for \(d=d_0\epsilon^2\) and a protected speed \(\ge c_2/\epsilon\). The physical block argument remains valid because \(\sup|P|=O(b\epsilon^{-4})=o(1)\). The summed force in \(s\) is bounded by a constant times
\[
 b\left[(c_1\epsilon^2)^{-2}+
            1/\big((c_1\epsilon^2)(.1c_2/\epsilon)\big)\right]
 =O(b\epsilon^{-4})=o(\epsilon^2).
\]
   This closes the inclination bound even with the shrinking \(d\), and the energy stays near \(-2\) in the original units. Escape or collision contradicts periodicity. The proof uses both budgets.

Finally Erdős–Turán with cutoff \(K=\lfloor D^{1/6}\rfloor\) yields discrepancy
\[
 O\!\left(K^{-1}+D^{-1/4}\sqrt K+D^{-3/4}\right)=O(D^{-1/6}).
\]
On the block \(b\asymp D^{-1}\), so a finite union of circular neighborhoods in (24) contributes \(O(D^{1-\min(\gamma,1/6)})\). Splitting an arc at zero causes no loss. The dyadic sum gives the stated power saving.

## 8. Proposition on survival widths

The domain is one-sided in speed. Choose \(t_f\) early enough and off binary collision so \(Y_f'\) has a strictly positive minimum on \([0,2T]\) by the tail derivative estimate. The slice map \((a,s)\mapsto(-Y_f(a),v(a)+s)\) is injective and its absolute Jacobian is \(Y_f'(a)\). In backward time the radial equation at large distance has increasing force in distance. The excess over the parabolic comparison starts at zero with derivative \(s>0\), hence is at least \(s\) times backward elapsed time. The past exists to infinity with no zero. Periodicity gives \(Y(t_f-T;a)=Y_f(a+T)\) for the parabolic comparison. For the perturbed orbit the distance one period earlier is already larger than \(Y_f(T)\), and increases farther back. This is the essential global injectivity argument. Using \([0,T)\) discards a set of measure zero.

In \((\psi,z,v)\) the extended field \((1,rv,rf)\) has divergence zero, including at regular binary collisions. Its flux on \(\psi=\psi_f\) is \(dz\,dv\) and on \(z=0\) has unsigned density \(r|v|\,d\psi\,dv=|v|\,dt\,dv\). Each specified regular crossing is transverse. If two image states agree modulo the binary period with **signed** velocity, backward uniqueness identifies the trajectories up to a whole-period shift. The unique incoming hit then identifies the data and the crossing index. This proves disjointness also between different indices. Crossing domains are measurable by continuous dependence up to each finite regular crossing, and the local area formula applies on countably many section charts.

For explicit constants take \(c=1/10,\ C=16\). Since \(|(r^{3/2})'|\le3\), over \(cr_0^{3/2}\) the value of \(r^{3/2}\) is at least \(.7 r_0^{3/2}\), so \(r>r_0/2\). Acceleration costs at most \(32c/\sqrt{r_0}\) in velocity, below half the threshold speed. Thus there is no earlier return and at the end
\[
 H_z\ge\big[C^2/8-4/(cC)\big]/r_0>0
\]
outward. The area of return-capable states is at most \(C^2\int_0^T dt/r=\pi C^2\), using the two signs of velocity. Assign data with at least \(j+1\) crossings to their \(j\)-th crossing. Disjointness and nonnegative summation give
\[
 \left(\min_{[0,T]} Y_f'\right)\int_0^T\sum_{j\ge2}w_j(a)\,da\le\pi C^2 .
\]
Almost-everywhere summability and monotonicity now give \(jw_j\to0\) from the tail over \(\lceil j/2\rceil,\ldots,j\). The proof uses the transverse speed variable. It yields no estimate on the measure of the survivor set on \(s=0\) without the extra hypothesis on widths.

## 9. Reproduction and scope of evidence

All checks ran locally in this directory, with no network, external packages or CAPD. I did not change the submitted proof files. The commands below use assertions. The first two proof programs belong to the submission.

```sh
python3 -B branches.py
TMPDIR="$PWD" CLANG_MODULE_CACHE_PATH="$PWD/.review-modules" c++ -std=c++17 -ffp-contract=off -O3 window.cpp -o referee-original
./referee-original > referee-original.log
cmp window.log referee-original.log
python3 -B referee-bounds.py > referee-bounds.log
python3 -B referee-saddles.py > referee-saddles.log
python3 -B referee-flow.py > referee-flow.log
python3 -B referee-flow.py --edges > referee-endpoints.log
python3 -B referee-probe.py > referee-probe.log
```

* `referee-replay.log` records versions, input hashes, branch results, compile and comparison. The local toolchain printed cache/event-stream warnings during version lookup. Compilation, execution and byte comparison succeeded. The submitted code passed 90/90 cells in 215 boxes and 65/65 in 2029 boxes. Its printed maxima of (21) were 201.001 and 182.393.
* `referee-bounds.py` checks margins, large arithmetic examples and small finite enumerations with exact rational and integer comparisons. These checks supplement the uniform arguments. `referee-saddles.py` bounds the two signed velocities separately from `branches.py`.
* `referee-flow.py` is the independent enclosure computation on the six intervals tabulated above. Individual cases can also be run as `python3 -B referee-flow.py 64 0.470 0.47002`. `referee-probe.py` uses ordinary floating point and served only to choose trial intervals and estimate error growth.

## Verdicts

| Result | Verdict |
|---|---|
| **Theorem A** | **Accept under the stated numerical hypotheses.** The transfer through escape, both windows and the odd-\(k\) family survive review. Full coverage relies on `window.cpp`. |
| **Theorem B** | **Accept.** Both local analytic tests and the fixed-epoch or fixed-gap continuation work. The signed branch obstruction is independently verified. |
| **Theorem C** | **Accept with the indexing clarification and the \(n=1\) correction.** The union of the two budget tests, including unlimited time for bounded passages, and the thin-region sampling limit hold. The density-one escape conclusion remains conditional. |
| **Theorem D** | **Accept for simultaneous fixed budgets.** The approach to a triple costs only fixed powers of the inverse exit scale, sufficient for the contradiction. No exponent is made explicit. |
| **Section 8 Proposition** | **Accept.** It gives the integrated and almost-everywhere width statements. Almost-sure escape on the unperturbed curve remains open. |

