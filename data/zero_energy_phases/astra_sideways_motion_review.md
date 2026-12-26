# Adversarial review of *Sideways motion, long flights and a planar obstruction at triple collision*

**I recommend accepting the stated results with a local correction in §9.1.** I find no proof of unrestricted one-passage nonperiodicity here. The author explicitly leaves it open. I do find substantial evidence that the singular alternative matters, including independent interval proofs and a finite-mass sign change between clock cycles 22,371 and 22,372.

I use the numbering in [SUBMISSION.md](SUBMISSION.md), [P](astra_escape_intervals.md) and [A](astra_parabolic_arrivals.md). I checked which inputs depend on the qualifications in [R2](astra_second_referee.md) and [RA](astra_parabolic_arrivals_review.md). The review uses the supplied texts, local programs and standard ODE, hyperbolic dynamics and discrepancy results. All computations were local. I distinguish interval certificates from the high-precision experiments below.

## Findings by severity

* **FATAL** — none found. In particular I could not turn a near-binary encounter, a second singular encounter, or a high turn with small unscaled velocity into a missing case in the necessary list.
* **REPAIRABLE** — §9.1, line 403, has the wrong monotonicity for \(v\). With \(y=-z\), \(v=-y'\). Both \(y_a\) and \(y'_a\) are positive on the relevant incoming tail. Thus **all four** of \(z,v,\rho,L\) are nonincreasing in \(\alpha\). Replace the parenthesis and specify that the positive first variations in the next sentence refer to \(y,y'\). Convexity of \(v\) is correct. Neither the two-sided hull nor the convex secants in the programs require the erroneous direction. The independent checks below use the corrected statement.
* **MINOR** — §10, line 442, should say *nonnegative* off-diagonal entries on a leg, strictly positive off the binary epochs. \(K=0\) there. The strict integral comparisons are unaffected.
* **MINOR** — lines 7, 14 and 450 refer to a note, searches and scratch files absent here. I can check the mathematics as restated, including exclusion of .0067, but cannot audit those attributions. Also the extra decimal precision reported for some inequalities comes from inspecting the logs. For instance the scalar sum has an assertion at .075 and the reported lower bound .07723 follows from the printed **integer**. The sign programs assert signs and print the ranges. I give separate checks below.
* **MINOR** — I would explicitly state the analyticity argument for strict model minima across regularized binaries and the scope of the third test. I supply the details below. A reading that promises a complete description of the later physical trajectory would be too strong.

## 1. Full equations and the long flights

### Normalization and order of the errors

With the heavy centre as origin for the relative coordinates, the heavy positions are \(-R/M,AR/M\). Their two contributions to the light acceleration have weights \(A,1\). The heavy centre accelerates oppositely with factor \(b/M\), giving the factor \(N/M\) in \(Z''\). The Jacobi reduced masses are \(A/M,Mb/N\), whose ratio in the order outer over inner is \(\kappa\). This gives the sign and factor of (1). Directly taking \(Z\times Z''\) gives \(NA/M^2\) times the indicated difference. In particular \(\kappa\sim 2b\). Differentiating \(R'=2U_s/\bar U\) and using \(2|U_s|^2=M+e|U|^2\) gives the regularized forcing \(|U|^2\bar U P_b/2\). The work term is \(P_b\cdot (U^2)_s\). I get no singular quotient in these equations.

The reference monopole fall uses \(N\) and the binary frequency uses \(M\). Indeed \(\sqrt{M/2}\,t_m=FT\). Keeping the exact \(F\) is essential, since the relative \(O(b)\) frequency or time error from neglecting the outer mass could cost \(O(b^{-1/2})\) cycles. No derivative with respect to \(b\) of a reduced phase is needed.

Here is my check of what can accumulate on this fall. Write \(g^2=1/Y-1/Y_0\). P (13)–(15) give \(|H|\lesssim bg/Y\), so integration of \(|H|/Y^2\) costs \(O(b/Y^2)\) even near release. At equal heavy masses, vertical \(Z\) and real \(U\), the imaginary difference of fields is zero. For a change of light direction, differentiate the *difference* of fields. Its \(Z\) derivative is \(O(Y^{-4})\) and a unit angle moves \(Z\) by \(Y\). The binary variation costs \(O(Y^{-3}|\Im U|)\), and the mass asymmetry costs \(O(b^2Y^{-3})\), before multiplying by \(b\). For \(W=\Im U\), use
\[
 D_W^2=W_s^2-eW^2/2,\qquad
 (D_W)_s\lesssim (|e_s|+bY^{-3})D_W+bY^{-3}(|\beta|+b^2).
\]
The weighted time estimate in P (14) makes the integral of \(Y^{-3}\) bounded. This proves (2), including \(W_s\). It gives no uniform small argument for \(U^2\) at a near-collision.

On fixed regular intervals the scaled variables \((\Re Z/b,\Re V/b,W/b^2,W_s/b^2)\) have bounded growth by the differential inequalities of §1. At equal heavy masses the horizontal light acceleration vanishes for *all* real binary separations and vertical heights. Variations of the radial solution, clock multiplier and \(N/M\) therefore contribute no independent source. The \(xx\) entry of the summed field derivative is \(-2q^{-3/2}+6(r/2)^2q^{-5/2}\). Subtracting \(x z''\) from \(z x''\) gives (3). At \(z<0\) I get \(L=H/b\) in the limit, and at \(z>0\) I get \(L=-H/b\). The incoming direction is \(\arctan(b/M)\), so the initial column has weight \(1/2\). The torque bound makes the second datum zero. Both \(y^{-2}\) and \(K=O(y^{-3})\) are integrable against \(dt\sim\sqrt y\,dy/2\) there. This proves uniqueness of the incoming end solution. Specifying only its leading tilt would be insufficient.

### Testing a flight of unbounded duration

For \(e\in(-3,-1)\) the constraint bounds the inner variables. With \(|H|\le1\) the radial force is \(-N/Y^2+O(Y^{-4}+H^2/Y^3)\). The upper bound \(-1/Y^2\) implies at most two monotone pieces. On a truncated piece with largest height \(B\), integrate the inequality for \(d(Y'^2)/dY\) using the nonnegative endpoint square. Inserting the resulting lower speed bound into the integral of \(Y^{-p}\) gives at most
\[
 \sqrt2\int_0^{\sqrt{1/D-1/B}}(u^2+1/B)^{p-2}\,du .
\]
This works for either direction and includes a stationary endpoint. For the \(s\) integral use full \(2\pi\) blocks. Integrating \((\Re\bar U U_s)_s\) as in P §6.3 gives a fixed lower bound on physical duration per block, since \(|P_b|\lesssim bD^{-3}\). Compare monotone weights with the adjacent block in the direction of larger weight, paying at most a constant times \(D^{-3}\) at each end. This avoids dividing by the small time multiplier.

Let \(B_1,B_2,B_3\) be the suprema of \(|\beta|/b,|H|/b,D_W/b^2\). Their increments or bounds above their entry values are respectively controlled by
\[
 C D^{-1/2}B_2,\quad C D^{-3/2}(B_1+b B_3+b),\quad
 C D^{-3/2}(B_1+bB_3+b).
\]
Here the bound for \(B_3\) controls the oscillator norm without controlling accumulated phase. The same estimates up to every stopping time close the bootstrap starting at one fixed sufficiently large section. This also justifies uniform constants as the matching height increases. The inner energy change is \(O(bD^{-3/2})\). A returning maximum tends to infinity by finite continuation of the outgoing parabolic solution. Integrating from it gives the incoming parabolic law in §2. Extract the reentry oscillator phase independently. In particular the same vertical side survives, so there is no sign change in transferring \(L\) across the high flight. The endpoint map converges to the identity on \((\rho,L)\) as the matching height tends to infinity.

At a true high brake \(H=0\). Thus the test there is \(L_\infty=0\). Integrating (4) with P (6) gives \(L-L_\infty=O(y^{-3/2})\) and \(\rho-\tau=\mp L_\infty/\sqrt y+O(y^{-2})\). At a finite scalar top \(yx'=L\). Merely finding \(x'\to0\) would discard exactly the obstruction of interest. The proof applies successively for fixed finitely many regular returns. It gives no uniform estimate for arbitrarily many low or singular returns.

## 2. Scattering, regular brakes and the numerical proofs

### Analytic checks

The Jacobian from \((x,x')\) to \((\rho,L)\) is triangular with diagonal \(1/y,y\), including on the negative side. The Cartesian fundamental matrix is continuous at a regular zero and has unit determinant. In the anomaly clock its trace is still zero. Reversal of the connection changes the sign of the velocity coordinate at the centre and of \(L\) at an end. Hence \(D C^{-1}D C\) has the entries given in §3. The off-diagonal signs and unit determinant imply a clockwise rotation after positive diagonal scaling. Equation (5) follows by taking the powers. I get
\[
 0<\tfrac12-\theta/\pi<.002259<1/442 .
\]
This excludes denominators through 221. No irrationality follows. Successive powers apply to individual one-crossing connections separated by diverging flights. A finite-height multicrossing block need not have this matrix.

A §1 supplies the time-zero connection, including transversality. A §5.1 parametrizes the first crossing on its open gap with just one missing phase. Its argument uses the countability result of P and regular immersion. For the symmetric finite word, A (4.1) with \(v_0=u_{2j-1}=0\) leaves exactly the pairs of unknowns solved by the contraction. Time reversal swaps the endpoint graphs and preserves the oriented word after reversal for even crossing count. The even middle gap puts the symmetry time at a binary apocentre. This constructs the claimed restricted examples. A §2 applies to long neighboring flights locally, which is all that is needed here.

For a late positive launch scale by \(q_0,q_0^{3/2}\). In the two directions the initial derivatives of \(U\) are \(\mp\sqrt{1-q_0}\), with \(U'^2+q_0 U^2=1\). A forward negative \(U'\) through the turn excludes the next apocentre even if \(U\) has already passed through zero. A backward trial satisfying \(yv^2>4\) and \(v>0\) escapes strictly. By the increasing-ratio Wronskian argument the true parabolic speed is smaller. At the trial forward turn the slower trajectory cannot still be rising on its first positive leg. The scaled \(q_0=0\) comparison is a regular limiting calculation.

For earlier launches the two edge shots and the regular cover through \(T\) suffice. For each required time, split the parameter interval by whether the first zero occurred strictly earlier or the solution remained strictly negative through the time. Both sets are open. A boundary point must realize that time as its first zero. This argument survives any extra later zeros. The unique parabolic past fixes the speed.

I rederived the infinite-remainder bound. Use \(R=z>2\), \(a=R/B\) and \(u=\sqrt{1/z-1/B}\). With \(K\le1.5/z^3\), the total possible increase of \(L\) up to its first zero is bounded by
\[
 \max(0,x/R)\frac{3(1+1/(4R^2))^{3/4}}{2R^{3/2}}
       \sqrt{1-a}\,[a+(1-a)/3].
\]
The bracketed product with the square root has maximum \(\sqrt2/3\) at \(a=1/2\). The coefficient is below .74001 even at \(R=2\). Thus .76 has ample slack. While \(L<0\), \(\rho\) cannot increase. Strict negativity in (6) leaves a fixed negative margin even at infinity. This also deals with a brake right on the section. Negative \(v\) or negative \(z\) at a tested positive apocentre rules out that or a later brake on the specified first ascending leg. All prior candidate apocentres must already have passed a velocity test.

### Audit of the submitted programs

I read the source including the included translation units and ran the supplied scripts on copies in [audit/](audit/). All six logs matched byte for byte ([comparison](audit/match.log)). Assertions must remain enabled, since some integrations occur inside assertions.

* **scalar.py, lines 4–39 and 41–62.** The \(10^{18}\) scale makes \(h^2/S\) exact in the upper recursion. The \(\ell\) truncation, two floors, sign reversal and final subtraction enclose the desired quantities. On the minus branch line 23 includes the second minimum at \(\sqrt3\), including step 17320 that failed in RA. Line 25 includes the maximum at \(\sqrt3/2\). The positive-root upper rounding in the sum is safe because \(y/(y^2+1/4)^{5/2}\) decreases there. The tent uses the lesser endpoint including the zero final weight. The integer gives .077231085259545300 as a lower bound. The fourth-power tests match A's height and tail inequalities. The two saddle velocity ranges also agree with RA's correction.
* **proof.cpp, lines 9–48.** Under the stated IEEE assumptions the relative padding \(2^{-51}\) covers the original endpoint rounding and the addition of the pad. Its absolute term dominates underflow. Multiplication uses all corners, square clips at zero, and denominators and roots are guarded. The folded trigonometric recurrence uses \(2\psi\) with derivative \(-\sin(2\psi)\) for \(r\). I checked the two \(\pi\) endpoints by Machin's identity and the series errors in [constants.py](constants.py).
* **proof.cpp, lines 49–124.** Equating coefficients in \(ag'=ka'g\) gives the displayed power recurrence. The factors in the axial and Cartesian accelerations include \(r\), with \(r^3\) in the quadrupole term. In incoming mode the second pair has coefficients \(r/z^2\) and \(1.5 r^3 z^2/q^{5/2}\). The separate trials for position then for the linear variable are valid by triangular dependence. The field over the tube times the nonnegative physical time bound encloses the velocities. The integrated strict tests prevent first exit. The final coefficient uses order 13 on the tube, while the polynomial ends at 12. A failed plain step leaves the initial state intact.
* **proof.cpp, lines 125–148.** Cubing the proposed bracket removes dependence on the library power approximation. The \(z,v\) boxes use P (20) only at apocentre for the velocity. For the sideways columns, two integrations bound \(\rho\) by 1.01 and the error relative to \(P_0\) by \(.14w^{-2}\). The coefficient in the integrand error is at most \(1.5[(3\cdot.079+5/8)1.01+.14]<1.6\). Integrating the oscillatory part by parts with \(G_1\) costs at most \((9/16)w^{-3}\). The reciprocal-square remainder costs at most \((.028+3\cdot.079^2)w^{-6}\). In particular the second column correction for \(\rho\) is \((15/64-10/64)/5=1/64\). Both error radii follow. The secant proof extends to the preceding node \(-21/256\), since \(w>2.65\) at \(-T\) even there. The second derivative of \(y^2/(y^2+d)^{5/2}\) has numerator \(12y^4-21dy^2+2d^2\) over \((y^2+d)^{9/2}\). This gives the needed decreasing convex composition and Picard argument together with P §6.1.
* **center.cpp.** The gradient differentiates the degree-12 polynomial. The coupling in the velocity rows is \(xz(6q^{-5/2}-7.5r^2q^{-7/2})\) before the anomaly multiplier. The code uses columns, with the first two acting also on the last two coordinates. The upper-right block vanishes identically. In the inverse frame the denominator is the interval squared length of the stored column. The hypot choice only proposes axes. Recentring, the uncertainty of the common slope and the order-13 remainder are included. The retry loop restores the saved set even if a frame update failed halfway through.
* **late.cpp.** The series for the sine divided by frequency is regular at zero. The bound for its omitted term uses \(6.25(5.07)^{50}/51!\), also well below \(10^{-19}\). The two tubes use \(|U'|,|U''|\le1\). Forward, any step allowing zero velocity must stay at positive height. Backward, velocity must stay positive on every step through strict escape. The recursion covers both closed endpoints.
* **one.cpp and matrix.cpp.** The secants are per mesh cell. With \(Y=-z\) and increments \(Z,W\) of \(z,L\), the coefficient of the reciprocal remainder times the squared common parameter \(t^2\) is \((W+LZ/Y)Z/[Y(Y-Zt)]\), as enclosed in line 38. The apocentre tests have the required order, and unsuccessful enclosures force subdivision. The 434 leaves exhaust the original closed interval. In the matrix computation the trial corrections merely propose edges. Positive velocities and opposite signs validate the bracket, and the two hull integrations cover the common root. The determinant used in forming the matrix is exact by the analytic argument.
* **signs.cpp.** The number of sign runs of tubes that can contain a zero is an upper bound, since actual simple crossings alternate. A duplicated endpoint zero cannot increase the required count. The final sign supplies parity. Zero crossings are impossible at a negative-height brake since the incoming positive velocity would have increased throughout. This last qualification is needed for the two-crossing example.
* **bridge.cpp.** Lines 8–44 use total degree in the power recurrence. The current quadratic convolution omits both degree-zero factors, then the two missing linear terms enter through the Hessian divisors and the update of the field series. Lines 46–90 swap the corresponding error entries with the initial frame columns and use the full transpose residual, including every old generator. The symmetric interval sum bounds the absolute row sums of the Gram defect. The Neumann correction with \(d/(1-d)\) is valid. Lines 91–152 use the correct pole Hessians, including the mixed entry, with \(\eta^2\) multiplying both equations on the central arc. Lines 153–227 have strict tube containment on the final iteration, transverse increases on all ambiguous sign steps, exact dyadic advancement, and the two velocity shears with coefficient \(-2\). Once a positive box occurs, the possible later ambiguous boxes can only increase the radial product. I found no skipped subinterval or unchecked transition at \(\eta=0\).

### Independent interval calculations

[validate.hpp](validate.hpp), [restricted.cpp](restricted.cpp) and [connection.cpp](connection.cpp) share no source with the submission. They implement the same mathematical models and use the proved tail bounds. My endpoint operations step to the adjacent binary64 number by representation, with a separate signed-zero case. I assume binary64 with the usual bit layout, correctly rounded elementary operations, gradual underflow and the supplied build flags. I use degree 16 plus the degree-17 coefficient on a strictly containing Picard box. The inverse-cube series comes from squaring a square root series and inverting a product. For the compact parts I differentiate the polynomial by interval forward automatic differentiation.

Specifically a set is a centre plus independent signed multiples in \([-1,1]\) of a growing list of vectors. For each vector \(g_i\) enclose \([DP]g_i\) on the whole input hull, retain its midpoint as a new vector, and accumulate the coordinate radii of the residuals. Adjoin four new coordinate vectors for these radii, polynomial evaluation uncertainty and truncation error combined. The mean value theorem gives inclusion. This avoids any frame inversion and preserves the old correlations. On the long incoming tail and the short one-sided launch trials I use direct interval steps. In the regular cover I use just monotone endpoint hulls at \(-T\), with fresh tail solves on subdivision. There is no secant or within-cell slope implementation. The trigonometric bounds use the folded single anomaly for \(U\), or polynomials in \(q_0 t^2\) for the late comparison. See [elementary margins](constants.log).

* [Scattering](scatter.log) uses \(m=512\). At \(\alpha=-.07390964,-.07390912\) the final \(z\) bounds have lower endpoint above \(4.7\cdot10^{-7}\) and upper endpoint below \(-3.9\cdot10^{-7}\), respectively. The interval enclosing the root gives
  \[
  \begin{split}
  .00694160 &<\mathcal M_{11}=\mathcal M_{22}<.00698980,\\
  2.2433527 &<\mathcal M_{12}<2.2434435,\\
  -.4457433 &<\mathcal M_{21}<-.4457182 .
  \end{split}
  \]
  The independently multiplied determinant interval for \(C\) contains 1. The last column of the log's matrix line is that determinant.
* [Late trials](trial.log) use the same binary64 2.67, step \(1/64\), and the full closed range \(0\le q_0\le21/32\). I get 106 forward cells and 6 backward cells. [Earlier launches](cover.log) use \(m=80\), the original parameter endpoints and anomaly \(824\pi/4096\) for the right test. I allowed four apocentres and increased .76 to .77, making the tail test harder. The 195 leaves terminate by sign in \(40,64,22,3\) cases and by the tail estimate in \(64,2,0,0\) cases, respectively. The largest certified upper bound at a tail stop was below \(-.00126\) with doubled initial data. No unresolved subset remains.
* [Signs](examples.log) independently enclose physical \(x'\) on the three brackets by \([.2135,.2291]\), \([-.02105,-.00421]\) and \([86.02,102.01]\) with opposite axial velocity signs at the two ends of each bracket. This confirms the claimed obstruction to a universal sign.

## 3. Does the transfer miss a degeneration?

### From release to the first shrinking encounter

The second-rest formulation is legitimate by autonomy, reversal and uniqueness on a classical orbit. Convergence on regularized windows includes the velocities used to recognize a brake. In particular \(U_s=0\) is impossible in the limit at a binary epoch, and \(z=z'=0\) away from one would give the identically zero scalar solution. A regular light-primary collision on the axis would need \(z=r=0\). Thus a light-primary near-collision cannot first invalidate the regular argument on a compact segment separated from restricted triples.

Simple zeros in any fixed prefix give disjoint three-point dips, and the true squared barycentric radius is analytic and nonconstant. Hence infinitely many zeros on the limiting future exceed the budget already on a finite prefix. A final monotone scalar leg has the alternatives in P §2. Strict escape transfers by taking one sufficiently late regular section and using P §6.3. A parabolic departure needs the treatment in §2, including a possible brake at its top. A new complete parabolic block uses at least one crossing by inward acceleration. This prevents an infinite sequence of uncounted high returns. All these reductions can be made after extracting whether the candidate stops in each compact window or survives it.

In (7), \(R\times R'=u a_t\) and \(H=u p\times w\). Multiplying the energy equation by \(2u^2\) gives exactly the stated radial sheet. Differentiation in the rotating frame gives the two terms \(-i a_t p,-i a_t w\). At \(u=b=0\), \(a_r=2s\) and \(\dot p=w-2sp\), hence (8). The Hessian at the equilateral point is diagonal with entries \(3/2,9/2\). There are **two** growing modes on approach, and only the axial one grows faster than \(u^{-2}\).

At a first limiting triple, entry can be made at any sufficiently small fixed \(u_0>0\). On approach \(a_r\) is bounded away from zero. Permanent residence implies a finite physical collision time since the remaining time is \(O(u^3)\). There is no brake inside. Exit times diverge by finite dependence, and the limit at exit belongs to the local unstable manifold by taking its backward orbit in a small isolating box. The exit cannot be the equilibrium. Length and time rescaling by \(\epsilon^2,\epsilon^3\) with \(\epsilon=u_{\rm exit}\) gives a parabolic heavy binary. The scaled inner energy is \(a_r^2/2+a_t^2/2-M=o(1)\) there. One does not need the unscaled inner energy to stay close to \(-2\).

Here are two points where the small mass might have spoiled the argument.

1. At a model binary away from a third collision one can use the colliding pair's relative coordinate and the vector from its centre to the third body. Even for a light-heavy pair the pair mass sum is bounded below and the barycentric coefficients stay bounded. The difference of the two forces from the third body is smooth. The singular internal force cancels from the other equation. The regularized pair energy evolves by work with this smooth relative force. Thus the rescaled fields extend uniformly, including at zero light mass. Use a finite chain of such charts on each compact segment. At an isolated model collision the regularized pair velocity is nonzero. The model radius squared is real analytic in the local regularized coordinate, including through the heavy join with nonzero light position. If constant on any open segment it is constant by continuation, impossible for the incoming equilateral past. This makes a down-up comparison into a strict minimum, and permits disjoint dip tests even if a minimum occurs at a binary. The scaled total energy tends to zero while the heavy potential alone has magnitude bounded below on every fixed bounded window. A true rest cannot cut off the comparison even very close to a binary.
2. The original heavy labels must be retained in the radius test even after changing charts. Only the temporary regularization and the capture estimate change pairs. The horizontal coordinates at fixed entry have size \(O(b)\). At zero horizontal coordinates the horizontal field is \(O(b^2)\) by symmetry at independent \(A=1\). The logarithmic norm in the limiting eigenbasis can be bounded by \(\lambda_x+\delta<2\) in the small chart. Thus a nonaxial limiting exit requires
   \[
   1\lesssim b (u_0/\epsilon)^{\lambda_x+\delta},\qquad
   \epsilon^2/b=O(b^{2/(\lambda_x+\delta)-1})=o(1).
   \]
   The lower bound uses the horizontal **pair** of data, since their simultaneous vanishing forces an axial orbit. At an axial exit the P saddle calculation, including both extrema corrections, instead gives escape or arbitrarily many dips. P's signed speed invariant rules out a continuation of an axial branch to an outgoing Lagrange shape.

### Classification on the collision scale

I tested the two time directions separately. Near a pole write \(G=1/|q|+G_0\), \(v=\dot p\). Then
\[
 (q\cdot v)^{\displaystyle\cdot}=\tfrac12|v|^2+D+O(1+|q||v|).
\]
A small multiple of \(|v|^2\) absorbs the last product. Cutoff derivatives away from the poles cost \(O(1+|D|)\). Consequently the virial bound for \(W\) in §6.2 holds with a common positive coefficient of \(\dot W\). Put \(I=\int |v|^2d\tau\) from a fixed initial point. Then \(|D|\le |D_0|+I\), and integration bounds \(I\) on finite intervals by a constant plus \(C\int I\) plus \(C\sqrt{1+I}\). Absorb the square root and use Gronwall. In the pole chart the drag gives \(-s|U|^2U_\xi\) and \(D_\xi=-4s|U_\xi|^2\). The same integrated inequality passes through the pole. With bounded \(p,D\) the regularized flow is compact. An infinite regularized time with finite remaining log time would have translates with multiplier identically zero on an interval, impossible at \(2|U_\xi|^2=1\). For infinite log time and bounded energy the connected invariant limit set has constant \(D\), excludes poles and consists of a single critical point.

* **Approach.** The nontrivial unstable orbit has \(D>-11/4\), above every equilibrium value by the two-distance minimum of \(G\). If \(p\) stays bounded and \(D\to+\infty\), eventual residence near a single pole contradicts \(\dot W\gtrsim\dot D\) there and the square-root bound. At visits outside the two disks the speeds tend to infinity. After rescaling time by the speed the drag vanishes and the field tends to free motion away from the poles. Both rays of any limiting line must hit poles or violate boundedness. They must hit different poles. On a fixed subsegment of this chord the radius strictly increases while the exponential weight is nearly constant. There must be arbitrarily late dips since the physical radius tends to zero and cannot eventually be nonincreasing. This also gives arbitrarily many **disjoint** comparisons by taking successive late intervals. For unbounded \(p\), normalize an outward hit at large \(B\). In the \(1/3\) remaining time the projected straight motion stays above \(B/3\). The field costs \(O(B^{-2})\) while above \(B/4\), so the light body is separated at the join. This rules out a second unresolved singular scale right at model time zero.
* **Departure.** Start at any fixed positive model time when considering unbounded future radii. An outward hit of large \(B\) has physical speed component at least \(2B\). For bounded \(p,D\) the central point has vertical linear coefficient \(-14\) and horizontal \(+34\). The vertical component satisfies an exactly homogeneous equation. It cannot vanish with its derivative by collinear invariance back through the regularizations. In focus coordinates its norm eventually decays no faster than \(c e^{-.6\tau}\), with angular velocity bounded away from zero. For the horizontal component one can compare both signs to \(C e^{-2\tau}\) since \((\partial_\tau^2+\partial_\tau-k)e^{-2\tau}=(2-k)e^{-2\tau}<0\). The zero limit at infinity makes the half-line comparison valid. Thus the physical radii at vertical zeros remain bounded between arbitrarily large peaks. This case exceeds every fixed budget. The remaining finite-energy exits are equilateral or exterior Euler. Their physical radii go to infinity at both ends, so each connection uses a dip.
* **Loss of energy near a pole.** If \(p\) stays bounded and \(D\to-\infty\), continuity confines it to one pole disk. At a late fixed noncollision state normalized to \(u=1\), the new inner specific energy is \(D+O(1)\), using \(|q||v|=O(1)\) in \(|v+2q|^2/2\). One can first choose \(K\) large, then take the sequence limit. The new pair's energy contributes at most \(-c bK\) in physical mass units, whereas total energy is \(o(b)\) by (9) even after this **fixed** further scaling. The outer angular momentum is \(O_K(b)\) since the total is zero. Squaring it costs \(O_K(b^2)\), so the radial energy retains a positive margin \(\gtrsim bK\). In the outer field the second moment of the new pair is its reduced mass times the squared separation. This supplies the indispensable \(b\) in the integrated error \(O(bC_1^2/K^2)\). The centrifugal term helps. Conservation of energy then bounds the inner distance by \(C/K\) with \(C\) independent of sufficiently large \(K\), improving the bootstrap. The outer distance cannot turn. Without (9) this argument could fail.

For the large outward hit rather than capture, total negative energy and the fast light motion give negative inner energy as long as \(|R|<h/2\) and the outward projection speed stays above \(B\). Then \(|R|^{3/2}\) grows at most linearly. This keeps \(|R|<h/2\) against \(h\ge B/2+Bt\), and the projected speed loss is \(O(B^{-2})\). This is a genuine all-time exclusion up to any classical collision.

**Multiple encounters.** A later near-triple event is allowed. The necessity proof terminates at the first qualifying planar connection. For each finite selection of its minima, fixed windows include them before any candidate brake, by the energy argument. If the number exceeds the remaining budget, a finite selection already contradicts it. If it fits, the third test has been met regardless of any subsequent macroscopic fate or further magnifications. Neither a one-to-one correspondence with brakes nor a bound on the number of subsequent near-triples is implied. This distinction is why I find the list complete for the stated use.

### Zero and one passage, including the rate

Zero passages are excluded. Each complete block needs a zero, and a first inward leg cannot brake or become a departing parabolic leg without a zero or singular encounter. The third test also costs at least one dip. With one passage the regular conclusions reduce to the single-crossing checks, since even the last regular part must use a crossing. A singular limit must be the first-fall triple with no prior regular block. A §5.1 supplies uniqueness modulo a period.

For the quantitative conclusion take \(J=y_a\) at fixed binary clock on the incoming scalar triple. On the early tail \(J>0,\ J'y-Jy'>0\). Since \((J'y-Jy')'=(f_y+g)Jy>0\) while \(J>0\), \(J/y\) stays bounded below by a positive constant from any such fixed time. A stable tangent would give a decaying shape variation at fixed \(u\), contradicting this bound. This verifies the required simple transverse derivative.

At \(Q=b^{-1/3}\) the two time errors \(Q^{-1/2}, bQ^{5/2}\) both have order \(b^{1/6}\). The initial squared-speed mismatch is \(O(Q^{-3}+b)=O(b)\). P (17) remains valid since the independent clock estimate does not depend on this choice of \(Q\). Squared-speed comparison divided by \(v_bv_*(v_b+v_*)\) costs at most \(Y^{3/2}/10\) times the mismatch. The feedback coefficient after integration is at most \(8/(30\sqrt{20})<1/4\). The other terms cost \(O(bQ^{5/2}+bQ^{3/2}+\sqrt b)\). Comparing at the actual anomaly of the 20 hit uses the bounded physical velocity and acceleration of the scalar light body there, avoiding any Lipschitz claim for the inverse cusp clock. The fixed entry section is transverse.

Inside the chart \(E=-2+O(b^2)\) at release by the exact energy, and the scalar normal equation differs by \(O(b+|h|^2)\) by reflection. Put \(\mu=\lambda_z-\delta>\lambda_x+\delta=\lambda\). Backward integration from duration \(S\) bounds the entry residual by
\[
 C e^{-\mu S}+C\int_0^S e^{-\mu t}(b+b e^{\lambda t})\,dt=O(b)
\]
because \(S\ge \log(c/b)/\lambda\) on the nonaxial subsequence. Together with the fixed-entry comparison and simple derivative this proves the circular \(O(b^{1/6})\) assertion. A sequence with unbounded ratio would have exactly such a subsequence.

For \(D<n\le 2D,\ n\ge2\) the sampling variable of P (23) is \(n\) and \(b\asymp D^{-1}\). Differentiating gives \(F''(x)\sim(3/8)x^{-1/2}\). The second derivative estimate and Erdős–Turán give discrepancy \(O(H^{-1}+D^{-1/4}\sqrt H+D^{-3/4})\). At \(H=\lfloor D^{1/6}\rfloor\) this is \(O(D^{-1/6})\), the order of the required arc length. The dyadic counts sum to \(O(X^{5/6})\). Discarding the \(n=1\) leg exception costs one. This argument needs neither the growing-budget diagonal from R2 nor a time bound.

## 4. Independent check of the Lagrange to exterior Euler orbit

In the weighted coefficient algebra of §7 the sum of the two position displacements controls each scalar product with a unit pole offset. The squared-distance perturbation is majorized by \(2D+D^2\). Removing the constant and linear coefficients from the displayed majorant gives value \(<.021\) and derivative \(<1.72\) at .025. Even the smallest divisor \( (2\lambda_x)^2-2\lambda_x-4.5\) exceeds 5. Thus the contraction and the smaller-disc differentiation are justified. In [connection.cpp](connection.cpp) I used degree 46, with a tail allowance \(4\cdot10^{-17}\) from \(.025\cdot 3\cdot47\cdot .435^{47}\). I formed the distance square, its square root, the cube and its reciprocal by ordinary bivariate products, solving each new degree first with the unknown omitted, then inserting it. The equilibrium has unit pole distances. The earlier past is inward since \(|p|\ge\ell-.025\) and \(|\dot p|<.04\).

I propagated \((x,\dot x,y,\dot y)\), changing to physical velocity on the central interval. The incoming velocity is \(\dot p-2p\) at \(u=1\), and the outgoing log derivative is the physical velocity minus \(2p\). In signed \(\eta\), \(dt/d\eta=\eta^2\) even on the negative side. On ambiguous central steps I tested
\[
 \frac{d}{dt}(\mathcal Z\cdot\mathcal Z')=|\mathcal Z'|^2-
 \sum_\pm\frac{\mathcal Z\cdot(\mathcal Z\pm(\eta^2/2,0))}
 {|\mathcal Z\pm(\eta^2/2,0)|^3}>0
\]
and required the step to exclude \(\eta=0\). The log-chart sign is that of \(p\cdot\dot p+2s|p|^2\). The initial and final signs are opposite and any zero is an upward crossing. The entire closed shooting interval passed in two subintervals, with the endpoint shots checked separately.

The [independent log](connection.log) gives the following outward-rounded bounds at 4.5, using \(X=-x\).

| Shot | \(X\) | \(\dot X\) |
|---|---|---|
| Left | [1.17412, 1.17415] | [−.05255, −.05248] |
| Right | [1.22058, 1.22062] | [.05913, .05920] |
| Whole range | [1.17303, 1.22178] | [−.05813, .06485] |

Over the range \(E_y<.009585\), \(y>.06888\) at 4.5 and \(\mathcal Z\times\mathcal Z'<-.66098\) at the join in the reflected axes. Throughout the finite test, the squared distance to either pole exceeds .00065 and squared radius exceeds .00158 in the active charts.

For the infinite part, \(E_y\le .011\) gives \(|y|<.11\). The derivative of the horizontal force in \(X\) is positive since \(2(X\pm1/2)^2>y^2\), and it increases with \(|y|\). The extreme values in [constants.log](constants.log) give \(.6774<k<1.5396\), force between \(-.247\) and .314, at most \(-.0724\) at 1.18 and at least .0942 at 1.21. From \(2|y(\dot y+y/2)|\le E_y/\sqrt{.95}\) the stated decay follows. Damping bounds \(|\dot X|\le.4\), more than enough for strict increase of physical radius. Tangency on either wall would give an exterior point immediately before first contact. The endpoint velocities and forces compel opposite exits in finite time. The disjoint open exit sets cannot cover the interval. A trapped solution has bounded energy and converges to the exterior equilibrium. This certifies the connection and its **one** dip, with no need to assume uniqueness of the shooting parameter.

## 5. The near-rest theorem and oscillation

### Actual releases and two simultaneous radial turns

I checked the following possible failures of the continuation argument.

* **An intervening classical heavy collision.** In the original axes the initial \(Z\times R\) is positive. The squared-distance difference is exactly the one in §8.1. After division by \(Y\) in each of the two projections the leading product has sign set by \(\sin\beta\cos\beta(\Re U)^4\), and the error is \(O(b^2)\). On \(|\cos(\sqrt{M/2}s)|\ge.8\) the positive term dominates uniformly. Multiplication by \(|U|^2\) preserves a fixed positive share there, including a partial period starting at the initial maximum. On each period the weight \(Y^{-3}\) has bounded ratio by P (13)–(14). This proves the integrated positive sign through the distant fall. On the remaining compact inward leg \(L>0\) by (4). At a heavy collision \(2\Im(\bar U U_s)=-\kappa H\) would vanish. The fixed-sign precaution therefore works before entry. At the much smaller central encounter the nonzero join momentum in the *scaled* variables excludes a heavy collision locally. Compact separation works on the rest of the central arc. Using a fixed lower bound on true heavy distance there would be unjustified.
* **A gap in the exit curve.** With the stable manifold subtracted in the expanding coordinates, the field in those coordinates vanishes at zero for all stable data and the linear symmetric part is positive in a suitable norm. There is transverse exit unless the entry is on the stable manifold. For equal heavy masses the stable graph has zero horizontal residual on vertical data by symmetry, even with the light mass varied. Its additive change under the actual asymmetry is \(O(b^2)\). At the limiting stable entry the normalized horizontal data are the first variation of §1. If its expanding residual vanished, the horizontal variation would decay in shape, contrary to \(\rho\ge1/2\) and the nonzero limiting \(y/u^2\) of the incoming height. This excludes a stable entry on the true curve for all sufficiently large cycles. The argument requires convergence of horizontal data divided by \(b\), without divided differences in the rapidly winding phase.
* **Which part of the unstable circle is reached?** The opposite limiting vertical signs force the lifted continuous exit angle to cover an interior arc in one semicircle. On a closed subarc away from the axial directions, a subsequential limiting entry off the stable set would give an axial exit by finite dependence, a contradiction. Thus the exit data converge uniformly to the unstable arc over their projections. Reflection handles the two choices at this stage. The ratio \(Q/P^{\lambda_z/\lambda_x}\) separates the model orbits. First and last hits supply a parameter subinterval spanning the desired arc even if the projection folds. The distance sign and transverse derivative checks persist on the compact arcs. This supplies the one dip without any assertion about the number of folds.
* **Loss of control during ejection.** In outgoing log coordinates the perturbation is uniformly small in \(C^1\) for small \(u_1,b\). The invariant collinear subspace makes the transverse error proportional to the transverse data. Consequently the damped transverse estimate survives for the whole interval. The strict radial signs and wall transversality persist. The position stopped at the first wall or \(u_1\) is continuous, so an interior subinterval of recorded coordinates spanning \(e_*\pm\eta_0\) can be selected. Its limiting terminal data extend backward in the collinear strip to \(u=0\). In the limit \(d=Z_\parallel-e_*r\) satisfies \(d''=a(t)d\) with \(a>0\) and \(d\to0\) at ejection. A nonzero interior extremum of the wrong sign is impossible, even with the singular endpoint, by continuity there. Hence same-sign \(d,d'\) at the section persist until the heavy maximum. Compactness as \(\eta_0\downarrow0\) gives closeness to the homothetic orbit for the whole final arc. The maximum is transverse and \(Y''<0\) near it. The opposite signs of \(Y'\) at that maximum yield the simultaneous turn. Every such selected limiting turn must have \(d=0\), which also gives zero limiting velocities. This proves the assertion in each sufficiently large clock cycle.

### Matching the oscillatory term

Finiteness of the trapped parameters is local to the closed bracket. Near a trapped orbit any nearby trapped solution must stay near the Euler saddle after a sufficiently late entry. Otherwise diverging first exit times give a nonzero point on its collinear unstable manifold, both branches of which exit the strip. Local trapped membership is therefore the inverse image of the analytic local stable manifold. A nonisolated point would give an interval by the one-variable identity theorem, and this interval would continue through its boundary, conflicting with the opposite endpoint exits. This justifies choosing an isolated separator and shrinking the shooting bracket. Transversality of the shooting curve to that stable manifold is unnecessary.

I tested whether a slowly varying phase offset, a reflected arc or a zero amplitude could invalidate (9a). The useful estimate is exponential proximity from both ends of a long passage. Straightening the two local invariant manifolds simultaneously makes the stable component contract and the expanding component expand in adapted norms. Invariance factors out the corresponding component in each inequality. This gives uniform control by \(C(e^{-\gamma t}+e^{-\gamma(S-t)})\), relative to the shifted saddle. The equilibrium shift is \(O(b)\).

On the incoming part the entry expanding residual has a nonzero coefficient of \(b\) in the horizontal direction. The expanding norm gives \(S=O(\log(1/b))\). In the fixed horizontal eigenbasis, after dividing by \(b e^{\lambda_x t}\), the perturbation on the middle interval has integral \(O(bS+e^{-\gamma K})\) and the additive forcing costs \(O(b)\). The limiting growing coefficient exists by integrability. Its kernel is the stable line, since a sufficiently late expanding unit vector changes its normalized coefficient by arbitrarily little and the decaying line is in the kernel. Thus the coefficient is nonzero. Positivity of \(x/u^2\) fixes its sign in the normalized eigenbasis. A nonaxial exit bounds \(b e^{\lambda_x S}\) below, and the nonzero coefficient at \(S-K\) with \(K\) fixed sufficiently large bounds it above. Matching to the same unstable amplitude from the terminal end gives a unique positive limit and fixes the reflected choice. Hence \(u_{\rm in}=c_0 b^{1/\lambda_x}(1+o(1))\), including convergence of the multiplicative constant. A two-sided order estimate alone would leave an uncontrolled phase in the cosine.

On departure every two-sided limit in the middle of the strip has zero transverse energy by decay from arbitrarily far back. It is the collinear equilibrium since the strictly increasing force admits no other complete bounded orbit in that strip. This justifies applying the exponential estimate on the middle portion. In the transverse focus coordinates, factoring out \(e^{-t/2}\) leaves an orthogonal free propagator. The integrated coefficient error is \(O(bS_++e^{-\gamma K})\) in the middle. The two limiting end propagators with free rotation removed have integrable perturbations and bounded inverses, so their limits are nonsingular. The input vector is nonzero by the noncollinear connection. At the heavy maximum, the derivative of the map to \(H\) is a nonzero row since the independent binary is at rest and the exterior position is nonzero. Collinear invariance makes this a homogeneous first-order test even if the longitudinal data have a slower convergence rate. A nonzero row on all rotations of a nonzero vector gives a sinusoid with positive amplitude.

This yields the exponent and frequency in (9a). The small accumulated rotation of the heavy axes on approach does not alter the rotation-invariant \(H\). A reflection reverses its sign, which must be handled consistently. The mesh of \((2/3)\log(2n)\) tends to zero and the phase diverges. Both signs occur, and zero is an accumulation value after normalization. Exponentiating fixed-width neighborhoods of the zero phases gives the claimed \(O(\delta X+\log X)\) candidate count for fixed tolerance \(\delta\), then density zero on taking \(\delta\downarrow0\). This uses convergence along **all** localized choices, which follows by the subsequence argument with the single separator. It says nothing about the union over other possible connections.

## 6. Independent full three-body experiment

**Numerical evidence only.** I solved the finite-mass initial value problem from exact rest in the geometry of §1. [full.cpp](full.cpp) uses double-double arithmetic with explicit fused residuals for multiplication, a variable-step order-28 Taylor integrator in the heavy Levi-Civita time, and both exact Newtonian light-primary fields. It advances both components of \(U,U_s,Z,V\) and the inner energy by its work equation. It imposes neither axial symmetry nor a fixed Kepler orbit. Eliminating centre-of-mass translation loses no dynamics. I use \(Z_y(0)=-A/b\) and report \(H=Z_x V_y-Z_y V_x\) in those axes.

[shoot.cpp](shoot.cpp) solves \(F(b)=n+\alpha\) by Newton iteration on \(F^2\). While searching in \(\alpha\) it interpolates full states 24 nominal cycles before the encounter, first with three nodes and then with a fourth near the target. The final evaluation always integrates directly from release with the chosen \(b\). The exact heavy radial condition is \(U\cdot U_s=0\). I locate the falling-to-rising pericentre and the next rising-to-falling maximum by bisection in the local step polynomial. I shoot for the zero of \(Z\cdot V\) at this maximum. The incoming section is \(p_x=.2961629096\), with ordinate positive toward the initial light body. I filter for \(.885< p_y <.898\) and use outgoing exterior distance to reject early exits. These filters are numerical search choices. No monotonicity of the whole release curve is assumed as a theorem.

The order-34 repeats at identical two-component phases used a smaller local coefficient target and sampled 64 subdivisions per step during the encounter. All ten runs found one inward-to-outward light turn before the heavy maximum and \(n\) preceding heavy minima on the long fall. Over the main shots and repeats the final residuals were below \(7\cdot10^{-33}\) for \(U\cdot U_s\), \(1.1\cdot10^{-10}\) for \(Z\cdot V\), \(4\cdot10^{-29}\) for total energy change per inner reduced mass, \(3\cdot10^{-28}\) for the LC constraint and \(10^{-30}\) for \(2\Im(\bar U U_s)+\kappa H\). The largest change of \(H\) between orders was below \(5\cdot10^{-12}\). In the thinnest shot the encounter heavy minimum separation was about \(1.67\cdot10^{-12}\), a useful reason to regularize. These residuals and counts are diagnostics. They do not enclose the global integration error or certify absence of an unsampled collision.

### Predicting the constants before comparing the turns

I estimated the leading term from the **limiting equations alone**, with no fit to measured turn momenta. [predict.cpp](predict.cpp) uses modified midpoint extrapolation, a separate integration algorithm. For the incoming ellipse put \(u=\operatorname{sech}\zeta\) with \(\zeta\ge0\) increasing from the last pre-collision apocentre. For the outgoing ellipse use the same formula with \(\zeta\le0\) increasing to the maximum. In both charts \(dt/d\zeta=u^3\) and the shape equation is \(p_{\zeta\zeta}-\tanh\zeta\,p_\zeta=\nabla G(p)\) at zero light mass. The incoming horizontal variable is the linearization about the vertical orbit.

1. Shoot the scalar first fall to the Lagrange ordinate at large \(\zeta\), transporting the physical half-column in (3). I obtain \(\alpha_c\simeq.4550351\) and \(a_\infty=\lim u^{\lambda_x}x/u^2\simeq.1764363\). The §7 amplitude extrapolated to model \(u=1\) is \(e^{2\lambda_x}/128\). Thus the length-square-root scale at that model section is approximately \(c b^{1/\lambda_x}\) with \(c=(128a_\infty)^{1/\lambda_x}e^{-2}\simeq.748312\). The measured section uses the nearly constant incoming \(p_x\) there. Its \(u/b^{1/\lambda_x}\) decreases from .77977 to .74899.
2. Approximate the trapped orbit by shooting between the two enclosed incoming states at model \(u=1\) in [connection.log](connection.log), using linear interpolation over their very small separation. This approximation gives no certified value of \(c_*\). Evolve through the join and shoot for exterior \(X=e_*\) at a late outgoing log time \(T_0\). Write \(R(\theta)\) for the clockwise rotation. Remove the free rotation from the transverse vector by forming
   \[
   w_-=R(-\nu T_0)e^{T_0/2}\big(y,(\dot y+y/2)/\nu\big).
   \]
   At \(T_0=13\) I get about \((.28364,-.88134)\). Changing the cutoff from 9 changes the first component by about .00031.
3. Evolve the two transverse basis vectors through the final elliptic ejection. At \(\zeta=-15\) use the focus rotation \(R(\nu\log u)\), undo the \(u^{1/2}\) normalization and convert log derivative to \(\zeta\) derivative. The equation is \(y_{\zeta\zeta}-\tanh\zeta\,y_\zeta=-(\nu^2+1/4)y\). In original axes the final position points left and the positive model ordinate points down. Consequently the output is \(+e_* y_\zeta(0)\). The resulting row is about \((-1.19770,.68397)\). Apply it to \(\sqrt c\,R(\nu\log(1/b)/\lambda_x-\nu\log c)w_-\).

The [predicted parameters](prediction.log) give, with \(q=1/(2\lambda_x)\simeq.27429189\),
\[
 H/b^q\simeq 1.10465\cos\!\left(.51740874\log(1/b)-2.12757\right).
\]
Rounding and finite matching cutoffs limit the meaningful digits. The [comparison](compare.log) uses the unrounded numerical coefficients.

| Clock \(n\) | \(b\) | \(\alpha\) | \(H\) | \(H/b^q\) | Model |
|---:|---:|---:|---:|---:|---:|
| 250 | .01581208 | .446799090 | +.353643 | +1.10298 | +1.10447 |
| 500 | .00997709 | .448631755 | +.300186 | +1.06230 | +1.06854 |
| 1,000 | .00629103 | .450038871 | +.239686 | +.96257 | +.97206 |
| 2,000 | .00396526 | .451124728 | +.177646 | +.80971 | +.82035 |
| 4,000 | .00249877 | .451966597 | +.118297 | +.61201 | +.62197 |
| 8,000 | .00157443 | .452621991 | +.064719 | +.38005 | +.38819 |
| 16,000 | .000991943 | .453134010 | +.018958 | +.12636 | +.13229 |
| 32,000 | .000624929 | .453535202 | −.017850 | −.13506 | −.13115 |
| 64,000 | .000393698 | .453850327 | −.045354 | −.38952 | −.38715 |
| 128,000 | .000248021 | .454098350 | −.063852 | −.62249 | −.62114 |

The largest absolute discrepancy on this grid is .01065 or less in normalized units. The final discrepancy is about .00135. This is a test across one sign reversal, far short of a full oscillation. The approach of the incoming ordinate to .893192 and of the scaled momentum \(H_{\rm peri}/u_{\rm section}\) to .661 supports the branch identification. The comparison does not prove that a finite shot belongs to any particular asymptotic selection.

### Two attempts to break the interpretation

**Near cancellation.** Resolving the change more finely gives the following direct shots and order-36 repeats at the same phases.

| \(n\) | \(\alpha\), rounded for display | \(H\), order 28 | \(H\), order 36 |
|---:|---:|---:|---:|
| [22,371](runs/22371.log) | .453340162687242 | \(+2.26158584\,10^{-6}\) | [\(+2.26158650\,10^{-6}\)](runs/check22371.log) |
| [22,372](runs/22372.log) | .453340188596330 | \(-1.22819370\,10^{-7}\) | [\(-1.22818684\,10^{-7}\)](runs/check22372.log) |

The finite-\(b\) correction is large relative to the residual near cancellation. The leading term alone does **not** predict the exact switching cycle. These two shots belong to distinct cycles. Interpolating their momenta as though the simultaneous-turn condition held continuously between them would be spurious.

**A close light-heavy encounter.** Broadening the shooting search led to another branch. With a different incoming ordinate filter \((.51,.58)\), I recovered simultaneous radial turns at [500](runs/close500.log) and [4,000](runs/close4000.log) with one sampled dip. At 500 the phase is about .448571667367, the sampled minimum of light-primary distance divided by \(|R|\) is .00882, the scaled join momentum is about **−.742**, and \(H_{\rm turn}\simeq+.22723\). At 4,000 the minimum ratio is .00968 and \(H_{\rm turn}\simeq+.09856\). This makes branch selection consequential even at fixed cycle. It does not establish an exact light-body collision, a second limiting connection theorem, or a counterexample to the necessary list. I excluded these shots from the §7 comparison.

## Reproduction

All paths are relative to this directory. [referee.sh](referee.sh) uses [buildref.sh](buildref.sh), Python 3 standard library and C++17. The following commands separately run the submitted checks on copies, the independent interval proofs, the numerical prediction using existing shot logs, and the longer full shooting experiment including repeats.

~~~sh
sh referee.sh audit
sh referee.sh intervals
sh referee.sh predict
sh referee.sh full
~~~

To reintegrate the saved main and adjacent-cycle solutions without searching, run only `sh referee.sh repeat`. The [runs](runs/) files retain both binary64 components of the shooting parameter. Rounded values from the table will generally fail to reproduce the turn. In a line beginning with `final` the columns following that word are

~~~text
n alpha_hi alpha_lo b_hi b_lo incoming_p_y u_section r_peri H_peri/u_section
r_max X_max p_y_max H_turn U_dot_U_s Z_dot_V phase_error energy_change
LC_constraint angular_constraint dip_count preceding_pericentres min_sampled_H_on_fall steps
~~~

The last H diagnostic samples the end of the step crossing each earlier heavy minimum. Intermediate search lines use F for the shooting residual \(Z\cdot V\), not the clock. The first main runs predate the additional dense sampling printout. The saved higher-order repeats include it. All sources and proof logs used for the conclusions are linked above or beside this file.

## Verdicts by result

| Result | Verdict |
|---|---|
| §§1–2, first variation and uniform high transfer | **Accept** for fixed finitely many regular blocks, with the stated end normalization. |
| §3, scattering, all-high tests and restricted realization | **Accept.** Independent intervals confirm the matrix. The denominator exclusion is finite. |
| §§4 and 9, complete regular one-crossing exclusion | **Accept with the §9.1 sign correction.** Late launches and the infinite remainder are covered. |
| §§5–6, necessary alternatives | **Accept** as a prefix obstruction. Additional encounters after a qualifying planar connection remain possible. |
| §6.4, zero passages, one-passage localization and integer count | **Accept** including the unlimited-time \(O(b^{1/6})\) and \(O(X^{5/6})\) conclusions. |
| §7, Lagrange to exterior Euler with one dip | **Accept.** Independently certified. |
| §§8.1–8.2, near-rest theorem | **Accept.** Simultaneous radial maxima do leave a tangential requirement. |
| §8.3, oscillation and density statement | **Accept for the localized shooting family.** The full three-body experiment supports the magnitude and sign law. |
| §10, signs, symmetry and isosceles endpoint | **Accept** with the isolated-zero qualification for \(K\). Mutual attraction forces the equal pair's half-separation to vanish in finite time unless collision intervenes. |
| Exact one-passage or general nonperiodicity, a complete two-passage test, irrational rotation angle | **Open here.** Neither these proofs nor the small numerical residuals decide them. |
