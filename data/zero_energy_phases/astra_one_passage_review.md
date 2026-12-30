# Referee report on *One passage in the thin right-triangle problem*

**Recommendation — accept the mathematical results with the qualifications below.** I found no fatal defect. I independently enclosed the four crossings and their tangents, and audited and reran the author's exhaustive exclusion calculation. My main qualification concerns which derivatives can be taken in the saddle estimate. I give a direct test that rules out an overly strong reading. The logarithmic derivatives needed for the theorems survive. The two counting bounds follow even with one common choice of monomials.

I use the section and equation numbers of [the submission](SUBMISSION.md). The dependencies are [S](S.md) with [its review](S_review.md), [P](astra_escape_intervals.md) and [A](astra_parabolic_arrivals.md) with [P's review](astra_second_referee.md) and [A's review](astra_parabolic_arrivals_review.md). I use their earlier computer-assisted results as reviewed, including the incoming monotonicity correction to S §9.1 and the extrema corrections to the scalar saddle check discussed in A's review. I have not independently recertified all those earlier computations. All work for this report was local and offline.

## What I would state

**All maxima.** There is a fixed \(b_0>0\) such that the following holds on \(0<b<b_0\). Here \(b\) is the shorter leg divided by the hypotenuse, the opposite masses are proportional to the sides as in P, and the three bodies start at rest. Count a shape once up to similarity, reflection and interchange of the legs. Require a classical collision-free labelled period for which the squared distance of the light body from the centre of mass of the two originally heavy bodies has exactly one strict local minimum between release and the halfway time, excluding both endpoints. Equivalently one can allow at most one minimum, by S's zero-passage exclusion. Existence of one such period suffices. There is no upper bound on its length or on the number of heavy revolutions.

* For every \(\eta>0\) the number of these real shapes with \(b\ge\epsilon\) is \(O_\eta(\epsilon^{-3/16-\eta})\) as \(\epsilon\downarrow0\).
* For every \(\eta>0\) the number represented by primitive Pythagorean triples of hypotenuse at most \(X\) is \(O_\eta(X^{1/12+\eta})\) as \(X\to\infty\).

The same \(b_0\) works for all accuracies. The constants and the starting ranges of the estimates may depend on \(\eta\). The proof gives no numerical value of \(b_0\). It gives local finiteness away from zero on this end. Existence of even one hit there, exclusion of all hits there, and an all-maxima logarithmic bound remain open.

**Fixed maximum.** Number the heavy separation maxima *after the shrinking encounter*, beginning with 1. For any specified \(j\ge1\), counting just second rests at that maximum, the upper bound per connection is
\[
 \frac{\omega}{\pi}\log(1/\epsilon)+O_j(1),\qquad
 \omega=\frac{\sqrt{(e_*-.5)^{-3}+(e_*+.5)^{-3}-9/4}}{(1+\sqrt7)/2}
 \simeq .517409.
\]
For the union of the four connections multiply the leading coefficient by four. For primitive triples replace \(\log(1/\epsilon)\) by \(\frac12\log X\). A fixed finite list of maxima costs the sum of these bounds. The asymptotic number with that leading term per branch counts the auxiliary zeros. The actual releases satisfy an additional integer condition.

**Exact interpretation.** For every sufficiently small given \(b\), a qualifying brake occurs if and only if on at least one of the four localized families and at some finite \(j\) the solved angular test vanishes at that very \(b\) and \(F(b)-\alpha_{ij}(b)\) is an integer. For a specified branch keep \(i,j\) fixed in this test. The parabolic limit is not an additional possible brake. The uniqueness proved for radial shooting refers to the indicated localizations and the first outward light turn. It gives no global uniqueness statement for unconstrained simultaneous radial stops after more passages. Counting zeros of the extended phase family without the integer condition can give infinitely many in a compact interval.

## Findings by severity

* **FATAL — none found.** In particular I found no missing sector of the incoming graph, unaccounted one-dip pole passage, independent late-brake alternative or resonance invalidating the determinant.
* **REPAIRABLE — §5, lines 222–227.** Limit the small error in (4) to logarithmic mass derivatives and smooth derivatives in the other independent variables. “Smooth independent parameters before substitution” must exclude ordinary differentiation in a parameter changing the limiting matrix by \(O(b)\) with nonzero first mass derivative. Such a derivative of the frozen-frequency approximation can grow like the flight duration. The explicit calculation below shows this happens here. Any stronger estimate involving ordinary mass derivatives would have to account for the mass-dependent frequency in the main propagator and control the differentiated remainder. All uses in §§6–10 work with the restricted statement.
* **REPAIRABLE — §7, line 294, if read as a direct invocation of the cited escape tests.** The positive-speed exterior ray need not satisfy S's large scaled-speed hypothesis, and P's vertical projection bound uses small vertical offsets of the heavy bodies. Use a fixed bounded offset in the escape direction and start farther out. I give the short estimate below. The same estimate closes the positive-defect argument of §8 without extending an interpolator past bounded \(v\).
* **MINOR — scope and endpoints.** In §2 say “a sequence of qualifying shapes with \(b\to0\)” in place of “periods tending to zero.” In (16) index on a slightly larger end before truncation. At a boundary an approaching sequence may lie on only one side. Choose the advertised cutoff strictly inside the end where the first-derivative proof works, before choosing \(\eta\). This implements the cutoff convention already suggested in §1.
* **MINOR — numerical provenance.** The separate free-phase sources mentioned in [NOTE](NOTE.md), the cited exploration directory and the saved scout log were absent here. I could not check the claims about that code's inversion precision or energy diagnostic. The sign data in S's review do not isolate a first zero on a common continuously solved curve. No numerical claim about \(22371.9485\) is needed. In §2 the tighter filter decimals come from the output of `identify.cpp`, whose assertions use looser limits. The reproduced output has slack for the tighter claims.

## 1. Exhaustion of the planar problem (§2)

### Parameter space and the end at minus infinity

At the equilateral shape the two incoming growing rates are \(l=(1+\sqrt7)/2\), \(L=(1+\sqrt{19})/2\). The graph solves the invariance equation with amplitude flow \((P,Q)\mapsto(e^{lt}P,e^{Lt}Q)\). Its linear term has full rank on the unstable tangent plane. By local uniqueness of the unstable manifold this captures every orbit with that past, after shifting sufficiently far back. Horizontal reflection makes \(P\ge0\). Stop at the first time
\[
 \max(256P,512|Q|)=1 .
\]
This includes the axial rays \(P=0\), the horizontal ray \(Q=0\), and both signs of \(Q\). The corners are shared, with no open edges omitted. The zero vector never exits and is not a connection. Reflection of the starting equilateral point accounts for the other half of the vertical convention. No division by a symmetry is available later to multiply the number of branches on an actual release.

For the absolute coefficient norm the squared-distance change costs \(2d+d^2\). The two offset 1-norms sum to \(1+\sqrt3<2.74\). The majorant after linear subtraction at \(d=.025\) has value below .021 and derivative below 1.72. The worst divisor is \(2l(2l-1)-4.5=7+\sqrt7-4.5>5\). Hence both the mapping and contraction inequalities work. The ratio .391 bounds the normalized amplitudes and edge speeds. The weighted degree tails for velocity and tangent are controlled by the decreasing suprema of \(3n(.391)^n\) and \(3n^2(.391)^n\). My [rational checks](referee_checks.log) include degrees 46 and 50. The omitted past has \(|p|>.84,\ |\dot p|<.04\), hence strictly decreasing physical radius.

### The global exclusions

I checked the actual partitions in [batch.sh](batch.sh) and [panels.cpp](panels.cpp), including the decimal-to-binary shared endpoints, the recursive closed children, and the gap brackets. [Replay log](referee_replay.log) records a byte-for-byte match of the seven global, eight gap, four panel, identification and check logs. The 11,718 accepted exclusion leaves divide as follows.

