# Verdict — GAP in the submitted justification, repairable

**FATAL — none found.** I obtain a **computer-assisted proof of escape for \(m=2\)**. From the exact release the forward classical solution is collision-free for all time. Body 2 (mass 63 before scaling) escapes from the bounded pair (1,3). This proves the new case of the stated nonperiodicity theorem. It uses the independent interval calculation below and a bound on future torque.

**GAP — distinguish the claims.** Subject to the CAPD contracts below, `exchange.cpp` suffices for **collision or escape**. Its last line omits the possibility of a (2,3) collision on the first leg. The program by itself also leaves open a (1,3) collision on or after the second leg. The independent check closes both possibilities. For the older cases, the substantive changes to the bounds, signs and subdivisions work. §5 still compresses a nonlinear time comparison into what reads like a linear one. I give the missing estimates below. The revised logging only partly resolves the earlier reproducibility finding.

**COSMETIC —** Correct the switch comments and label the two squared-distance figures as lower bounds for the *outer* separations on their respective legs. At the logged switch bodies 1 and 3 are still approaching. Neither the precise switching rule nor the direction of that encounter is required by the proof.

## What I verified

### A. Audit of `exchange.cpp`

Line numbers refer to the supplied copy. Primes denote derivatives in physical time \(\theta\), dots derivatives in the current fictitious time \(s\). Write \(M=m_i+m_j\), \(N=M+m_k\), \(R=x_j-x_i=u^2\), \(p=\dot u\), \(r=|u|^2\), \(W=Z'\), and \(\Phi(z)=z/|z|^3\).

* **1–12.** The mass labels and units agree with §1. The logged arguments are `2 20 1e-20 100 .2 125`. The precision argument is 100 bits. The interval endpoints are converted to doubles at line 11. For finite intervals and ordinary sign-preserving conversion, a strict sign test against zero is safe. Underflow to zero can prevent success. Such conversions need not give directed numerical bounds. Keep tests and reported bounds in the multiprecision type where possible.
* **13–16, 20–22.** The real and imaginary parts in line 14 are those of \(R/M\). In the pair frame the positions of \(i,j\) are \(-m_jR/M,m_iR/M\). Hence the displacements to \(k\) are \(a=Z+m_jR/M\), \(c=Z-m_iR/M\). Both the field and the separate distance routine use these signs and masses. The powers in line 16 must mean the real power \(-3/2\) of a positive squared norm. The two mass sums are correct.
* **17–19.** Newton's equations give
  \[
  P=m_k[\Phi(c)-\Phi(a)],\qquad R''=-MR/r^3+P,\qquad
  W'=-(1+m_k/M)[m_i\Phi(a)+m_j\Phi(c)] .
  \]
  With \(d\theta=r\,ds\), \(R'=2pu/r\) and \(2|p|^2-M=er\). Differentiation and work by \(P\) give
  \[
  \dot u=p,\qquad \dot p=(eu+r\bar uP)/2,\qquad
  \dot e=2\Re(pu\bar P),\qquad \dot Z=rW,\qquad \dot W=rW'.
  \]
  In particular the imaginary component uses \(u_xP_y-u_yP_x\), while the work uses the ordinary product \(pu\). All nine components agree. The constraint has zero derivative. The equations extend through \(u=0\) away from the third body, though a first such zero already ends the classical trajectory.
* **23–25.** On leg 2 use \((m_i,m_j,m_k)=(16,65,63)/65\), so \(M=81/65\), \(N=144/65\). The code requires \(Y^2=|Z|^2>0\), \(d=Z\cdot W/Y>0\), and the upper endpoint \(e_+<0\). Taking \(\eta=-9e_+/10\) is allowed. With \(R_*=M/\eta\), \(s_0=Y-R_*\) it checks \(s_0>0\), \(\delta=d^2/2-N/s_0>0\), and the **upper** bound of
  \[
  e+\eta+\frac{m_k\sqrt{2MR_*}}{\sqrt{2\delta}\,s_0^2}
  \]
  strictly below zero. It also requires positive inner distance at the test instant. This is exactly (E) with 2 as escaper. The logged slack is the negative of that upper bound, distinct from \(\delta\). There is no requirement \(Y>2\) in the theorem.
* **26–30.** The map has nine inputs, nine outputs and parameters \((m_i,m_j,m_k,1/M)\). The two tolerances, order, current-time limit and step cap control the search. Since `dd` is a squared distance, the heuristic scales like distance to the power \(3/2\) divided by \(r\). The floor on \(r\) and the scalar rounding of this proposal cause no proof obligation about local truncation provided the solver validates each accepted step.
* **31–34, 36.** A fresh time map requests a single step. Line 31 takes the outer endpoints of the reported curve domain. Line 32 checks both squared distances over that entire domain, then takes the new endpoint set. This needs continuous advancement from the old set and a last-step curve enclosing the full set with its remainder. The width cutoff can only reject. The printed widths, including zero, use converted doubles. On leg 2 only the strict endpoint test returns success. Exhaustion fails.
* **35.** The trigger combines a time past \(s_{\min}\), a small running lower bound, \(u\cdot p>0\), \(r>d_{\rm sw}\), and a comparison intended to give \(r>3|x_1-x_3|\). Here \(dr/ds=2u\cdot p\) concerns **2 and 3**. The comment on line 26 describes a different test. A lower bound falling below \(10^{-5}\) proves neither that the actual minimum is that small nor that it has passed. The scalar factor-nine comparison is also only a selection rule. What matters is a nonsingular state common to the two coordinate systems.
* **37–39.** For the literal integer 2, \(d=65,b=16/65,A=63/65\). Put \(x_3=0,x_2=(1,0),x_1=(0,63/16)\). The opposite lengths are \((16,63,65)/16\). The first state is \((0,1,0,0,-128/65,-63/128,63/16,0,0)\) assuming the vector constructor clears the other entries. This is release from rest. Zero them explicitly for portability. The parser presumes the documented argument count and valid inputs.
* **40–42.** In the old translating frame \(x_2=-R/M,x_3=AR/M,x_1=Z\) with \(M=1+A\). Line 41 reconstructs \(R'=2pu/r\) component by component. Thus
  \[
  q=x_3-x_1=AR/M-Z,\qquad
  Z_{\rm new}=-R/M-(bZ+AR/M)/(1+b).
  \]
  Applying the same linear maps to \((R',W)\) gives the two physical velocities on line 42. The translating frame cancels. No old fictitious velocity may be copied directly.
* **43–45.** Put \(\rho=|q|\). When the converted bounds satisfy \(L(q_x)\ge0\) and \(U(q_x)>0\), take \(a=\sqrt{(\rho+q_x)/2}\), \(c=q_y/(2a)\). When \(U(q_x)<0\), take \(c=\sqrt{(\rho-q_x)/2}\), \(a=q_y/(2c)\). In either case \(a^2-c^2=q_x,2ac=q_y\) by \(\rho^2=q_x^2+q_y^2\). One root on the whole box suffices. Ambiguity can cause a safe failure, even at a purely imaginary argument. Require positive interval lower bounds on \(r,\rho\) and the selected divisor before dividing. The physical distances and the independent window check below give ample separation here. Line 44 is \(p_{\rm new}=q'\overline{(a+ic)}/2\). Line 45 uses \(|q'|^2/2-(1+b)/\rho\) and fills all remaining coordinates. The other lift negates both \(u,p\) with no physical effect.
* **46–47.** The masses are permuted correctly. The distance minimum and local clock restart, the step counter is cumulative, and failures do not count as passes. The supplied record gives 6,714 steps followed by 108. A precise success message would be “(2,3) collision before the switch, or (1,3) collision thereafter, or body 2 escapes.” For the family theorem any of these suffices.

### B. Independent proof for the exact release

I extended `independent_validate.cpp` in a separate file, [verify_m2.cpp](verify_m2.cpp). It imports no CAPD code, trajectory, endpoint or enclosure. I use the short side, hypotenuse mass and \(G\) as units, each equal to 1. Both runs start at the rational release. One switches earlier and takes an ordinary interval box at the change. The other uses the printed times to guide the mesh and keeps correlations through the change. They share the integrator. The following bounds are rounded conservatively from [m2_check.txt](m2_check.txt).

| Run and active pair | Steps | Physical time at end | Lower bound on active distance | Lower bound on both outer distances squared |
|---|---:|---:|---:|---:|
| Earlier, (2,3) | 1,066 | [65.6887545, 65.6887546] | \(1.87\times 10^{-10}\) | 0.001088 |
| Earlier, (1,3) | 205 | [66.7038590, 66.7038594] | 0.0000286 | 0.04201 |
| Near log, (2,3) | 1,185 | [65.6980467, 65.6980468] | \(1.87\times 10^{-10}\) | \(9.9987\times 10^{-6}\) |
| Near log, (1,3) | 285 | [66.7069013, 66.7069015] | 0.0000433 | 0.06431 |

Every bound covers whole steps, including endpoints. On the first leg the maximum of \(|x_1-\mathrm{cm}(2,3)|\) is between 11.6584 and 11.6590, using endpoint lower bounds and whole-step upper bounds. Both ends of the leg are far below this, confirming the turn quoted in §6a.

At the second run's switch \(s\simeq141.9634301\), I get \(9.9991\times 10^{-6}<|q|^2<9.9994\times 10^{-6}\), \(r_{23}>0.2553\), \(u\cdot p>0.6468\). A separate two-sided enclosure in the **old** coordinates covers all \(141.96342\le s\le141.96344\), including the rounding uncertainty of the printed switch time. It gives \(q_x>0.000137\) and \(q\cdot q'<-0.0644\). Thus the first root formula applies and the distance is decreasing. “During the approach” is more accurate than “after the close pass.”

At step 179 after this switch, local \(s\simeq4.212890625\), physical \(66.0546946<\theta<66.0546948\), I tested the same \(\eta=-0.9e_+\) prescription. I obtain
\[
 1.2422975<Y<1.2422977,\quad 2.21776<Y'<2.21778,\quad
 -7.3822894<e<-7.3822890,\quad s_0>1.05473,
\]
\[
 \delta>0.35883,\qquad \text{slack in (E)}>0.03508 .
\]
This confirms the precision claimed in §6a. The rounded CAPD times do not identify the same exact endpoints. In particular my slack need not equal its last printed digits.

#### Excluding future collisions

I continued each run to \(Y>2.5\) and used \(\eta=6\), so \(R_*=27/130\). Both runs certify \(Y'>0\), \(s_0>2.29\), \(\delta>0.59\), \(v=\sqrt{2\delta}>1.09\) and slack in (E) above 1.26.

For completeness, \(\|D\Phi(z)\|=2/|z|^3\). The segment between the outer displacements stays at least \(Y-r\) from zero. Thus \(|P|\le 2m_k r/(Y-r)^3\) and \(|Z''|\le N/(Y-r)^2\). While \(e<-\eta\), \(r<R_*\) and \(r|R'|<\sqrt{2MR_*}\). Radial projection makes \(Y'^2/2-N/(Y-R_*)\) nondecreasing while outgoing. Hence \(Y'\ge v\), and integrating \(|e'|\le |R'||P|\) with \(Y-r\ge s_0+v(\theta-\theta_0)\) gives the increment in (E). Strict slack closes the bootstrap up to any first singularity.

Now use the specific inner angular momentum \(\ell=R\times R'=2\Im(\bar u p)\). The central force has zero torque. Up to any such time,
\[
 |\ell'|\le r|P|\le\frac{2m_k R_*^2}{(s_0+v(\theta-\theta_0))^3},
 \qquad |\ell-\ell_0|\le\frac{m_k R_*^2}{v s_0^2}.
\]
Both endpoints give \(\ell_0<-0.018\) and the last bound is **below 0.008**. Consequently \(|\ell|>0.010\). Since \(\ell^2\le r^2|R'|^2<2Mr\), we have \(r>0.010^2/(2M)>0.00004\) thereafter. The outer separations also stay positive. Accelerations are bounded on every finite future interval, so the classical solution continues globally. The bounded binary separates from body 2 at least linearly. In the barycentric frame body 2 has position \((M/N)Z\) and escapes. This additional torque argument is not part of the submitted program.

#### Why the integration validates the trajectory

* `verify_m2.cpp:17–87,370–389` uses strict IEEE binary64 with upward rounding, sign reversal for lower endpoints and gradual underflow. A lower bound on \(\sqrt{x}\) is \(x/\operatorname{sqrt}_{\rm up}(x)\) rounded down. Positive denominators are required. The program exercises rounding, square root and subnormals at startup and monitors rounding mode, invalid operations, division by zero and overflow. Masses are interval constants on each leg. Coordinate 9 now integrates \(\dot\theta=r\).
* **91–131, 190–222.** For the current box \(X\) and proposed positive step \(h\), the check \(X+[0,h]f(T)\subset\operatorname{int}T\) ensures existence and containment by first exit. Both outer squared norms must have positive lower bounds throughout \(T\). Summing the squared distances of the two component intervals of \(u\) from zero bounds the active distance below. An inconclusive trial is shortened. The auxiliary switch window uses the same inclusion in both time directions.
* Coefficients are derivatives divided by factorials. Products use convolution. For a squared separation \(d\) and \(w=d^{-3/2}\), \(d\dot w=-3\dot d\,w/2\) gives \(w_k=-\sum_{i=1}^k(k+i/2)d_iw_{k-i}/(kd_0)\). Field coefficients are divided by \(k+1\). The degree-19 endpoint polynomial has interval remainder \(h^{20}\) times the order-20 coefficient evaluated over \(T\). The tolerance only selects steps.
* **132–189, 231–272.** Write the set as \(m+\sum_j g_j[-1,1]\). Evaluate the polynomial at the center and its Jacobian \(J\) by interval differentiation on \(X\), at fixed but arbitrary enclosed masses. The mean-value formula allows a point matrix \(L\) from \(J\). Keep \(Lg_j\) and add axis errors covering \((J-L)(X-m)\), the center and remainder errors and every interval dot product's deviation from its stored point. All columns are retained. For the close switch the same argument applies to the smooth change of coordinates, with no Taylor remainder. I used a frame relative to body 3, so \(X_2=-R\), \(q=-Z-AX_2/(1+A)\), \(Z_{\rm new}=X_2+bq/(1+b)\), with the same relations for velocities.
* **274–369.** The two runs check the physical inequalities using interval endpoints. The second includes explicit comparisons against the rounded claims of §6a. The log is diagnostic. The proof uses the internal comparisons.

To reproduce from this directory, run `python3 -B run_m2.py`. The [runner](run_m2.py) records source and executable hashes, compiler version and commands, and uses local temporary storage. It allows 60 seconds for compilation and 480 seconds for the single-threaded executable. I used Apple clang 21.0.0 on arm64 with `-std=c++17 -ffp-model=strict -ffp-contract=off -O3`. A second build replacing `-O3` with `-O1 -fno-vectorize -fno-slp-vectorize` produced identical checker output. Binary64 sufficed with these enclosures.

### C. Repairs for the older cases

| Earlier finding | Result in the supplied revision |
|---|---|
| Uniform logarithmic bound | Resolved on the theorem's domain. One stale comment remains. |
| Shrinking integration interval and §5 constants | The new sum is valid. The text still needs the time and error estimates below, or an explicit reference to those derivations in the earlier review. |
| Sign of the lift | Resolved by §5, lines 112–113. |
| Joins, radii, side conditions, execution record | The mathematical changes work. The CAPD execution record remains partial. |

**§4 and `tail.cpp:8–39`.** With \(x\le1/676\) up to outward rounding, \(t=x^2/4<5.5\times 10^{-7}\). The revised derivative
\[
 \frac{d}{db}\{b\log(1/\kappa)\}
 =\log(1/\kappa)-\frac{1+t+2t^2}{(1-t)^2}
\]
is positive for \(\kappa<0.024\) here. The product tends to zero at the infinite end. Since \(B\ge b(x_0)\) and the endpoint log is positive, the upper endpoint in line 14 is sufficient even before the 1.001 inflation. Other factors are evaluated over the whole interval, with zero included for infinite ranges. The old claim for all \(\kappa<1/e\) in line 12 is still false near that cutoff. Line 39 checks the tighter restriction for the relevant \(m_1\ge26\), as well as \(\mathrm{be}\le\mathrm{al}\), \(3T^2\le1\le\rho^2\), and \(q<0.1\). The successful iteration exits before changing its trial values. This review concerns the stated inputs with \(K=16\).

**§5 and lines 43–51.** With \(\tau=(K/Y)^2\), each required integral is
\[
 \frac12\int_{(\kappa/0.9)^2}^1 h(\kappa/\sqrt\tau)\,d\tau .
\]
The Bernstein coefficients of \(p\) increase and are positive, so both choices of \(h\) increase. Extend to zero with argument capped at 0.9. This adds a nonnegative integral and gives a pointwise increasing majorant in \(\kappa\). The code keeps all 4,000 cells, uses the cap on the first and an upper argument from the lower left endpoint on the rest, with the factor \(1/2\). This resolves the cutoff issue without differentiating a moving integral.

**Remaining exposition in §5, lines 95–103 of the note.** The code at `tail.cpp:52–63,74` includes important factors omitted in the prose. Here are checks sufficient to connect them. Write \(V=\sqrt{2N}\), \(D=Y^{-3}-Y_0^{-3}\), \(B_1=Y'Y^{-4}\), \(\mu^2=1+(\mathrm{be}+\mathrm{ex})/K^2\). Denote the transverse work by \(H_t\). The §3 torque bound and integration of \(N|L|\mathrm{ga}/Y^5\) give
\[
 \frac{|H_t|}{N}+\frac{L^2}{2NY^2}
 \le (4/3+16/9)(\mathrm{ga}\lambda)^2 g^2/Y^4
 \le \mathrm{ex}\,g^2/Y^2 .
\]
Thus one copy of `extra` suffices for both terms in the time bound. The separate subtraction for speed squared is conservative. Radial acceleration and \(|Y'|\le\mu v_0\) give \(|B_1'|\le N\nu Y^{-6}\) with
\[
 \nu=1+\mathrm{al}/K^2+(32/9)N(\mathrm{ga}\lambda)^2/K^2+8\mu^2 .
\]
In \(r^3=(5/8)r+\dot G_1+\xi\), \(|\xi|\le(3\rho^2+5/8)(2E+E^2)\). For the corresponding error use
\[
 \int |B_1|\,ds\le\mu(2\lambda D/3+cc\,v_0Y^{-4}),
\]
by §4 applied to the increasing envelope \(v_0Y^{-4}\). Integration by parts adds \(G_1B_1\) at the endpoint and subtracts the integral of \(G_1B_1'\). These estimates give the three oscillatory terms of line 62, using \(D\le K^{-3}\) in the radius.

For \(D_v=H-H_0-L^2/(2Y^2)\), the exact inverse-speed comparison is
\[
 |Y'|^{-1}-v_0^{-1}=-D_v\chi/v_0^3,\qquad
 1-2(\mathrm{be}+\mathrm{ex})/K^2\le\mu^{-3}\le\chi\le\lambda^3 .
\]
This follows from the derivative of \(z^{-1/2}\) between the two squared speeds. When \(D_v\ge0\), \(\chi\le1\), explaining the asymmetric top interval in line 58. Thus the printed elementary mean integral needs the interval multiplier for \(\chi\) on the main part. If \(B_I=\int_I(Y^{-2}+Y^{-1}/Y_0+Y_0^{-2})\,dY/g\), then \(\int_I D\,dY/v_0^3=B_I/(2NV)\). With \(I_6(Y)=\int_Y^{Y_0} z^{-6}\,dz/v_0(z)\) and \(J_a,J_b\) the two integrals bounded by the sums, the main-part integrals of \(Y^{-4}/v_0^2\) and \(I_6/v_0^3\) are \(J_a/(2NK^2)\) and \(2J_b/((2N)^2K^2)\). Together with \(\int_K^{Y_0}Y^{-2}dY/g=2g(K)\) these account for lines 55–58. The earlier review gives the longer derivation. I find no error in these implemented factors.

**Lift and joins, lines 79–112.** Adding a whole turn of \(S\) negates both nominal lifted components. The errors can be negated as well. The field is equivariant and every physical output is invariant. The directed inverse-bracket tests and one representative therefore suffice. The stored `xe` and `ed` arrays share boundaries and include both endpoints. The fitted mass slopes need only be finite and restored with the same mass generator. For phase displacement \(d=(S-s_m)/2\), line 97 gives \(|d|\le s_r/4\) with outward differences and padding. Scaling by powers of two is exact here. Line 100 bounds the second-order error by \((s_r/4)^2/2\), and line 105 adds the error radii outward. These changes remove the earlier need to argue from spare width.

**Records and diagnostics.** The usage comment and `least_delta` label are improved. Line 6 records arguments and `DS`. The CAPD identifier in both programs is a literal string. It cannot authenticate the linked library or compiler settings. The tail vectors at lines 99–111 still rely on zero initialization and the doubleton constructor enclosing interval coefficients. Tail output still lacks the minimum slack in (E). Round numerical lower bounds down for publication. The table's joins are consistent with the previous coverage check, in particular the next eligible integers after 63, 66 and 69 are 71, 74 and 77. The new case fills the earlier omission of 2.

## What I did not verify

* CAPD was unavailable. I did not compile either submitted program, verify the library implementation, or authenticate the logged binaries. The source conclusions assume finite outward interval arithmetic, correct real powers and elementary functions, zero-filled vectors, valid interval parameters and set constructors, and true whole-step solution curves. Explicit positivity checks before the change of pair, explicit zeros and a build manifest would make this easier to audit.
* The revised tail logs, `single.cpp`, coverage and spot-check scripts, independent bounds and sweep files are absent here. I did not rerun the older family verification or confirm the §7 claim that all repaired jobs were rerun. The present check of those repairs is by analysis and source inspection.
* The new proof is computer-assisted under the stated compiler and arithmetic assumptions. I did not formally verify the hardware or compiler. The two runs use the same equations and interval engine. I do not claim exact minima from interval lower bounds, identical endpoints to the CAPD run, or collision-free escape for the other integers.