| Test | Leaves | Reason it excludes a target with one dip |
|---|---:|---|
| Positive then negative physical radial sign | 1,091 | With both ends infinite, there is a minimum before the positive sign and another after the negative sign. |
| Outward shape escape | 3,982 | Above the exterior root, \(r''+r'>0\) in outgoing log time while \(r\) stays there. |
| Outgoing energy loss | 6,645 | \(D\) cannot increase and the lower of the two target energies is above \(-3.47\). |

For the second test the radial gravity magnitude is bounded above by the sum of inverse squared distances. At fixed \(r>.5\) this sum is convex and even in the direction cosine and is largest on the axis. The centrifugal term helps. The positive root of \(2r-(r-.5)^{-2}-(r+.5)^{-2}=0\) lies in \((1.1984,1.1985)\), comfortably below the code threshold. For the third test \(G(e_*,0)<3.47\), \(G(0,\ell)=11/4\). The origin and a permanently captured pole are not terminals of S's connection test. In applying this to releases one still needs S §§6.2–6.4, including \(u_{\rm exit}^2/b\to0\) in its capture argument.

For the first test, squared radius is analytic locally in the appropriate regularizing time, also at the heavy join with nonzero light position. A constant segment would continue to a constant incoming radius, impossible. Strict three-point comparisons therefore give strict minima, even if a comparison interval contains a binary. The physical sign in log variables is the sign of \(p\cdot\dot p+2s|p|^2\). In the square-root chart the tested multiple is \(|z|^2/2\) times this expression, continued analytically. At \(z=0\) it is zero. A strict sign sample cannot be supplied by a spurious pole speed.

I obtain \(2|z_\xi|^2=1+|z|^2(D+G_0)\) and \(D_\xi=-4s|z_\xi|^2\). The drag contribution in \(z_{\xi\xi}\) is \(-s|z|^2 z_\xi\). These are the equations implemented in [cover.cpp](cover.cpp). The other pole is kept out of the step tube, and entry selects one square-root component bounded away from zero. Exit requires nonzero distance. At a collision the new velocity has norm \(1/\sqrt2\), giving unique continuation and isolated zeros of the time multiplier. In the join chart \(dt/d\eta=\eta^2\). Both velocity changes subtract twice the position, first to give physical velocity in the new units, then to recover outgoing shape velocity. Changing the normalization when a pole clock ran for a fixed duration can shift the outgoing log time by a parameter-dependent amount. This adds a flow tangent at a trapped orbit, immaterial to transversality. My separate calculation uses fixed log times.

### Audit of the enclosures

The interval additions, products, positive reciprocals and roots in [validate.hpp](validate.hpp) expand in the correct directions, including at zero. This is conditional on the stated binary64 arithmetic model. The branch in use is the new stepper in `cover.cpp`. In particular the time-series identity for \(q^{-3/2}\) gives the multiplier \(-n-j/2\) for \(q_j g_{n-j}\), with \(-3n/2\) for \(j=n\). The strict first-exit inclusion is checked on a full time tube. The intervening variational factor in the Taylor remainder is essential. If \(m=h\sup\|f'\|_\infty<1\), the integral equation gives \(\|\Phi-I\|_\infty\le m/(1-m)\) there. The code spreads each differentiated last coefficient by this bound times its row sum. The point basis update encloses the inverse Gram correction because \(\rho/(1-\rho)<2\rho\). Filling a lost column at a chart change is safe under this check. The center, choice of basis and step proposals need no exactness. Nonautonomous grid additions at the join are exact dyadics. I found no path accepting a failed step or an undecided leaf with assertions enabled.

### An independent certificate of the four crossings

I wrote [referee_shoot.cpp](referee_shoot.cpp) without importing any submission code. I used the four reported brackets as hypotheses to test. I did **not** use their terminal data, tangent estimates or a fitted stable manifold. My calculation covers each whole bracket and both endpoints. It uses ordinary Cartesian log equations all the way through the near misses, plus the nonsingular cube-root-time join. In particular it divides by no light-primary collision time multiplier. The global complement is verified by the audited replay above.

* I generate a degree-50 bivariate graph by using \(2q\,\mathcal E g=-3g\,\mathcal E q\) for squared distance \(q\), \(g=q^{-3/2}\), \(\mathcal E=P\partial_P+Q\partial_Q\). At degree \(n\) the mixed multiplier is \(2n+k\) for a degree \(k\) piece of \(q\). I solve the displacement equation before putting its linear contribution back. The tail allowances \(10^{-19},10^{-17}\) exceed \(6.08\,10^{-21},3.10\,10^{-19}\), respectively.
* Each step proves separate strict Picard inclusions for the state tube \(W\) and the entire fundamental matrix tube \(F\), the latter using \(I+[0,h]f'(W)F\). Degree 15 is followed by the degree-16 term on these tubes. Differentiating there with seed \(F\) includes the intervening flow automatically. Gravity uses separate power series for square root, cube and reciprocal. Grid times are dyadics of denominator at most \(2^{27}\).
* I transport both the error box and the independent tangent through an interval enclosure of an exactly orthogonal product of Householder reflections. The reflecting vectors are point choices. Applying \(I-2vv^t/(v^tv)\) by intervals permits using the transpose for the inverse of the same exact product. The initial set uses the midpoint and a derivative over the full cell. Every later update uses the mean value theorem over the hull including the center.
* Every tube is clear of both poles. Whenever the physical radial sign is unresolved, the code requires \(|\mathcal Z'|^2+\mathcal Z\cdot\mathcal Z''>0\) throughout. The sign is negative in the omitted past and positive in the terminal strip. There is precisely one simple zero of the physical radial test. The nonzero join angular momentum is tested separately. A count of tubes containing a possible zero is not a count of minima.

The [summary](referee_summary.log) checks exact shared endpoints in the [stepper output](referee_shoot.log). The following entries are rounded out with slack from the printed values. The program makes its decisions before printing. \(X_-,X_+\) denote the inward and outward endpoints, ordered by the tangent orientation, and \(B\) in the last column is the tangent norm. Pole distances are in the current chart units.

| \(c\) bracket, rounded | Orientation | Cells | Join sign | Min pole distance squared above | \(X_-\) below / \(X_+\) above | \(\delta X\) above | \(\delta V/\delta X\) above | \(B/\delta X\) below |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| \([-4.55855118,-4.55855088]\) | + | 32 | + | .000291 | 1.185 / 1.207 | 60,000 | 1.60 | .315 |
| \([-2.186396495,-2.186396045]\) | + | 2,048 | + | .0000922 | 1.187 / 1.207 | 36,800 | 1.56 | .289 |
| \([-.16295239813,-.16295239574]\) | − | 2 | − | .157 | 1.189 / 1.206 | 6,410,000 | 1.72 | .308 |
| \([.25898721488,.25898721923]\) | + | 4 | − | .0123 | 1.184 / 1.209 | 5,280,000 | 1.90 | .334 |

Every cell ends with \(1.17<X<1.23,\ |V|<.034,\ B_y<.00282\), and all possible radial zeros have physical derivative above 2.37 in current units. The endpoint velocities have strict opposite signs in each case.

The two integrations have different length normalizations at the join, so the signs of the join momenta are comparable directly. The second bracket also passes the review's incoming ordinate filter in the author's [identification log](identify.log). The filter identifies a limiting connection. It does not classify a finite double-precision trajectory by itself.

### Why the finite tests decide uniqueness and transversality

In the terminal strip put \(T_y=W+y/2\). Then \(B_y'=-B_y+2(1.20-k)yT_y\), and \(.47/\sqrt{.95}<.5\). The bound \(|V|\le.28\) follows from \(|g|<.28\) and damping. These bounds give positive physical radial sign. The force has the strict signs needed for transverse first wall hits. On the right, \(g(X,0)\) is an increasing lower bound, so the orbit escapes. On the left the larger quadratic form decreases since \(1.43<\sqrt{2.6}\). The velocity comparison is valid in displacement, including the zero initial speed case by comparison from positive displacement or by the scalar differential inequality. The comparison solution takes less than .031 displacement to reach .09. Thus at least \(.08\cdot.09=.0072\) is lost before \(X=1.05\). The initial excess is at most \(.046^2/2+1.5(.004)=.007058\). At \(1.05\) the orbit is inside the Euler sphere. The potential on that sphere is maximized on the axis, so the loss prevents reentry to either target or subsequent escape. This also rules out inconsistent outcomes from different terminal schedules. A forever trapped shot has compact forward orbit and must converge to the only invariant zero-dissipation set in the strip, the exterior Euler point.

For the tangent norm \(B=\sqrt{(\delta W+\delta y/2)^2+.95\delta y^2}\) the homogeneous part is dissipative since \(.60< k-3y^2\sum d_\pm^{-5}<1.55\). The mixed term gives \(B'\le1.1|\delta X|\) in the upper derivative sense. At \(B=\delta X\) the growth of \(\delta X\) wins. At \(\delta V=1.5\delta X\) the inward margin in the other cone inequality is \(7-1.1/\sqrt{.95}-3.75>0\). The same bounds hold for the averaged Jacobian on any joining segment. Thus at a trap the oriented tangent grows at least exponentially and cannot be stable. Nearby shots exit on the indicated side by comparison with the trapped shot, as the initial differences enter the strict cone. Both exit sets are open, the trapped set is compact and each trap is isolated. Opposite endpoint outcomes force a trap, and consecutive traps would have to change outcomes in opposite directions. This proves exactly one per bracket, all transverse and all to the negative horizontal exterior point for \(P>0\).

## 2. Phase, interpolation and saddle matching (§§1, 3–5)

### What is being interpolated

The barycentric kinetic split gives the stated \(\kappa\) and \(E\). The radial fall time is \(\pi Y_0^{3/2}/(2\sqrt{2m})\), so the quotient by \(P_0\) really is \(F\). The two factors \(Y_0\) and \(M/m\) decrease with \(b\). In particular \(D_b F\sim-3F/2\), where \(D_b=b\partial_b\). The phase lift fixes the integer labelling. Changing the lift translates the integer test. At a positive separation, vanishing of the light radial speed and \(H\) kills the full light relative velocity. The heavy radial condition and the angular constraint kill the heavy relative velocity. Zero centre velocity finishes the rest test. Two classical rests give a period by reversal, and reversal at launch and uniqueness force a rest at half any classical period.

I distinguish three operations.

1. For a real physical phase solve the initial Kepler anomaly equation and flow to a later apocentre. This operation is singular in the initial physical state at the seam.
2. Interpolate between high apocentres using a periodic smooth field agreeing with the exact one-cycle return at every integer. This is used also for real outgoing \(j\) near the late turns.
3. Only for the integer count, start that field with apocentre data at fractional \(n=-N\). This changes the continuation away from integer launches. Every qualifying integer launch is unchanged, and an integer terminal label still means the exact section.

Using operation 3 for the physical zero sequence would require a separate equivalence that the submission neither proves nor needs.

### Checking all powers in (1)

In apse axes the initial heavy tangential momentum is \(O(bdL_0)\). The energy equation at a maximum has nonzero radial derivative at the limiting maximum. In regularized time one cycle is a bounded smooth map, including the passage near \(U=0\). Scaling the light position by \(Y\) removes the apparent infinity at \(x=0\). The dipole cancels. The tidal force on the heavy pair costs \(bx^6\), the radial force correction costs \(d^2L_0^2 x^6+x^8\), and the period discrepancy from \(p\) costs \(O(bx^6+bd^2L_0^2x^4)\). In the angle estimate one subtracts the unperturbed Kepler apse before using symmetry. On departure collinearity gives a factor \(d\). On arrival equal heavy masses and vertical data give the symmetry, with defect \(1-A=O(b^2)\) and \(d=b\). The torque divided by \(d\) is \(O(x^6)\). No instantaneous small angle of \(R\) at pericentre is used.

Compared with the time-one monopole field, the first coordinate discrepancies have the following orders.

| Variable | Map discrepancy |
|---|---|
| \(Y\) | \(O(x^5)\), including \(V\,O(bd^2L_0^2x^4)\) |
| \(V\) | \(O(d^2 L_0^2x^6+x^8)\) |
| \(x\) | \(O(x^8)\) |
| \(v\) | \(O(d^2 L_0^2x^5+x^7)\) |
| \(z,L_0\) | \(O(x^6)\) |

Orders for a sum with several factors mean a sum of smooth multiples. To see why interpolation preserves them, assign weight one to the \(x\) component and zero to the rest. A vector field of order \(r\) then has component bounds \(x^{r+1},x^r,\ldots\). Applying the derivative of a field of order \(s\) to it gives order \(s+r\), since a lost \(x\) is paid by the extra \(x\) in that component. The comparison field has order three. Adding the order-five map discrepancy eliminates it up to order eight, by the integral equation. In particular later corrections cannot produce a bare \(x^6\) or \(x^7\) in \(V_n\). The residual diffeomorphism interpolated with the flat-ended cutoff is close to identity with as high a finite vanishing order as requested. The velocity is autonomous near both ends and the maps agree exactly at the integers. On the limiting exterior problem preserve triangular dependence of the radial subsystem throughout this construction.

The comparison terms cancel **exactly** in \(h_n=VV_n+mx^4Y_n\), leaving \(O(d^2L_0^2 x^7+x^9)\). This is the source of the better arrival estimate. Changing the order of the interpolation is permissible for a new finite derivative request. For example, a time derivative through a phase \(n_0/x^3\) may cost \(x^{-3}\) per \(n_0\) derivative, or \(x^{-4}\) per ordinary \(x\) derivative. Reserve these powers in the periodic remainder before using the estimates. No single infinite-order uniform constant is needed.

### Seam and incoming transport

Writing \(\delta=\psi-\pi/2\) in a suitable lift gives a phase displacement proportional to \(\delta^3+O(\delta^5)\) and \(R\sim\delta^2\). This disproves NOTE's analytic initial annulus. It also cautions against a second physical derivative even of later invariants. The initial tidal energy has a nonzero quadratic term in \(R\) for near-vertical \(Z\), hence a \(|s-1/2|^{4/3}\) contribution.

Let \(\Omega=\sqrt{M/2}\) and \(\Pi\) denote projection along the autonomous regularized flow to a fixed later transverse section. Then \(D\Pi\,\mathcal F=0\) for the flow vector \(\mathcal F\). In the anomaly derivative of the initial state subtract \(\mathcal F/\Omega\). This cancels the free oscillator exactly. In the remaining oscillator component there is \(|U|^2\bar U P_b\), in the energy component \(U_\sigma U\overline{P_b}\) with \(P_b=O(bx_0^6 |U|^2)\), and in the light equations the multiplier \(|U|^2\). After division by \(ds/d\psi=-2|U|^2/\pi\) the residual has matching continuous limits. This proves differentiability of the projection across the seam by the mean value theorem, including the mass dependence at fixed phase. It does not permit differentiating a freely prescribed singular initial velocity. Projection of an absolute clock would also require its time component.

In differences from the monopole comparison the remaining common speed variation \(O(x_0^4)\) changes the acceleration by at most \(O(x_0^{10})\) on a bounded arc. The force discrepancy \(O(x_0^8)\), bounded-arc time error \(O(bx_0^6)\), and the derivatives \(f_V=O(x_0^{-4}),f_Y=O(x_0^{-1})\) give the phase error \(O(x_0^4)\), including a bounded phase derivative of this order. The low launch speed on this arc gives ample margin for the stated energy error. The largest loss on changing to fixed-intercept \(D_b\) comes from \(D_bN=O(x_0^{-3})\). Thus the four errors of (2) after this loss are, in order, \(O(x_0), O(x_0^6), O(x_0^3), O(x_0^3)\). In particular the energy error is still small enough for the weighted norm. A locally constant later integer label avoids differentiating the endpoints here. Overlap maps at label changes are exact.

For the long part the Jacobian of \((f_m,h)\) in \((Y,V)\) has determinant \(Vf_Y-mY^{-2}f_V=-1\), also at \(V=0\). Inverting on scaled compact sets gives \(x^3\) per intercept derivative and \(x^{-2}\) per energy derivative of \((\log x,v)\). Integration of \(x^r\) from the launch to a label on this tail costs \(O(x^{r-3})\) for \(r>3\). In (3) one first gets \(L_0=O(x^3)\), then \(h-h_0=O(x^6)\) and \(a-\alpha=O(x)\). The period defect uses \(E=-M+\kappa h_0+O(bx_0^6)\). Even the differentiated constant \(O(bx_0^3)\) integrates to \(O(b)\).

For variations of the energy defect and \(L_0\) use weights \(x^6,x^3\). The inverse-coordinate feedback from those of \(a,h-h_0\) costs \(x^3,x^4\) respectively. The torque equation has small self-feedback because its input is \(L_0\), and the energy estimate may then use that torque bound. Feedback into \(a,z\) is integrably small. The apparently dangerous \(x^{-2}D_b h_0\) is bounded since \(x\gtrsim x_0\). These estimates close on a high enough tail. For the integer-only continuation a moving launch endpoint costs \(x_0^{-3}\) once, then a fixed-time \(n\) derivative gains three powers on scaled quantities, including \(L_0/x^3\). More generally a term with \(k\) endpoint factors and \(k-1\) time derivatives costs at worst \(x_0^{-3k+3(k-1)}=x_0^{-3}\) relative to the original integrand. The periodic remainder can be chosen to obey this through any fixed order. Induction in the integral equations gives the stated derivative bounds. Tail uniqueness with zero inhomogeneous terms identifies the limits at integer labels with the intercept of P and the \((1/2,0)\) angular input of S. Continuing to a fixed transverse entry is regular. I see no lost rapid-clock factor in §4.

### Hyperbolic passage and the mass derivative qualification

The straightening can preserve \(u\), since \(u\) is already in the incoming stable or outgoing unstable block and its equation in log time is exact. The product forms of the nonlinear terms follow from invariance of both coordinate planes. In the two-ended weighted norm a cross variation in the \(y\) equation carries a factor \(y\), and likewise for \(z\). This is what makes the mixed-boundary contraction and its parameter derivatives uniform. At fixed left time a duration derivative has the differentiated terminal condition \(z_S(S)=-z'(S)\). Use the reversed convention for a fixed right time. Higher derivatives follow by the same inverse with known inhomogeneities.

For incoming propagation the slow exponent must be removed at its current mass. The free normalized matrix has one unit entry and one exponentially decaying entry. Derivatives of the latter only introduce powers of time times a uniform exponential. Perturbed coefficients, with derivatives taken from the appropriate end, have integrable exponential bounds. In the ordered-integral expansion the sum of terms with at least one coefficient at distance \(>K\) from both ends is \(O(e^{-\gamma K})\) times a bounded exponential of the total \(L^1\) norm. Using smooth end cutoffs gives the same conclusion for duration derivatives. The remaining middle propagator tends to the slow projection. This justifies use of a relative \(o(1)\) after extraction of the sharp exponential, which would not follow from the basic weighted contraction alone.

At entry the horizontal residual has a factor \(b\) by the reflection at independent \(A=1\) and \(1-A=O(b^2)\). At the limiting vertical entry a stable horizontal variation would give decay of horizontal shape, contrary to \(\rho\ge1/2,\ Y/u^2\to\ell\). The vertical variation satisfies
\[
 (J_a' y_0-J_a y_0')'=6y_0^3 J_a/(y_0^2+r^2/4)^{5/2},
\]
so the early strict signs persist and the vertical variation is also transverse. Reflection implies that the incoming stable half-orbit transports the slow line to itself. The end coefficient is the signed nonzero \(P\) amplitude on the chosen exit arc. The two matching equations after setting \(S=l^{-1}\log(1/b)+s_0\) have limiting diagonal pivots \(l e^{-ls_0}A_3\) and \(\partial_\alpha A_2\), up to signs. Here \((\lambda(b)-l)S=O(b\log(1/b))\). The opposite reflected arc has the wrong sign. The rescaled central section is a smooth fixed-time or transverse-section map, with energy parameter \(u_{\rm exit}^2 E\). The outgoing radial match has the nonzero \(c\) derivative proved in §2. Thus the localized implicit solutions are unique with the stipulated derivatives. In particular the initial outgoing scale divided by \(b^{1/l}\) has a positive limit independent of the final radial parameter at a crossing.

The transverse outgoing equation is homogeneous along each segment, by collinear invariance. Its normalized free matrix is a rotation, and the two end factors are invertible by integrable coefficients in rotating axes. The constant matrix error is \(O(b)\) over \(S_+=O(\log(1/b))\). The integrated error still tends to zero under fixed powers of \(D_b\) and derivatives in bounded endpoint variables. Differentiating the long rotation itself gives the leading derivative in (7). This yields \(q=1/(2l)\), \(\omega=\nu/l\), log spacing \(6.07178\ldots\) and limiting clock ratio about \(9024.26\).

Here is a check on the stronger interpretation of line 227. Use \(A=1\) to first order, write \(C=a_r^2\), \(x\) for the positive exterior coordinate in this calculation only, and \(S_n=(x-.5)^{-n}+(x+.5)^{-n}\). The equilibrium and transverse log-time determinant are
\[
 C(1+\kappa x^2)=4+2\kappa(1+b/2)S_1,\quad
 Cx/2=(1+b/2)S_2,\quad
 \Delta=(1+\kappa x^2)\left(\frac{4(1+b/2)S_3}{C}-2\right).
\]
Indeed in \((p_y,w_y)\) the first row in \(\sigma\) is \((1+\kappa x^2)(-a_r,1)\) and the second is \((-(1+b/2)S_3-\kappa Cx^2,a_r/2+\kappa a_r x^2)\). Multiply by \(2/a_r\) to obtain trace \(-1\) and the displayed determinant. At zero mass, \(\kappa'=1\), \(C'=2S_1-4x^2\), \(x'=x(1-C'/2)/(2+2S_3)\). Therefore
\[
 \Delta'=x^2(S_3-2)+(1/2-C'/4)S_3-3S_4x',\qquad
 .56567<\frac{\Delta'}{2\sqrt{S_3-9/4}}<.56568 .
\]
The [exact rational test](referee_checks.py) brackets this derivative. Even on the equilibrium, ordinary mass differentiation of a rotation with frequency frozen at \(b=0\) misses a term of size \(S_+\). Restricting the error assertion as above avoids the loss. The proof needs no ordinary mass derivative of that approximation.

## 3. Fixed maxima, and whether a later brake escapes the list (§§6–7)

In the limiting exterior problem \(f_X=2\sum_\pm(X\pm r/2)^{-3}>0\). A difference vanishing at the singular initial end cannot have a second zero while exterior, by the maximum principle applied between its zeros. For a nontrivial difference its absolute value is strictly convex. Equivalently the variation has initial size proportional to \(u^{2+\mu}\) with positive coefficient when the shooting parameter is oriented outward. Consequently \(X_a,X_a'>0\) for positive times of comparison. The exact homothety turns at \(T/2\). A negative difference either loses exteriority or turns earlier. For a positive difference the exterior body is still moving outward at \(T/2\), with \(X>e_*\). Thereafter the increasing arc stays clear of all poles since \(r\le1\).

An escape is obtained from the outward unstable branch by scaling a fixed large shape hit to early ejection. The turning times are strictly increasing with derivative \(-X_a'/f>0\). They cannot end at a finite time by transversality and separation. A bounded increasing orbit is impossible, positive-speed escape is open, and two increasing orbits with zero limiting speed are excluded by the strict increasing velocity difference. This gives a unique boundary parabolic member and precisely one turn at each \(t_j=(j-1/2)T\). The comparison is at fixed binary time, independent of \(a\) at zero mass. For each fixed \(j\) the derivative of the simultaneous-turn equation is \(X_a'(t_j)>0\). At that turn the perpendicular velocity row multiplied by \(X\) is nonzero and pulled back by an invertible transverse flow. This proves the localized fixed-\(j\) cosine law with its derivative, including \(j=1\).

Here is my exclusion audit after the first dip. It matters that S's reduction alone stops at a necessary planar event.

1. If a first exit from the outgoing Euler box occurs at vanishing scale, translate to that exit. The full bounded past forces its limit onto the collinear radial unstable manifold at \(u=0\). The outward sign gives a strict scaled escape. The inward sign reaches the pole. At the latter event the excess of the exterior distance over the moving pole is a positive quadratic in the regularizing coordinate, whereas motion of the pole costs only a cubic. This gives a strict extra dip by finite comparison. In shrinking units the total energy goes to zero and the heavy potential alone forbids a brake truncating any such compact comparison. Applying this to a diagonal sequence gives one common sufficiently early outgoing section. Backward compactness there gives the collinear elliptic ejection. One chooses it early enough to include the whole compact shot interval from homothety through the parabolic member to a strict escape.
2. After the first dip any subsequent strict decrease followed by increase forces another interior minimum. This argument uses strict values at three times and analyticity on the true classical arc. It allows an endpoint brake that might itself be a minimum. At a regular exterior limiting brake \(X''<0\), so the preceding arc must actually increase. At an isolated limiting binary, vanishing relative velocity at a true rest would force vanishing regularized velocity in a chart where collision velocity is nonzero. Neither a heavy binary nor an exterior reflection can hide the brake. A descending reversal at a light-primary pole would cost the extra dip.
3. At high altitude the two radial legs are controlled by \(-3/Y^2\le Y''\le-1/Y^2\) for small mass and large starting height. In the bootstrap the angular data divided by \(d=b^q\) stay bounded. Collinear invariance gives a homogeneous tilt estimate, and the imaginary inner oscillator in apse axes has size \(O(bd)\). With upper height \(B\), integration of the speed bound \(\sqrt{2(1/Y-1/B)}\) gives \(O(D^{-1/2})\) and \(O(D^{-3/2})\) for the integrals of \(Y^{-2}\) and \(Y^{-3}\) on a leg above \(D\). S §2's full-cycle argument gives the latter order also in regularizing time. These small factors close the estimates on both legs, uniformly at the turn. Thus there is at most one high turn. A returning subsequence has an incoming collinear exterior limit with a freely extracted heavy phase. Strict negative scalar acceleration forces it to a pole or a triple in finite time before any possible brake. The same argument after a bounded turn is immediate on fixed exterior arcs.
4. For positive-speed escape use the following direct variant of the cited tests. Take a fixed outward projection \(h\) far out with \(h'>0\), the heavy energy near \(-2\) and \(|R|<3\). As long as \(h\) increases and the separation bound holds, \(e\le E+C\kappa/(h-3)<-1\) by the energy split. This improves \(|R|\le M/|e|<3\). The projected acceleration satisfies \(h''\ge-m/(h-3)^2\), so \(h'^2/2-m/(h-3)\) cannot decrease. A sufficiently late exterior section makes it strictly positive. For §8's positive scaled defect take \(h\) of order \(R_0/\lambda^2\) and speed at least \(c\lambda\), first choosing \(R_0\) large. At a nearby integer label the strict margin persists. Neither argument needs small heavy offsets along the exterior ray. This proves exclusion up to any classical collision, which itself precludes the period.
5. At a returning limiting triple the difference from \(e_*r\) on the last binary arc has at most one zero unless identical. Its absolute value is eventually convex with zero endpoint, hence \(O(t_c-t)\), with bounded derivative by the one-sided slope inequalities. This gives convergence of both the shape and log velocity to exterior Euler. A true candidate cannot stay permanently on the contracting sheet or brake in it. At its exit the rescaled model must have nonincreasing physical radius on every compact continuation. There is already strict prior decrease and every increase would force an extra dip. The shrinking-energy argument again prevents truncation.
6. On this renewed approach the shape energy increases strictly from the Euler value. Bounded position with unbounded energy gives repeated dips by the pole/chord argument of S §6.2. Bounded energy and position force convergence to an equilibrium of higher energy, necessarily Lagrange. A new smaller-scale first exit there has no higher equilibrium available. Taking a fixed late entry first and only then the true exit justifies this second extraction. Unbounded incoming shape gives a regular join by the straight projection bound \(B-2B/3=B/3\) at a large first hit. On departure monotonicity would now imply \(|p|=O(e^{-2\tau})\). Near the origin the vertical equation tends to \(y''+y'+14y=0\). A nonzero solution in real focus coordinates has norm at least \(c e^{-.6\tau}\) eventually and keeps winding. In particular the position alone has that lower bound along a subsequence. The identically collinear option is impossible from Lagrange and stays exterior from Euler, because a square-chart reflection preserves the side of a pole. Collinearity continues uniquely through a regular join. This disposes of a second triple without assuming any particular new scale relative to \(b\).

Thus every omitted family of qualifying brakes approaching \(b=0\) would have a subsequence in a fixed-turn neighborhood or at the parabolic boundary. The latter requires a uniform argument. Fixed-\(j\) implicit function theorems alone would leave a gap.

## 4. Uniform climb, splitting and collisions (§§8–9)

### The high graph and finite turns

For \(t=\log(x_s/x)\) one has \(dt/dn=pvx^3/2+O(x^7)\). Division gives the powers \(4,1,3\) of \(x\) in \(h_t,z_t,(L_0)_t\). The extra variable \(n_0=x^3n\) satisfies a stable equation with rate 3. Its leading source is \(2/(P(E)v)\). Holding \(h/x^2\) in a small fixed interval keeps \(v\) bounded away from zero. The periodic corrections remain small after any chosen finite number of derivatives as discussed above.

On the parabolic trajectory integration of \(h\) back from infinity has Lipschitz cost \(O(x_s^2)\) in the norm for \(h/x^2\). The two angular integrations cost \(O(x_s)\) and \(O(x_s^3)\). The \(n_0\) equation has bounded input cost and small self-cost. Weight that component down first. The resulting contraction proves the graph and its parameter derivatives, including \(h_p=O(x_s^4)\) and \(x_s\partial_{x_s}h_p=O(x_s^4)\). A physical parabolic leg near this graph has \(V^2=2m/Y+O(Y^{-2})\) by radial integration, and hence belongs to the same class on a sufficiently high tail.

For a perturbation \(\lambda^2 w\) of \(h_s\) the four weights in (10) are consistent. The worst input into a smooth coefficient is \(O(\lambda^2/x^2)\). After division by \(\lambda^2\) this leaves \(O(x^2)\) in the energy integrand and \(O(x)\) in the momentum integrand. Both are integrable in \(t\). Direction loses a power, but
\[
 x(t)\int_0^t x(s)^{-1}ds\le 1 .
\]
The time variable uses the exponentially decaying kernel. Thus the energy and momentum estimates have small feedback and the other two have bounded cross input with absorbable self-feedback. Every additional differentiated difference factor costs at worst \(\lambda^2/x^2\le K^{-2}\) on the truncated arc. This proves (10) by induction, including the time derivatives needed for moving boundaries. In particular a claim of \(O(\lambda^2)\) for *direction* at \(K\lambda\) would generally be unjustified. Only \(O(\lambda)\) is needed there.

For (11) convergence of the divided differences on fixed intervals and the two integrable bounds above suffice. At \(x=K\lambda\) the parabolic residues divided by \(\lambda^2\) cost \(O_K(\lambda^2),O_K(\lambda)\). Logarithmic moving-end derivatives evaluate vanishing integrands with bounded \(t\)-endpoint derivatives. In (12) the substitution \(x=\lambda r\) yields the integrable majorant \(Cr^{-4}\), including fixed numbers of derivatives, and an \(O(\lambda^3)\) upper-limit cost. In particular the scaled starting time on the last arc is not zero at \(K\lambda\). The integral in (12) is exactly the time already spent by the limiting orbit coming from zero.

On the remaining compact scaled arc the angular increments have sizes \(\lambda,\lambda^3\). The second is \(o(\lambda^2)\). The limiting mass-\(m\) monopole with energy \(A_h w\) turns at scaled time
\[
 \frac{\pi m}{2\sqrt2 P(E)(-A_h w)^{3/2}},\qquad
 c_p=-A_h^{-1}\left(\frac{\pi m}{2\sqrt2 P(E)}\right)^{2/3}.
\]
The \(w\) derivative of the time is positive and the time derivative of the velocity is negative. This proves the uniform implicit formula and its sign. Conversely scale first by \(|h_s-h_p|^{1/2}\). Positive defect escapes by the projection argument above, zero defect stays parabolic, and negative defect has first-turn time asymptotic to a positive multiple of \(|h_s-h_p|^{-3/2}\). Hence every long first turn lies in the implicit regime and has the unique limiting \(w=c_p\) in the prescribed-time scaling. High physical concavity rules out additional unsampled turns.

At the fixed high apocentre the limiting radial variation gives \(X'X_a'+m X_a/X^2>0\). The graph subtraction costs \(O(X_a/X^3)\) since \(x_s=X^{-1/2}\). At \(b=d=0\) the radial graph is independent of the angular data. Thus \(D_s'>0\) for a high enough fixed section and remains uniformly positive after substitution on the compact phase range. Solving first for the parabolic member, then for the turns, gives the shift \(j^{-2/3} c_p/D_s'\). Differentiating angular momentum on the parabolic graph alone would miss the normal variation \(\mathcal L_h D_s'\) in (13). The submission includes it.

### Strict sign at the parabolic zero

Direct torque differentiation gives (14) in angle and specific momentum. Both coefficients are integrable at infinity, so the limiting fundamental matrix from any fixed regular point exists with determinant one and bounded inverse. Thus \(G_i\) has a nonzero limiting cosine amplitude. At a zero of its limiting row, \(\theta(\infty)\ne0\).

In (15) hold fixed the rotating asymptotic vector at ejection. Holding angle and momentum fixed at a later section would change the initial boundary term. In (6) the initial matching coefficient and the leading duration shift are independent of \(a\). The \(a\)-dependent outgoing end factor transports precisely this fixed input. On differentiating \(\theta'=PH_1,\ H_1'=-K\theta\) the cross terms cancel and
\[
 (\theta H_{1,a}-H_1\theta_a)'=-K_a\theta^2-P_a H_1^2 .
\]
Here \(P_a<0\) and \(K_a<0\) off the discrete binary epochs. Indeed
\[
 K=\frac{3r^2}{2X^3}\frac{1+r^2/(12X^2)}{(1-r^2/(4X^2))^3}
\]
decreases with \(X\) for \(r>0\). A nonzero solution cannot have both components zero. Near ejection the coefficient variation in the normalized transverse equation is \(O(u^\mu)\) in log time. Integrating it with fixed asymptotic input gives the same relative gain in the two component bounds \(O(u^{-1/2})\), \(O(u^{1/2})\). The initial Wronskian therefore tends to zero.

At infinity the linear version of (10) gives \(O(1)\) energy variation and \(O(X^{5/2})\) cycle-time variation at fixed height. Multiplying by the parabolic speed gives \(X_a=O(X^2)\) at fixed time, and the energy identity gives \(X_a'=O(\sqrt X)\). At a zero of the limiting momentum, \(H_1=O(X^{-3/2})\) by the torque tail and \(\theta_a=O(\sqrt X)\) suffices. The fixed-time change to the momentum variation costs \(O(X^{-1/2})\). At zero mass integer labels are fixed physical times, so this also identifies the derivative computed via the interpolated graph. The two integrands at infinity are bounded by \(O(X^{-2})\) and \(O(X^{-1}X^{-3})\) before the \(O(\sqrt X)\,dX\) measure. In particular it is important to impose the angular zero for this endpoint evaluation. The result is
\[
 \theta(\infty)H_{1,a}(\infty)>0.
\]
It supplies exactly the missing nonvanishing in the splitting coefficient. I would not extend this calculation without an endpoint term to a moving finite maximum.

### Uniformity and accumulation

Before composing with the physical launch, keep the incoming divided horizontal data, stable data and energy independent, and solve the vertical matching equation last. This separates the smooth mixed-boundary maps from the \(C^1\) seam. In the physical version one needs a first-order value expansion, uniform convergence of the **unexpanded** first derivatives, and a leading log-\(j\) derivative. No Taylor expansion of the physical launch derivative to first order in \(j^{-2/3}\) is justified by \(C^1\) alone. The mean value formula and first implicit differentiation suffice. Uniform continuity for this use follows from uniform convergence to smooth periodic limiting expressions on the thin end and ordinary compact continuity on what remains. The two opposite rotating inputs at the limiting zeros give a common positive lower bound for \(|B_i|\) there.

Put \(\ell=\log(1/b)\). Near a parabolic zero the simple derivative of \(G_i\) yields
\[
 \ell_{ijk}-\ell_{i\infty k}=j^{-2/3}(d_{ik}+o(1)),\qquad
 j\partial_j\ell_{ijk}=j^{-2/3}(-2d_{ik}/3+o(1)).
\]
Here \(d_{ik}=-B_i/G_i'\) at the zero in log coordinates. Both leading factors reverse sign after half a rotation, giving a single nonzero limiting quotient for each connection. Adjacent log spacings have magnitude asymptotic to \(2|d_{ik}|j^{-5/3}/3\). Relative shifts in \(b\) have the opposite leading sign. The clock has the same expansion with coefficients of size \(Q\asymp b_{i\infty k}^{-3/2}\), because \(\partial_\ell F\sim3F/2\) and the intercept contributes only bounded coefficients. This proves strict eventual monotonicity in both coordinates, uniformly in the late clusters. The limiting clock at the parabolic test can be nonintegral.

For fixed \(j\), the leading cosine and its derivative give one simple zero in each sufficiently late half-wave and none between the selected neighborhoods. For all sufficiently large \(j\), uniform closeness to \(G_i\) in unexpanded \(C^1\) gives the same conclusion on common neighborhoods. The finitely many earlier indices can be accommodated by taking a smaller common end. The solved intercept has bounded logarithmic derivative there, so \(N=F-\alpha\) is strictly decreasing with \(b\) on every branch. Truncating an end can cut through one neighborhood. The conclusion about distinct sequences applies to the large-\(j\) tail. No disjointness assumption between all connections or all small \(j\) is needed.

### Classical collision check

I checked sufficiency separately from the compactness reduction. At an integer hit the orbit launches at an actual heavy apocentre. On the initial high tail S's torque estimate gives the \(cbY^{-3}\) positive part and the \(Cb^2Y^{-3}\) possible negative part. One can take each cycle starting at the actual apocentre in its own axes. The normalized tilt stays in \((1/4,3/4)\), and the oscillator differs from the radial reference by a small amount, with imaginary component \(O(b^2)\). Every prefix of such a cycle contains a uniformly positive proportion near the initial maximum in regularizing time, where the multiplier is bounded below. The weight changes by a bounded factor per cycle. Thus \(H>0\) after launch on this tail. S (4) gives the positive divided limit on the rest of the fixed incoming arc. The constraint \(2\Im(\bar U U_\sigma)=-\kappa H\) excludes a heavy collision. The two saddle charts have \(u>0\) and separated shapes. On the rescaled middle compact piece the only possible heavy collision would approach the join, where the rescaled light momentum is bounded away from zero. All light-primary distances have strict margins in that chart. Near the join the radial separation \(|U|^2\) has positive second regularized derivative at the limiting minimum, so the maximum indexing does not acquire an extra small maximum there.

For a finite or infinite limiting top normalize \(\theta=1,\ H_1=0\) there. When the first intervening pericentre at \(T\) is reached on the climb, the estimate \(t\le\pi X^{3/2}/4\) follows by integrating \(X''\le-2/X^2\) backwards. It gives \(X(T)\ge R=2^{2/3}\). The displayed exact formula for \(K\) gives \(K<2.2 X^{-3}\) above \(R\). The lower speed \(2\sqrt{1/X-1/B}\) up to the top \(B\), with \(1/B=0\) allowed, gives
\[
 \int P\,dt\le R^{-1/2},\qquad \int K\,dt\le 2.2R^{-3/2}.
\]
The product \(2.2/R^2<1\) excludes a first backward zero of \(\theta\). Indeed until then \(0<\theta\le1\), \(H_1=\int_t^{\rm top} K\theta\,dt>0\) and \(1-\theta\) is bounded by the product. This handles all fixed intervening pericentres, including their limits along \(j\to\infty\). There are none for \(j=1\).

A lower bound on limiting \(H_1\) uniform up to a moving top would be false. For a pericentre receding to high altitude, use instead the nonzero normalized direction at a fixed high apocentre from the parabolic zero, and the \(O(Y^{-1/2})\) bound on its remaining change. In apse axes of the next maximum, the radial inner solution has an \(O(bd)\) angular error in regularized variables on the cycle, and the light direction changes by \(O(dY^{-2})\). The exact torque in S (1) uses
\[
 |D_+|^2-|D_-|^2=2 Z\cdot R+(1-A)|R|^2/M .
\]
At positive normalized angle from the exterior ray the product of the two leading projections gives a negative multiple of that angle times the squared radial separation after division by \(dY^{-3}\). On the opposite exterior ray both projections change sign. The uniform error \(O(b+d+Y^{-1})\) need not be small relative to the leading term *pointwise* at pericentre. Integrate with the regularizing multiplier on the minimum-to-maximum half-cycle and on every subsequent complete cycle. The weighted squared separation has an integral bounded below on each. Their torque integrals are strictly negative for large starting height and small mass. Summing backwards from \(H=0\) rules out zero at the suspected pericentre. The argument takes place on the regularized orbit before concluding it is classical. Light-primary clearance on exterior compact arcs and on the high arc is immediate from the strict exterior and height bounds.

This covers all possible hidden collisions by subsequences. The strict radial signs on the approach, one transverse central dip, increase in the outgoing chart, strict concavity near the terminal turn and the high estimates give exactly the requested passage count. The launch seam itself is never an integer hit.

## 5. Counting (§10)

### Fixing the domain before choosing the determinant

First use the physical \(C^1\) family on some common end. For each connection and parabolic index \(k\) let \(B=b_{i\infty k}\) and \(Q=N_{i\infty k}\asymp B^{-3/2}\). Beyond a uniform \(j_0\) the clock is strictly monotone towards \(Q\) at distance \(O(Qj^{-2/3})\). For any cut \(J\ge j_0\) the early indices cost \(O(J)\) and the rest have at most \(O(1+QJ^{-2/3})\) possible integer values, each attained at most once. The choice \(J\asymp Q^{3/5}\) gives \(O(Q^{3/5})\) per cluster and the weaker \(O(\epsilon^{-9/10})\) bound. In particular every compact subinterval of this end has finitely many physical hits, since only finitely many clusters and early zero neighborhoods meet it.

Choose \(b_0\) strictly inside this end. Now fix \(\eta\), choose the finite determinant size and reserve enough derivatives for it, and only then choose the interpolation order, high sections, smaller thin end and large-\(J\) threshold. A discarded band up to and including \(b_0\) costs a finite constant by the physical argument. The same is true of a finite number of boundary clusters. Early **maximum indices** on the remaining end cost \(O_\eta(\log(1/\epsilon))\) by (7) when summed across \(k\). This order of operations removes any dependence of the advertised domain on the accuracy.

On the smaller end use the smooth integer-only continuation and its own \(B,Q,k\). At integer launch and terminal labels it reproduces all exact section data. By the local uniqueness already proved every required physical hit occurs in this list. No identification of the noninteger zeros of the two continuations is necessary. Monotonicity and the same coarse argument hold also for the new list. For \(j>Q^{3/2}\) the distance to \(Q\) is bounded, so even when \(Q\) is extremely close to an integer this tail costs \(O(1)\). Retain dyadic \(J\le Q^{3/2}\), allowing a last block to extend past the cutoff.

### Smooth limiting curve and determinants

On \(1\le t=j/J\le2\), (13) and the simple parabolic zero applied to the variable \(J^{2/3}(\ell_b-\ell_B)\) give the limiting function \(d_{ik} t^{-2/3}\) up to an error tending uniformly to zero in any preassigned finite \(C^r\) norm. Use one or more spare derivatives for divided differences of the angular equation in \(\ell_b\). The lower bound for the simple derivative persists over the compact set of phases. Powers of \(t\partial_t\) control ordinary derivatives on this interval. A fixed index shift costs \(O_r(J^{-1})\) in the scaled power. After composing with the clock, the normalized function of (17) is \(\gamma_k t^{-2/3}+o_{C^r}(1)\), with \(|\gamma_k|\) bounded above and away from zero. The two separate limits here are uniform large \(J\) on a sufficiently thin end for that order, and nondegeneracy as the clusters become thin. There is no requirement that \(J\) increase with \(k\) beyond a common threshold.

For the downward closed monomial set of the submission I get
\[
 D=3U+2V-6,\quad S=3U(U-1)/2+V-3,\quad R=V(V-1)+3(U-2).
\]
Equality of two exponents \(i-2h/3\) requires a difference \(m(2,3)\) with nonzero integer \(m\). The componentwise larger pair would have \(i\ge2,\ h\ge3\), impossible. For any initial list of \(p\) distinct powers \(\alpha_a\) the Wronskian is
\[
 \left(\prod_{a=1}^p\gamma_k^{h_a}\right)
 t^{\sum_a\alpha_a-p(p-1)/2}\prod_{a<b}(\alpha_b-\alpha_a).
\]
The falling-factorial polynomials in its rows are monic. For fixed \(D\) all these determinants have uniform positive absolute lower bounds on \([1,2]\). The bounds can be very small as \(D\) increases. Only after fixing \(D\) is uniform \(C^{D-1}\) convergence used. Dividing by the nonzero first function and differentiating reduces the initial Wronskians to the next larger old ones divided by the corresponding powers of the first function. Rolle induction gives nonsingular evaluation at *every* \(D\) distinct nodes. Merely having the full Wronskian nonzero would not establish this assertion on the whole interval.

At integer pairs the determinant in \(j,N\) is therefore a nonzero integer. Translating the ordinate by any constant is triangular with unit diagonal because all lower \(h\) at that \(i\) occur. Factoring out \(J^S M_1^R\) and taking successive row divided differences on an interval of length \(s\) bounds its magnitude by
\[
 C_D J^S M_1^R s^{D(D-1)/2},\qquad M_1=QJ^{-2/3}.
\]
The remaining entries use only derivatives through order \(D-1\). Intervals shorter than the implied minimum span contain at most \(D-1\) hits, one possible ordinate for each \(j\). This yields the claimed \(O_D(1+(J^S M_1^R)^{2/[D(D-1)]})\). If the inferred span exceeds the whole block, the additive constant is essential.

### A single choice works for both counts

The paper's optimization is correct. For \(u=\log J/\log Q\), \(v=1-2u/3\), the limiting homogeneous quotient is \((3uU^2+2vV^2)/(3U+2V)^2\). The minimum is \(uv/(3v+2u)=uv/3\), whose maximum is \(1/8\) at \(u=3/4\). Endpoint ratios are limits. The finite-list argument is sound.

A shorter check avoids ratios at endpoints entirely. Choose \(U=2n,V=3n\) for **both** counts. Then
\[
 D=12n-6,\quad S=6n^2-3,\quad R=9n^2+3n-6,\quad
 S-\tfrac23 R=1-2n<0.
\]
Write \(a_n=2R/[D(D-1)]\to1/8\), \(c_n=2(V-1)/(D-1)\to1/2\). The \(J\)-power is already nonpositive for each finite \(n\). The real count per block is at most \(O_n(1+Q^{a_n})\) uniformly. The number of blocks is \(O(1+\log Q)\). The \(Q\)'s increase geometrically within each family because the log spacing tends to \(\pi/\omega\). For a hit with \(b\ge\epsilon\), cluster comparability gives \(Q\lesssim\epsilon^{-3/2}\). The limiting exponent in \(1/\epsilon\) is therefore \(3/16\).

For the arithmetic coding let \(a,z,c\) be the short leg, long leg and hypotenuse. Then \(a^2=(c-z)(c+z)\ge c\), hence \(b\ge X^{-1/2}\) when \(c\le X\). In lowest terms put
\[
 u_b=(1+A)/b=(c+z)/a=p/r .
\]
The vector \((2pr,p^2-r^2,p^2+r^2)\) is proportional to the triple. No odd prime divides all three entries and the common divisor is two exactly when \(p,r\) are both odd. Thus \(p\le\sqrt{2X}\) and \(r=bp/(1+A)\le b\sqrt{2X}\). This includes short odd legs. Primitivity and the sorting convention make the representation by shape injective. The crude substitution into the real bound gives \(3/32\).

For the improvement, \(B\partial_{\ell_B}u_B=1+A+B^2/A\to2\) and the higher log derivatives times \(B\) stay bounded. The same power limit holds with ordinate \(u_b\), translated by \(u_B\) and scaled by \(M_2=B^{-1}J^{-2/3}\). The same Wronskians work, even for \(M_2<1\). Clear each row of the original determinant by its actual \(r^{V-1}\) before applying integrality. Translation still has determinant one. The product of costs is at most \((C B\sqrt X)^{D(V-1)}\) on a block containing a hit. Consequently the bound per block is
\[
 O_n\big(1+J^{2(1-2n)/[D(D-1)]} X^{c_n/2} B^{c_n-a_n}\big).
\]
This also checks the three limiting powers \(1/12,1/8,1/2\) before substituting for \(M_2\). The paper's range \(B\gtrsim X^{-1/2},\ J\lesssim Q^{3/2}\lesssim X^{9/8}\) is valid on relevant blocks. The exact negative power above eliminates the need to absorb a finite-\(n\) error in the \(J\)-exponent.

* For \(B\le X^{-4/9}\) use \(c_n>a_n\). The exponent in \(X\) is at most \(c_n/18+4a_n/9\to1/12\).
* For \(B\ge X^{-4/9}\) apply the real count to the **same smooth clusters**. The exponent is at most \(2a_n/3\to1/12\).

In particular one can choose \(n\) so the excesses of \(3a_n/2,\ c_n/18+4a_n/9,\ 2a_n/3\) over their respective limits are all less than \(\eta/2\). Fix that \(n\) before any large-\(J\) or thinness threshold. At most logarithmically many clusters and blocks in each variable remain. Their factors, and the early fixed-index contributions, fit the remaining \(\eta/2\). The constants need not be effective. The determinant is an upper-bound argument even if the true integer set is empty.

### Limits of the arithmetic conclusion (§11)

Rational \(b\) makes \(F\) algebraic. For a primitive triple, \(A,b\) are both rational and \(F^4=Y_0^6(M/m)^2/16\) is rational. An integer translate of \(F\) then has degree at most four. The condition is equality with the solved intercept in the chosen lift. A degree bound by itself cannot test that equality, and no arithmetic class for the intercept follows from solving the regularized ODE. The rounding example in §11 works even for a relative error small with one log derivative, since the geometrically spaced terms allow disjoint bumps of fixed log width. Neither the strict Wronskian sign nor monotone accumulation supplies a lower bound for integer hits.

### Independent checks and reproduction

[referee_checks.py](referee_checks.py) uses exact rational arithmetic for the inequalities, monomial sums, distinct powers, shifts and denominator tests. For \(j=k^3\) with consecutive \(k\) starting at 128, I took \(Q\) equal to the square of their least common multiple, giving deliberately dense exact pairs \(N=Q\pm Q/k^2\) on one block. I also tested \(5/3\pm1/k^2\) with rational clearing, and a resonant two-column failure. Determinants at 6, 18 and 30 distinct nodes passed for both signs. An exhaustive check through \(c=1600\) found 254 primitive shapes with both possible common factors represented. These are consistency tests. The Wronskian argument covers arbitrarily close real nodes. See [check output](referee_checks.log).

From this directory run the following commands with assertions enabled. The replay uses a local copy to preserve the supplied files.

~~~sh
sh referee_replay.sh > referee_replay.log 2>&1
sh referee_run.sh
python3 -B referee_summary.py > referee_summary.log
python3 -B referee_checks.py > referee_checks.log
~~~

[Replay script](referee_replay.sh) and [independent build script](referee_run.sh) use the local compiler. [Summary script](referee_summary.py) checks contiguous accepted cells and reports the rounded ranges. In the detailed independent log, “split” and “refine” denote discarded parent attempts. Only accepted children and separately tested endpoints are used. The replay's renamed unused main warning is harmless. The arithmetic assumptions for both certificates are round-to-nearest binary64, gradual underflow, correctly rounded square root and the supplied strict floating-point flags.

## Verdicts by result

| Result | Verdict |
|---|---|
| §1, phase and exact release test | **Accept** on a sufficiently thin fixed end with the classical convention. NOTE's analytic initial annulus fails at the collision seam. |
| §2, four one-dip transverse connections | **Accept, computer-assisted.** The global cover is complete. All four brackets independently pass. No Lagrange return or additional pole shot survives. |
| §§3–4, interpolation and arrival | **Accept.** First derivatives for the projected physical phase, prescribed finite orders for the integer-only continuation. |
| §5, saddle matching | **Accept with the mass derivative qualification.** The logarithmic law, scale and phase used later are supported. |
| §§6–7, all fixed maxima and completeness | **Accept** with the exterior projection estimate given above and the reviewed earlier reductions. |
| §§8–9, uniform climb and angular splitting | **Accept.** One localized curve per maximum, strict endpoint sign at a parabolic angular zero, nonzero \(j^{-2/3}\) displacement and eventual \(j^{-5/3}\) spacing. |
| §9, classical sufficiency at integer hits | **Accept.** The integrated torque argument is needed for minima near a receding turn. |
| §10, fixed maximum | **Accept** the logarithmic upper bound per connection, also for any fixed finite union with the corresponding sum. |
| §10, unrestricted real and primitive counts | **Accept** \(O_\eta(\epsilon^{-3/16-\eta})\) and \(O_\eta(X^{1/12+\eta})\), inheriting the computer-assisted inputs. |
| §11, arithmetic conclusions and the finite numerical claim | **Accept the stated limitations.** Algebraicity of \(F\) supplies no exact clock translate. A first finite zero, an actual integer hit, universal nonperiodicity and an all-maxima logarithmic bound are **unproved**. |

