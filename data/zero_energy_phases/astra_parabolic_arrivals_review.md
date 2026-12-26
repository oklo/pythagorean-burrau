# Adversarial referee report on *Parabolic arrivals in the rectilinear Sitnikov problem*

**Recommendation — accept with a correction to the saddle certificate and minor clarifications.** I found no fatal defect in the stated theorems. I found a specific invalid step in the new check of a result of P. I repaired it and reran the computation. The distinction between two height conditions is essential.

| Condition on the regular infinite crossing sequence | Conclusion supported by the proofs |
|---|---|
| Eventually \(H_j>H_*\), for one sufficiently large fixed cutoff | Length zero and dimension \(<1\). Its dimension is **strictly greater** than \(3/5\). |
| \(H_j\to\infty\) | Dimension **exactly \(3/5\)**. |
| Bounded heights, or unbounded heights with a bounded subsequence | Each class contains a set of dimension \(>3/5\). The measure of either whole class remains unresolved here. |

These conclusions concern the intercept on the incoming curve. For example, the fixed-cutoff counterexample to a \(3/5\) upper bound uses actual first arrivals and a finite alphabet of sufficiently long flights. The distinction is correctly made at lines 7–11 and 192 of [the submission](SUBMISSION.md).

I used [P](astra_escape_intervals.md) §§2–4 for the analytic ends, the collision mechanism and countability, P §8 for the area argument, and P's qualitative small-mass transfer and sampling results as reviewed in [R2](astra_second_referee.md). I checked how these inputs are used. I did not recertify P's large numerical windows. They are unnecessary here. Line references without another file name are to the supplied `SUBMISSION.md`. All work was local and offline.

## Findings by severity

* **FATAL — none found.** In particular I could not produce an arc of identity surviving the fixed-label continuation, a loss of exponent at a finite tangency, or a resonance or vanishing twist in §9.
* **REPAIRABLE — §1, line 75 and `saddles.py` lines 17–23.** On step 17320 of the minus branch, the alleged lower bound on the potential difference is positive where the true minimum is zero. Insert the second minimum in the recursion. [Corrected code](saddles_corrected.py) and [log](saddles_corrected.log) certify the same required inequalities. P's own rule includes the minimum.
* **MINOR — §2, line 83.** Two long neighboring flights exclude escape on the compact window in question. The words “no escape on the sequence” would be false as a global assertion. A finite-word example below shows why the local qualification matters.
* **MINOR — §§6–8.** Keep the common coordinates, deterministic hit counts and comparison assumptions in any abbreviated statement of §7. The proof gives no union theorem over arbitrary orbit-dependent groupings. Likewise the length conclusion uses P's area input. The area-preserving linear algebra alone gives a graph and comparison result.
* **MINOR — reproducibility.** The supplied directory lacks `ZERO_ENERGY_STABLE_CURVES.md`, `tangent_growth.c`, `return_map.py`, `shoot.py`, `shoot.log` and `elliptic_check.log`. `single.py` refers to `REPORT.md`. I could check the self-contained claims of §6 and reproduce the second elliptic run, but cannot authenticate the descriptions of the absent files. No proof below depends on those descriptions.

## 1. One crossing, including the numerical margin

### Existence, ordering and the analytic parameter

At a fixed regular launch, restrict “escape” and “turn” in the shooting argument to the **initial outward leg**. While still outward, \(0<y(s)\le vs\). For \(v\le1/2,\ s\le1\), \(g\ge2/(1/2)^{3/2}>4\). With \(S=\sin(2s)\),
\((y'S-yS')'=(4-g)yS\le0\), so \(y'(\pi/4)\le0\) if the solution gets that far without turning. A nonzero height at a cusp is harmless. P §8 supplies the opposite open set of large launch speeds for each fixed \(r(t)>0\). The two disjoint open sets cannot exhaust the positive speed interval. The remaining outward leg tends to infinity with limiting speed zero by P §2.

For \(y_2>y_1>0\) the derivative of \(y_2'y_1-y_1'y_2\) is \(y_1y_2(g_1-g_2)>0\). Starting from distinct ordered velocities the ratio is increasing, so ordering cannot first fail, and both legs cannot have the same leading parabolic asymptote. The larger speed compared to a parabolic one stays outward since the comparison derivative is positive. A smaller speed cannot give a hyperbolic leg, which would eventually overtake the parabolic one.

For \(J=\partial_v y\), \((J'y-Jy')'=(f_y+g)Jy\), with
\(f_y+g=6y^2/(y^2+d)^{5/2}>0\). Start with \(J/y\to 1/V(t)\) and use the same first-failure argument. This unbounded variation cannot be tangent to the parabolic family, whose position variation at fixed physical time decays like \(s^{-1/3}\). Transport to a fixed late section is nonsingular. Vary the regular launch phase in the analytic \(\psi\) clock, then use the implicit function theorem there. This avoids differentiating the forcing through a translated binary cusp in physical time.

### The weight in lines 37–59

Integrating \(2f\) in height from infinity bounds \(y'^2\) between \(4/\sqrt{y^2+1/4}\) and \(4/y\). The upper speed gives \(y^{3/2}\le3s\). The lower speed gives
\[
 s\le \tfrac12\int_0^y (\eta^2+1/4)^{1/4}\,d\eta
 \le \tfrac y2(y^2/3+1/4)^{1/4}.
\]
The second inequality uses concavity in the argument of the fourth root. The right side increases. [The rational check](check_connection.log) gives positive slack in \(s^4-(y/2)^4(y^2/3+1/4)\) at all three submitted tests, even using \(.785<L\) for the last. In particular \(2(.354)^2=.250632>1/4\).

For the divided difference at time \(s+t\),
\[
 A+g(x)=\frac{y(g(y)-g(x))}{x-y}>0,\qquad
 f_y=\frac{2(2y^2-d)}{(y^2+d)^{5/2}} .
\]
On the diagonal use \(f_y+g\) as above. Both arguments are above .354 from \(s_0=.15\) on, so \(A\ge0\) there. It can have the opposite sign earlier. With boundary values \(1,0\) at \(s_0,M\), the maximum principle for \(\partial_s^2-A\) gives uniqueness and \(0\le w_M\le1\). Convexity and the right endpoint imply decrease. The initial slopes are bounded below by integrating twice on \([s_0,s_0+1]\) for \(M>s_0+1\), and above by zero. A subsequential limit therefore exists on compact intervals. A zero in the interior would be a double zero. Thus renormalization at \(L\) is legitimate.

Put \(W=w'x-wx'\). Then \(W(s_0)<0\) and \(W'=(A+g(x))wx>0\) wherever \(w>0,\ s>0\). Going backwards on the positive component gives \(W(s)\le W(s_0)<0\). A left zero at \(s>0\) would have \(w'\ge0\), a contradiction. At zero itself \(W(0)=-w(0)V(t)<0\). All coefficients extend there for each fixed regular \(t\). Consequently \(w/x\) decreases on \((0,s_0]\) and
\[
 w(s)\ge w(s_0)x(s)/x(s_0)\ge s/s_0 .
\]
Monotonicity on the tail gives \(w\ge1\) from \(s_0\) to \(L\) and \(w\le1\) afterwards. No monotonicity of \(w\) before \(s_0\) is needed.

For \(D=x-y\), integrate \((wD'-w'D)'=w(f(s+t,y)-f(s-t,y))\). P's two intercepts give \(D=O(s^{-1/3})\), and both speeds go to zero. The weight and its derivative are bounded on the tail by convexity and decrease. The left endpoint enters with a minus sign. Since \(f_d=3y(y^2+d)^{-5/2}\), the sign and factor 3 at line 57 are correct.

### Forcing asymmetry and constants

Here \(T=2L\). On the circle the separation of \(s-t,s+t\) is \(2b\), and \(d'=-\sin\psi\cos\psi\), extended continuously by zero at the cusp. This proves the global bound \(b\). On the first half-cycle the folded arguments in increasing order are
\[
 |s-t|,\qquad \min(s+t,2L-s-t).
\]
Reflecting either argument \(s\) or \(t\) about \(L/2\) just reflects this interval about \(L/2\). Reduced to \(s,t\le L/2\), the endpoints are \(|e-b|,e+b\). The length is \(2\min(e,b)\) and the central tent height is \(\max(e,b)\). The chords from the centre to the endpoints give area at least \(eb\), including the case of a straddled tent peak.

Write \(q=t(\psi)\). For \(\psi\le.43\), \(q\le\psi\) and \(1-2(.43)^2/3>.87\). From .43 to \(\pi/4\) the sine product increases from at least \(.43-2(.43)^3/3>.87L/2\). For \(p=\pi/2-\psi\le\pi/4\), \(L-q=\int_0^p\sin^2 u\,du\le p^3/3\) and \(\sin(2p)/2\ge2p/\pi\ge .87p^3/3\). Integration proves the factor \(.87be\). The positive part outside the integration mesh can be dropped.

For \(F(y)=y/(y^2+1/4)^{5/2}\), the derivative has the sign of \(1/4-4y^2\). The lower height test at .10 is essential to substituting the **upper** height in this decreasing factor. `single.py` lines 6–10 take correct fourth powers. Lines 11–23 round roots upwards. Lines 27–34 use the lower weight, the smaller tent endpoint with shortened base .785, and the right-endpoint upper height. The upward cube-root rounding reduces \(F\), and the extra upward square-root rounding reduces it again. All terms are nonnegative, so integer truncation rounds down. I reproduce \(0.07723108405343\) after division by \(3b\). Independently [check_connection.py](check_connection.py) floors the square root of a rational **squared summand** after an integer Newton bound on the height. It gives \(0.077231085259544180\) on the same mesh and \(0.077600754487658694\) on a finer one.

The absolute tail after that division is bounded by
\[
 \int_L^\infty y^{-4}ds\le
 \tfrac12(1+1/(4y_L^2))^{1/4}\int_{y_L}^\infty y^{-7/2}\,dy
 =\frac{(1+1/(4y_L^2))^{1/4}}{5 y_L^{5/2}}<.070 .
\]
This uses \(y_L>1.54\) and the **lower** speed. It verifies the margin for every \(0<t<L\).

An explicit uniform estimate strengthens the last step. For \(|t|\le.1,\ 0\le s\le.1\), \(|s+t|\le.2\) implies \(|\psi|\le.25\) by \(t(.25)\ge.25-.25^3/3\). Thus \(d>.21\) and \(|A|\le4/(y_{\min}^2+d)^{3/2}<42\), with \(y_{\min}=\min(x,y)\). On \([.1,L]\), concavity gives \(y_{\min}\ge1.54s/L>1.95s\), hence \(|A|\le.54s^{-3}\). On \([L,L+1]\), \(0\le w''\le4/1.54^3\), giving \(-w'(L)<1+2/1.54^3<1.55\) by positivity at \(L+1\). Integrating backwards and using Gronwall with kernel bounded by \(\sigma |A(\sigma)|\) gives
\[
 w(0)\le(1+1.55L)\exp\!\left(\int_0^L \sigma|A(\sigma)|\,d\sigma\right)<350.
\]
The integral is at most \(1083/220<5\). The rational check uses \(e_{\rm Euler}<11/4\). Since \(b=t\) near zero, the comparison proves
\[
 V(t)>V(-t),\qquad V'(0)\ge 3(.07723-.070)/(2\cdot350)>0.00003 .
\]
This requires no differentiability of the choice of weight in \(t\). Reversal gives the incoming graph and the two slopes at zero have opposite signs.

### Collision input and the defective extra check

In P's notation put \(\ell=\sqrt3/2,\ G(x)=x^2+2/\sqrt{x^2+1/4}\). On the descending branch \(x=\ell-d\), \(G-11/4\) has minima at **both** \(d=0\) and \(d=2\ell=\sqrt3\). The latter lies strictly inside \([1.7320,1.7321]\). At the interior minimum the value is exactly zero. Line 20 of `saddles.py` uses \(5444687019/10^{18}>0\) on this step. This is a counterexample to the lower-extremum rule implicit in the script. It invalidates the justification of that Euler lower step using P's stated argument. It does not show that the printed terminal speeds are wrong.

The only required change, after line 20, is

```python
if sign == -1 and j*j <= 3*10000**2 <= (j+1)**2:
    m = 0
```

The maximum at zero is already covered. The grid truncation of \(\ell\) costs less than 40 units by \(|G'|<40\) here. The integer square root brackets the denominator at the truncated grid point, and the two floored summands cost at most two units. The initial minimum is exact. On a step with corrected extrema \(m,M\), monotonicity gives the lower increment \(h\sqrt{2(L_{\rm old}+m)}\), while the maximum derivative satisfies \(D^2\le2(U_{\rm old}+hD+M)\). The code rounds the positive upper root and the two increments in the proper directions. The signed final subtraction allows for the truncation of \(x\). The [corrected run](saddles_corrected.log) gives
\[
 -.542704<v_+<-.542520,\qquad -.030651<v_-<-.030407.
\]
This proves P (9). The endpoint correction changes the logged upper endpoint of the negative speed.

I also checked the use of P §3.3 with finite initial states. The limiting prefix must be nontrivial, and the approximants regular at the limiting triple epoch. At a fixed late entry the converging states off the stable manifold have diverging exit times. Compactness of the exit points gives a nonstationary local unstable branch on \(u=0\). P's rescaling at \(d=10\) only needs this entry convergence. The last \(1/3\) of model time changes the speed by at most \(1/96\) while \(|z|\ge8\), a self-consistent bound. The signed scaled speeds at zero are respectively below \(-1\) and in \((0,1/5)\), disjoint from their time reversals. Thus the outgoing model cannot approach a Lagrange saddle. A bounded similarity solution winds into the focus and an unbounded one passes a strict escape test. Each fixed finite test transfers at a time tending to the singular epoch. Reversal gives the corresponding statement for prescribed finite pasts. No identification of which branch escapes is used.

## 2–4. Compactness, transmission and the upper bound

### Central window

If the gap difference is \(n\) the elapsed time differs from \(nT\) by less than \(T\). P (6) gives the rise time bound \(H^{3/2}/3\). Sturm comparison with constant \(2/(H^2+1/4)^{3/2}\) bounds the whole duration by \(\pi(H^2+1/4)^{3/4}/\sqrt2\). These bounds are uniform in the phase. On the descending side the time from the maximum to a fixed \(R_0\) also diverges, by the same upper speed bound. Thus both turns really recede from the central passage.

At the inward \(R_0\) hit the speed squared is at least \(4[(R_0^2+1/4)^{-1/2}-(4R_0^2+1/4)^{-1/2}]\) once \(H>2R_0\). The increasing inward speed bounds the remaining time by \(R_0\) divided by this lower speed. After translating the central label to zero there is a compact set of hit times and states. On each fixed backward segment the limit goes out in reversed time, stays above \(R_0\), and has nonpositive monopole energy. A finite stop would force a transverse turn. A bounded monotone limit would have acceleration bounded away from zero. Hence the past is parabolic.

A first limiting triple on any fixed forward segment is impossible by the preceding collision alternative. On such a segment there can eventually be at most the central zero, and a strict escape test there would prevent the next prescribed return. Regular continuation now puts a zero at the limit of the central zero times, necessarily off the binary cusps. The next turn recedes too, so the future is parabolic by the same energy and monotonicity argument. Section 1 identifies the limit uniquely. Applying this extraction to any sequence violating a prescribed window tolerance proves uniformity. The infinite incoming leg in §5.1 satisfies the same argument.

**Counterexample to a global reading of line 83.** Solve the finite system of §4 with \(v_0=0\), two symbols \(n,n\), and small fixed \(u_2>0\). The same contraction solves for the four remaining coordinates for all large \(n\). The middle zero has both required large gaps, yet the final outward speed is strictly above parabolic and the orbit escapes. Replace the phrase by “no member sufficiently far along the sequence can pass the strict escape test on this fixed window.” This is all the proof needs.

Transport through \(\pm B\) is analytic and invertible in state by the \(\psi\) equations. At a transverse crossing the change from crossing phase and speed to fixed-time state is nonsingular, with absolute area factor equal to the crossing speed. The two parabolic level functions thus have independent differentials by §1. In the chart \((X_+,u)\) the \(v\)-direction at fixed \(u\) must change \(X_+\), and likewise for \((X_-,v)\) and \(u\). The incoming immersion follows from P's \(y_a>0\) on the far tail, finite flow and transversality. On a small interval of \(v=0\) the orbit has no earlier zero, by the remote monotone leg and the compact negative core. This last fact is needed for the lower bounds.

### The two-ended problem

The potential has derivative \(f\) and strictly positive second derivative on the retained high region. Its tangent extension is decreasing, convex and nonnegative. With fixed endpoints the kinetic term is coercive and strictly convex, and the Euler solution is strictly concave, hence stays above the lower endpoint. Any real high solution satisfies the same variational equation and is unique. A bounded maximum on arbitrarily long arcs would give a fixed negative upper bound on acceleration, forcing an unbounded midpoint height by comparison with a parabola. For large \(D\) the maximum is therefore interior. Integrating between \(h\) and \(H\) bounds the speed squared by constant multiples of \(1/h-1/H\), with upper constant 4. The substitution \(h=H\xi\) gives order \(H^{3/2}\) on **each** side. All constants can be uniform for endpoints in a fixed compact subset of \((2,\infty)\). At fixed starting height two distinct outward parabolic speeds are impossible since \(f_y>0\) while high and a positive initial speed difference would never decrease. This also identifies subsequential limits for real high endpoints away from the particular height \(R\).

For the complex argument keep time real. With \(q=f_y(t,h_0)\asymp h_0^{-3}\) and zero endpoint data, the inverse applied to \(qb\) has norm \(\le\|b\|_\infty\). Compare each rotated real part with the two constants \(\pm\|b\|_\infty\). Homogeneous endpoint extension has the analogous norm bound. On a fixed sup ball the divided nonlinear remainder has Lipschitz constant \(C\rho/R\) since \(|f_{yy}|\le Ch_0^{-4}\) on the continued branch. Choose this below \(1/2\), then take endpoint increments below half the radius. These choices are independent of flight time. One can recover \(h'(0)\) from \(h(1)-h(0)-\int_0^1(1-t)f(t,h(t))dt\), and similarly at the right. This proves uniform boundedness and holomorphy of the speeds. Real convergence on open rectangles determines every subsequential normal limit by the one-variable identity theorem twice. Cauchy gives derivative convergence on smaller discs. Repeating at compact real endpoints or taking a finite cover gives the bounded \(X\)-derivatives needed later.

For transmission, shrink once so \(\Re Q>0\). Until a possible zero,
\[
 (|J|)''=(\Re Q)|J|+
 \frac{(\Im(\bar J J'))^2}{|J|^3}\ge(\Re Q)|J|.
\]
The unit initial slope precludes a later zero. Thus a real lower bound for the fundamental solution with coefficient \(\Re Q\) gives a complex upper bound for \(1/J(D)\). Endpoint variation with values \(0,1\) is \(J/J(D)\), proving the reciprocal formula. The reverse inequality is needed only on real arcs.

I get the same exponent by checking the weighted error at both ends. The integrated force differs from the monopole expression by \(O(h_0^{-3})\) in speed squared. Up to \(H/2\) the relative factor is bounded below, and inverting the speed adds errors \(O(h_0^{3/2}/H+h_0^{-3/2})\) to \(ds/dh_0\). Hence
\[
 s=h_0^{3/2}/3+O(1+h_0^{5/2}/H).
\]
The time to \(H/2\) is at least a fixed multiple of \(D\). On \(1\le s\le c_0D\), \(h_0\asymp s^{2/3}\), allowing constants for the endpoints. The bounded complex displacement costs \(O(h_0^{-4})\) in \(Q\). Thus the three terms bounding \(s|\Re Q-4/(9s^2)|\) are of orders \(s^{-2},D^{-2/3}s^{-1/3},s^{-5/3}\). Each has bounded integral. On the middle region use concavity between the two \(c_0D\) positions to get \(h_0\asymp D^{2/3}\). The remaining weighted integral is bounded too.

For the real positive fundamental solution \(j\), \(j\le sj'\) implies \(j'\le\ell\le4j'/3\) and \(j/\ell\le s\) with \(\ell=j'+j/(3s)\). Direct differentiation gives line 146 including the coefficient \(4/9\). Integration gives \(\ell,j'\asymp s^{1/3}\), then \(j\asymp s^{4/3}\). At the midpoint the two products in the absolute Wronskian **add** since the inward derivatives have opposite physical signs. Each is of order \(D^{4/3+1/3}\). Evaluation at the other endpoint gives exactly the left terminal value. This proves (3.1), including its uniform complex upper bound. Using growth from only one end would miss a factor \(D^{1/3}\).

### Coding and pulling back

Reflection at the next core makes the incoming outward-in-reverse velocity the negative of the high arc's terminal derivative, as required in (4.1). Both right sides tend to zero in \(C^1\) on a slightly smaller fixed closed polydisc. Implicit differentiation indeed gives numerators \(bY_{u'}\) and \(c_1 X_v\) after cancellation, over the displayed determinant tending to one. The real lower bound uses the nonvanishing derivatives from the core. Shrink the disc first and increase \(N\) second. The sequence operator then has row sums below \(1/5\) in sup norm, including the equations using prescribed \(v_0\). Its iterates are holomorphic in \(v_0\) and converge uniformly. The inputs from the next graph stay in its interior. For two tails with sup distance \(d\), their two \(U\)'s differ by at most \(d+|\Delta U|/10\). This yields the factor \(C_2n^{-5/3}\) on the **complex** disc. Real matching gives a genuine orbit for each word. Strict concavity between positive high endpoints precludes a hidden intervening zero.

For \(d_0>3/5\), choose \(N\) so the sum of the \(d_0\)-powers of the factors is below 1. The length-\(j\) countable cover has total \(d_0\)-cost at most \((2r_0)^{d_0}\) times the \(j\)-th power of that sum. Its maximum diameter tends to zero. This estimates the family of graphs in sup distance. Projection of an arbitrary tangency set would require further work, supplied at lines 184–190.

1. Fix a central absolute label, all past labels including multiplicity and orientation, and one entire future word for the **identity test**. If the scalar equation holds identically near a qualifying point, membership with this prescription persists on a neighborhood. The core includes both time directions. Every member has the same finite count on any fixed union of complete gaps, and no member can pass the strict escape test. On compact sets of intercept lifts the incoming tail is uniform.
2. At a finite endpoint of the maximal interval, a first triple, including one in the remote future at any **fixed** time, contradicts the collision alternative. Thus every fixed finite segment is regular. Zeros persist by simplicity and cannot slip across binary gap boundaries, since \(z\ne0\) there. Applying this to each finite prefix gives the full prescribed itinerary at the endpoint. There is no need for uniform continuation up to infinite time.
3. The two adjacent large gaps put this limiting central state inside \(r_0/4\), strictly inside the imposed \(r_0/2\) chart. In particular analytic extension is available across the supposed endpoint. The identity theorem and the real graph construction extend membership. The entire lifted line is impossible since for \(a-kT\) sufficiently large P's uniform tail still has \(z<0\) throughout the specified gap. A first gap preceding the coded tail can always be reserved by starting one crossing later.
4. At an order \(l\) root use a common rational interval and lower bound \(c\) for \(|E_\omega^{(l)}|\) throughout that interval, with a fixed local arrival chart. For two qualifying graphs and roots \(a,b\),
\[
 c|a-b|\le |E_\omega^{(l-1)}(b)-E_\omega^{(l-1)}(a)|
 \le C_l\|\phi_\omega-\phi_\nu\|_\infty .
\]
The first inequality uses constant derivative sign. The second uses \(E_\nu^{(l-1)}(b)=0\), compact bounds on the prefix and Cauchy estimates at \(v(b)\). This includes \(l=1\). On a piece the root is a Lipschitz function of the graph. There is no \(1/l\) loss. The countable decomposition uses finite labels, charts, intervals, orders and bounds. It does **not** take a union of null sets over individual infinite words.

With \(d_0=4/5\) the rise-time estimate supplies a fixed \(H_*\) forcing the necessary gaps. For divergent heights every increased \(N\) is eventually admissible, so one can send \(d_0\) down to \(3/5\). No single finite \(N\) makes the series converge at \(3/5\).

## 5. Lower bounds, first returns and return phase

### Separation and measures

At time \(D_n\) on any longer flight there is at least \(T\) of flight on either side for large \(n\). The limiting rise over \(T\) from \(R\) is positive on both ends by reversal. Choosing \(\delta\) smaller than that rise and shrinking endpoints first, the two interior heights at distance \(T\) from the ends are at least \(R+\delta\). Concavity gives the same lower bound between them. At fixed \(X_j\) the gap of the longer orbit thus exceeds the shorter upper comparison at that same height by at least \(c n^{-5/3}\), by integrating (3.1) over a fixed positive interval. Moving the shorter comparison to \(X_n\) costs at most \(C|u_j-u_n|\) at common \(v\). Thus \((1+C)|u_j-u_n|\ge c n^{-5/3}\). This works even if the two symbols are adjacent.

At a common prefix symbol the lower Lipschitz estimate in \(U\) follows from the nonzero real derivative of constant sign. The two evaluations of the tail graphs differ in argument by at most \(|\Delta U|/10\), so \(|\Delta U|\ge h/1.1\) for infimum separation \(h\). Iteration proves (5.1) uniformly down to \(v=0\). The incoming \(u\) coordinate there is bi-Lipschitz on a sufficiently short closed interval, and the first prefix maps into it for \(N\) large.

* For the growing alphabets the separation thresholds decrease. For \(d_{k+1}\le d<d_k\) the negative log mass bound grows as \(k\log k+O(k)\), and \(-\log d_{k+1}=(5/3)k\log k+O(k)\). The one-level offset causes no change for \(s<3/5\).
* For a finite alphabet choose \(M\) at \(s=3/5\) by divergence, then increase \(s\) slightly by continuity. The probability through \(k\) is at most \(P_{k+1}^s\). A ball centred on the support with radius in \([c_3M^{-5/3}P_{k+1},c_3M^{-5/3}P_k)\) sees just that prefix. Arbitrary intersecting intervals are covered by such centred balls up to a constant. Bounded flight times bound heights. Increasing \(N\) **before** choosing \(M\) forces every height above any prescribed finite cutoff by the upper time comparison. This gives the fixed-cutoff counterexample described at the start.
* The forced dyadic indices cannot be first mismatches. Omitting their probability factors costs \(\exp(O((\log(k+2))^2))\) while \(P_{k+1}\le 2^{-k-1}\). This is absorbed by any loss from \(s\) to \(s'<s\). Taking \(s'>3/5\) gives the claimed oscillatory example.

### First arc and duration

Reversal gives first-crossing data \((t,V(-t))\) with an unbroken incoming past for every regular \(t\). The map between this graph and the intercept is locally analytic with nonzero derivative by P's tail immersion and the transverse change of section. Two crossing times in the same open gap for the same phase would be first times differing by a multiple of \(T\), hence equal. The image is connected and open. A proper open arc with countable complement misses exactly one point, and the full circle is impossible by the local inverse and injectivity. P Theorem B gives the countable complement since failure to reach a regular first zero means collision. The ordering in §1 gives strict first-leg escape for \(t<0\), parabolic escape at zero, and a turn for \(t>0\).

Uniformly in nearby \(X\), truncate the \(D_j+T\) flight a period early. Its height there is between \(R+\delta\) and \(R+2T/\sqrt R\) for large \(j\), by reversed convergence and the speed bound. The velocity increment is the integral of \(\partial_Y p_{D_j}\) between \(R\) and that height. Summing both bounds in (3.1) gives \(p(X)-p_{D_n}(X,R)\asymp n^{-2/3}\). A smaller positive speed deficit keeps the orbit above the comparison arc for \(D_n\) and forces an eventual turn by comparison with the parabolic graph while high. The subsequent triple possibilities cost countably many phases. Conversely arbitrarily long first returns must have their first core near the connection by the compactness proof. Once \(H>4R\), the time below \(2R\) on either end is uniformly bounded by the speed gained between \(2R\) and \(4R\). Thus at an epoch \(B+D_n\) with \(D_n=t/2+O(T)\) a return lasting more than \(t\) is still above \(2R\), forcing the upper deficit bound. The offset from first zero to \(B\) is bounded. Taking \(D_n\) longer than \(t\) for the lower bound and changing coordinates by \(u\) proves the two-sided duration tail. It concerns first **returning** excursions, with elapsed time measured from the first crossing.

### 5.2. Jacobian and local phase law

The comparability \(b_D\asymp D^{-5/3}\) alone would leave an unknown density. I checked the extra logarithmic derivative argument as follows.

Let \(J_R'(D)=-1\) in physical time. For \(Z=\partial_Y J\), the derivative of \(Z'J_R-ZJ_R'\) is \(f_{yy}W_D JJ_R\). The endpoint terms are \(Z(D)\) and zero. Since \(b_D=1/J(D)\), this gives the negative sign in line 247. Here \(W_D=J/J(D)\) is convex and \(0\le W_D\le t/D\). Also
\[
 G_D=(J'/J-J_R'/J_R)^{-1}\le\min(t,D-t).
\]
The two logarithmic slopes add in absolute value. The integrand is bounded by \(C(1+\min(t,D-t))^{-5/3}\) since \(f_{yy}=O(h^{-4})\). The \(X\) version uses the endpoint solution bounded by \(1-t/D\). It gives the same uniform bound for the logarithmic derivative.

Split at the midpoint before taking limits. The left integrand vanishes on fixed intervals. On the reversed right, \(J_R\to j\) and \(W_D\to w=\partial_Y y\) by endpoint derivative convergence. The identity \(G_D=J_R W_D\) gives the two powers of \(w\) in the limit. The common integrable tail on each half gives uniform convergence in the compact endpoint ranges. P's complex tail estimate gives \(w\asymp (1+s)^{-1/3}\) and
\[
 \partial_Y w/w=a_{\rm in}''/a_{\rm in}'+o(1)
\]
by the chain rule, since the second intercept derivative divided by the first tends to zero. The reversed parabolic position grows with the incoming intercept, so \(a_{\rm in}'>0\). With \(w(0)=1\) and \(j'(0)=1\), the Wronskian \(jw'-j'w=-1\) gives exactly the two negative Green terms of line 264 for the decaying second derivative. Indeed \(j=w\int_0^s w^{-2}\) grows like \(s^{4/3}\), and \((j/w)\int_s^\infty |f_{yy}|w^3=O(s^{-1})\). Thus the limiting logarithmic derivative is \(a_{\rm in}''/a_{\rm in}'\), proving (5.3).

The increment in the telescoping argument for \(\delta_n\) now has \(X\)-derivative \(O(n^{-5/3})\). The moving upper endpoint costs at most one times the endpoint integrand by the convex variation bound. In the interior use \(|\partial_X b|\le Cb\). Uniform summation proves \(|\partial_X\delta_n|\le Cn^{-2/3}\). This differentiated estimate matters for multiple contacts.

P Theorem B precludes a speed deficit identically zero on a neighborhood after a fixed prefix. On a returning side of order \(l\), roots must lie in a band \(x\asymp n^{-2/(3l)}\). Constants with slack give opposite signs at its two ends. Throughout that band the contribution of \(\delta_{n,X}X'\) relative to \(s'(x)\asymp x^{l-1}\) is \(O(n^{-2/(3l)})\), hence the root is unique. Implicit differentiation gives \(x'_n<0\) and \(|x_n'|\asymp n^{-1-2/(3l)}\). Relative variation of \(x_n\) is \(O(1/n)\). Thus the denominator of line 284 has vanishing relative variation, and integrating (5.3) at fixed \(X\), with the uniformly bounded \(\partial_X\log b_D\) for the small movement of \(X\), gives
\[
 |x'_n(Y)|=c_n a_{\rm in}'(Y)(1+o(1))
\]
uniformly. Uniformity in a moving family of prefixes has not been established.

The left endpoint \(x_{n+1}(Y_0)\) belongs to this same \(n\)-parametrization by truncating the longer arc. Its height tends to \(Y_1\), and periodicity gives exactly one period in intercept between \(Y_0,Y_1\). These adjacent intervals exhaust the side near zero. Normalized length therefore tends to uniform intercept measure, including the moving endpoint. The outer incomplete interval costs \(O(1/n)\) of the scale of the neighborhood. Compact subarcs of strict parabolic-input escape persist for the actual inward states by finite continuation to a strict test. Their lengths approximate \(T-|K|\) by P Theorem B. This proves (5.2) by summation, including the reflected side. It is a one-sided upper density bound on survival. Equidistribution of these projected phases alone would not prove equality for survival.

## 6–7. Forward graphs and holonomy

The flattened coordinates \(x=Y_f(a)\), \(s=\) inward speed excess have unit absolute area Jacobian relative to fixed-time state. The conversion from \(a\) to \(x\) is locally bi-Lipschitz. At a crossing the unsigned flux is \(dt\,d(v^2/2)\), with sign chosen consistently. P §8 gives a Borel set of infinite crossings of **zero area** on the \(s>0\) side, by the disjoint signed-hit images and finite returning flux. In particular almost every horizontal slice has a null section. If a positive-outer-length family of bases had lower Lipschitz projections onto every small positive slice, the projected subsets of those sections would have positive outer length. No measurable choice of the family is required. The direction of absolute continuity matters. The integral of the indicator of the complement of a nowhere dense fat Cantor set is strictly increasing and Lipschitz yet sends that set to a null set, as claimed.

I checked the following steps in (7.1)–(7.3). Use common area coordinates for compared points, with translations of the same lifts permitted.

* In the moving frame the upper triangular diagonal entries are \(u_{j+1}/u_j,u_j/u_{j+1}\). Acting on \(n_j/u_j\) contributes \(b_jU_{j+1}/(u_ju_{j+1})\) in the expanding direction. This cancels the first term of the negative shear tail. Then \(\det(U_j,V_j)=1\) and \(|V_j|\le u_j^{-1}+u_j\sum_{i\ge j}|b_i|/(u_i u_{i+1})\le V_j^*\). The two coefficient bounds by determinants hold without an angle assumption.
* Write \(w_j=Q_j u_j\) here. On a ball of weighted radius \(r\), Taylor's formula bounds the difference of the nonlinear errors by \(r B_j w_j^2\|d-\tilde d\|_w\). After division by \(w_n\), the \(j<n\) sum costs at most \(r\sum_{j<n} B_j u_{j+1}w_j^2\) times that norm. The other sum has the extra factor \(Q_{j+1}/Q_n\le1\). These estimates imply the stated \(2rL_*\) bound. The derivative difference estimate replaces \(r\) by the weighted difference of the base sequences, which gives Fréchet differentiability even on the infinite sequence space. The chosen \(r,|s|\) make the ball invariant, keep it inside all domains and give differentiable contraction. Subtracting (7.2) at consecutive steps recovers the orbit with the correct signs of both error components. At index zero the second coordinate is \(s\), with tangent \(V_0\) at zero.
* The stopping index must be the **later** first threshold crossing. At the centre attaining that index, \(h<\epsilon Q_j\) for every \(j<n\), while **both** \(Q_n\)'s are at most \(h/\epsilon\). This remains true for plateaux and arbitrarily large jumps. For \(j<n\), the induction bound places both comparison points within \((2|s|+2\epsilon)w_j<\rho_j\). Transporting an additive error from \(j+1\) to \(i\ge j+1\), then dividing by \(u_i\), costs at most \(2Q_{j+1}u_{j+1}\) per unit error. Multiplying by the Taylor bound and summing gives \(8(|s|+\epsilon)L_*\) in units of \(h u_i\). It closes (7.3) for small uniform \(\epsilon\). At the last step use \(h u_n<\epsilon Q_{n-1}u_n\le\epsilon W_*\) on the cylinder. Taking this and the shadow radii well below the injectivity radius fixes a common lift. There is no need for a lower bound on \(Q_n/Q_{n-1}\).
* The other centre's tangent error satisfies the same transport estimate with forcing at most \(4B_j h u_j^2\), since at level zero the centres are within \(2h u_j\) and the trial tangent has length at most \(2u_j\). Substituting \(h<\epsilon Q_j\) gives \(8\epsilon L_*\) in units of \(u_i\). In particular \(\tilde u_n\le1.1u_n\). Changing level costs at most \(2|s|(Q_n u_n+\tilde Q_n\tilde u_n)\le4.2|s|h u_n/\epsilon\). Even after the two errors of \(0.1h u_n\), \(|s|\le\epsilon/100\) leaves more than \(0.7h\) of the initial separation at the other level. The \(h\ge\epsilon\) case uses the uniform \(Q_0\) bound directly.

Thus the two-sided Lipschitz comparison, countable exhaustion by bounds and the null conclusion follow. If blocks are used, one needs a common grouping on each comparison piece or the stated synchronization up to the comparison time. An uncountable choice of independent block schedules, each giving a null set separately, would not justify that last exhaustion. Consecutive Sitnikov hits pose no such problem.

For the exponential test the worst exponential rate in the nonlinear sum is \(3\lambda_+-4\lambda_-+2\delta+o(1)\) in log per step. The strict inequality in line 350 makes it negative, and \(Q_j\) dominates the linear tail by the slack \(\delta\). Both \(R_*\) and \(W_*\) are finite. The polynomial choice yields a linear tail \(O((1+j)^{1-2p})\) and nonlinear summands \(O((1+j)^{2-p})\), summable for \(p>3\). Neither rate test follows just from growth of an operator norm.

## 8. Isolated high flights and compact hyperbolic limits

For (8.1) the change in \(X\) on the proposed interval is \(O(A n^{-5/3}\sup|X'|/g)=o(n^{-1})\). The discrepancy at the centre is \(O(n^{-5/3})\) uniformly in the target height on the chosen compact interval. The derivative of the discrepancy has the sign of \(s'(a_*)\) and magnitude \((1+o(1))g\) by the bound on \(\delta_{n,X}\). A fixed large \(A\) brackets all targets. The resulting inverse derivative has magnitude comparable to \(\ell\) by (3.1). Period translation allows the high interval to contain a compact positive-length escape subarc. Its inverse therefore takes a fixed fraction of each shrinking neighborhood. This contradicts density. Fixed errors work when chosen small compared with the uniform constants. The limitation is the lack of such prefix control at arbitrary oscillatory returns. For the example of line 360 the inverse length of the top half is \(j^{-1}\log(2/(1+e^{-j}))\), which goes to zero.

### Testing the compact hyperbolic argument against tangencies

1. **Past obstruction.** A folded crossing state has a unique previous crossing if one exists, by backward integration with fixed orientation and taking the nearest previous zero. A precompact tail with closure in the regular domain has a compact two-sided invariant omega limit by taking subsequences one step earlier. On an analytic arc in a lifted chart, the prescribed finite parabolic past is locally an analytic test at a fixed earlier, high epoch. The prescribed count accounts for all previous zeros so a nearby member must already be on its first leg there. At an interior endpoint, a first backward triple is excluded by reversed collision compactness, the uniform count and absence of strict backward escape. The prescribed earliest gap prevents loss to time \(-\infty\). Simplicity and nonvanishing at the binary epochs preserve all finite hits. The limiting leg before the earliest zero cannot turn at a finite time by transversality, and strict escape is open. Thus it is parabolic, and analytic continuation extends membership. This proves the observation at line 393. Fixing only a count would leave the loss-to-infinity issue.
2. **Uniform analytic graphs.** On the compact invariant limit select a block with the stated strict diagonal margins in unit splitting frames. The angle lower bound controls changes of frame. There is an inverse on a neighborhood by injectivity, local invertibility and two-sided invariance. Compactness gives a finite collection of analytic charts for each block, including its intermediate hits. Nearest frames need only be close up to signs at consecutive blocks, which follows by uniform continuity after thinning the tube. The derivative estimates on complex balls follow by continuity on smaller charts. For the scalar horizontal solve the input derivatives have absolute values \(\le1/10,.001\), and in the second row the sum is bounded by \(.001+.1+.00001\). The horizontal iteration is self-mapping because the central linear term has modulus \(>10\) and the residual has small derivatives. The sequence contraction gives uniform holomorphic graphs. For two points on a graph the tail sup difference from index \(i\) is at most their vertical difference there, since every other coordinate is bounded by a third of that supremum. Hence the vertical differences decay at least as \(3^{-i}\). Reverse the construction on the limit for unstable graphs.
3. **Excluding identities.** A late centre close enough to the limit has a stable graph intersecting an unstable graph through a nearest limit point, by complementary small slopes and the common sizes. An identity of an arrival subarc with the stable graph would give the whole connected local stable arc the prescribed finite past by step 1. Its point on the unstable graph has infinitely many past crossings. These facts contradict uniqueness. This argument is stronger than merely invoking hyperbolicity. An abstract incoming separatrix could itself be stable.
4. **Transverse arrivals.** A tangent off the stable line has a nonzero horizontal summand plus a contracting summand. The horizontal cone expands uniformly and is mapped strictly inside itself. After entry this gives \(u_{j+k}\ge c\mu^k u_j\) with \(\mu>1\), using compact bounds for the intermediate steps and their inverses. Consequently \(C\sup_{i\ge j}u_i^{-2}\asymp u_j^{-2}\) dominates the linear tail, and the nonlinear series costs \(O(\sum 1/u_j)\). A harmless decreasing factor such as \(1+2^{-j}\) can ensure strict decrease of \(Q_j\). Section 7 applies to the ordinary consecutive hits.
5. **Real comparison across a stable family.** Choose common first axes and a common short vertical interval. In the first centre's successive frames stop a positive horizontal separation at the first block \(k\) attaining \(\delta\). Before then the secant is in the horizontal cone by the averaged derivative estimates and grows at least twofold. Its endpoints remain inside the chart since the first point shadows the centre and the separation is small. The last step has bounded overshoot, absorbed by the original choice of \(\delta\). The other level differs at each endpoint by \(O(r3^{-i})\) in those same frames, including at \(k\). Choose \(r\ll\delta\), so its separation at \(k\) is comparable to \(\delta\). Its secants also start horizontal and stay in the cone. The two averaged matrices differ by \(O(r3^{-i})\) from the common second derivative bound. For the slope recursion the absolute derivative is at most \((|a||d|+|b_1c_1|)/(|a|-|b_1|)^2<1/2\). The sum of the slope discrepancies is therefore bounded. Since the log horizontal factor is uniformly Lipschitz in slope and matrix, the product ratio is bounded above and below independently of \(k\). This proves comparability at the initial levels. In particular an intersection at one level and positive separation at another is impossible.
6. **Counting high-order contacts.** Work with a fixed immersed analytic arrival chart \(x=\gamma(y)\) on a short interval. An order \(l\ge2\) is finite by step 3. For two contacts \(h\) apart Taylor expansion gives \(O(h^l)\) graph difference at the first point. Step 5 spreads this bound to the common real interval. On an inner interval use \(m>l\) nodes at spacing \(d=h^{l/m}\). Uniform analytic derivative bounds give interpolation error through order \(m-1\) of size \(O(d^m)\) in the values. Inverting the fixed Vandermonde matrix bounds the derivative difference of order \(l-1\) by \(O((h^l+d^m)d^{1-l})=o(h)\). The exponent exceeds one by \((l-1)(1-l/m)>0\). Yet a common positive lower bound on \(|(\gamma-\phi)^{(l)}|\) throughout the interval forces at least \(ch\) at the second contact in derivative \(l-1\) of the first difference. The second difference has that derivative zero there. This contradiction gives separated contacts on each localized piece. Local immersion converts the count back to intercepts.
7. **Countability of choices.** A single tube can be chosen thin compared with the graph sizes already fixed. The argument only needs tails remaining in it and unstable graphs from the original compact set. For a compact set contained in an open tube there is a positive distance to the complement. Containment is therefore open in the Hausdorff metric, and the space of nonempty compact subsets of the section is second countable by finite approximations from a countable dense set. Take a countable subcover of the relevant compacta. Precompactness guarantees eventual containment. Within each tube finite initial patches, countably many starting indices, local arrival charts, orders, nested rational intervals and rational lower bounds suffice. There is no tacit union of measure-zero sets over all possible limits.

For a specified hyperbolic periodic orbit, sufficiently late convergence locks the itinerary to one of finitely many phases of its period by disjoint neighborhoods and continuity. Uniqueness of the sequence solution places the point on that phase's stable graph. Its analytic intersections are isolated by the same past obstruction. The countability assertion follows. An invariant disc around an elliptic point excludes arrivals even in its interior by backward uniqueness, so such a point cannot be an accumulation point.

Both examples in lines 415–441 pass their intended tests. In the Hamiltonian example the reciprocal speed is \(x^{1/2}/\sqrt2+O(x^{-3/2})\) at infinity and the speed is asymptotic to \(-\sqrt2 x\) near zero. In the return-map example integrating the outward and inward legs gives the displayed \(\tau\), whose derivative is of order \(|E|^{-5/2}\). The two shears cancel on each strip, the target energies separate the strips, and indefinite survival forces \(\xi=0,\ \theta\in C\). The return maxima go to infinity while the orbit revisits radius 1. The cuts and the separate initial channel are essential qualifications. Neither example contradicts the Sitnikov conclusions.

## 9. Elliptic island

### Audit of the submitted program

I read [elliptic.py](elliptic.py) through the entry point. The following covers the implementation in source order. I reproduced the [default run](ref_elliptic.log) byte for byte and also ran [160 steps, order 18](ref_elliptic_160.log). Both pass.

| Lines | Check |
|---|---|
| 1–15 | The debug guard is effective even with assertions disabled. The raw constructor accepts integer grid endpoints at scale \(S=10^{50}\). Formatting is separate. |
| 16–31 | Addition of an integer scales it by \(S\). Negation reverses endpoints. Integer products handle sign. Four corner products followed by floor and negative floor enclose arbitrary real products. |
| 32–45 | The integer divisor must be positive. For an interval divisor the same-sign assertion excludes zero. Reciprocal endpoints \(S^2/u,S^2/l\) are in the correct order even for negative divisors. Reverse division is used with integers. Positive square roots are enclosed by integer roots of scaled endpoints with one extra upper unit. `mag` is an upper absolute bound in grid units. Shared zero and unit are never mutated. |
| 46–49 | The next term after index 49 is positive and at most \(1/(101\cdot5^{101})<10^{-50}\). Per-term interval division accounts for all earlier rounding. \(8\arctan(1/5)-2\arctan(1/239)=\pi/2\). |
| 50–61 | The two spatial indices run by increasing total degree. All decompositions appear once. The base power is \(1/(q\sqrt q)\), protected by positivity. |
| 62–73 | Ordinary time coefficients of \(c,s\) have the right signs and divisors. `s.append` uses `c[n]`. The \(r=c^2\) convolution is purely temporal. The \(r^2/4\) term enters only the constant spatial coefficient of \(q\). |
| 74–79 | In \(2q{\cal E}p+3p{\cal E}q=0\) a \(q\)-index of degree \(k\) contributes \(2(m-k)+3k=2m+k\). Isolating degree-zero \(q\) yields the implemented negative sum over all other indices divided by \(2m q_{000}\). Every referenced power coefficient has either smaller time order or the same time order and smaller spatial degree. No discarded high spatial term can feed back into a retained one. |
| 80–83 | The auxiliary convolution is \(rz\). The integrated coefficients of \(rv\) and \(-2rzp\) have divisor \(n+1\). Ordinary coefficients already contain factorial denominators. |
| 84–90 | Flattening and rebuilding use the same ordered keys for position and velocity followed by the two clock components. Column extraction respects that order. |
| 91–101 | Trial paddings are in grid units. `jets(B,1)` bounds the full finite jet vector field. The integer floor plus one exceeds each worst displacement for the entire positive step. Strict containment and positivity of the denominator imply existence and enclosure by first exit. The 40-try limit can abort but cannot certify a failed attempt. |
| 102–117 | Tables are reset for each call. Initial nonconstant entries are exactly the identity for the jet run. The denominator check holds on the trial tube, including uncertainty in \(c\). Repeated factors may widen but still enclose. At each step either \(z>0\) or \(v>0\) on the whole tube. In the second case \(z\) is increasing from a nonnegative left endpoint since \(r\ge0\) and is positive except at the terminal instant. This induction excludes an extra zero. |
| 118–126 | Orders \(0,\ldots,M-1\) use the initial box. The coefficient of order \(M\) uses the whole tube, enclosing each component's Taylor remainder at some intermediate point. Horner evaluation includes \(h^M\). The clock endpoint test is a consistency check. |
| 128–138 | The two calls inside assertions really execute with the debug guard. They bracket the zero. The closed-bracket run bounds the derivative and height at every speed. Deleting both constants is valid **at the root** in centred source and target coordinates, since the target is fixed by \(R_1\). |
| 140–157 | Complex boxes implement rectangular arithmetic and conjugation. Squared moduli can suffer dependency overestimation. All used inversions clear the real interval nonzero checks. Real intervals return `NotImplemented` where the complex reverse operation is required. |
| 159–171 | The polynomial product and successive powers compose all monomials of total degree at most three. All substituted coordinate changes have zero constant, so cubic truncation is valid. |
| 172–183 | At degree \(n\) the unknown contributes just the linear matrix of \(P_1\) times the new homogeneous pair. The residuals are \(A-a,-B-b\). The signed adjugate solve uses the **exact** determinant one of the half flow. Applying \(-R_1\) negates only the first component. |
| 184–194 | Trace, eigenvalue with positive imaginary part, eigenvector \((1,\beta)\), and projection \((g-\bar\beta f)/(\beta-\bar\beta)\) agree. The upper right entry is near \(-5.593\), safely nonzero. The folded trace avoids \(2,-2,-1,0\), all possible resonant traces through order four. |
| 195–205 | The initial horizontal coefficient is zero before the identity is explicitly added. The quadratic divisor is \(\lambda^i\bar\lambda^j-\lambda\) for old coordinates equal to new plus \(h_2\). The other component conjugates **and swaps** indices. As the new quadratic vanishes, \(h_2\) evaluated on the new map produces no cubic. The selected \(2,1\) entry is the resonant one, and division by \(\lambda\) matches the stated convention. |
| 206–210 | Both the imaginary-part inequality and real-part inclusion are tested. Inclusion of zero is a consistency check, insufficient by itself to prove exact vanishing. The analytic area argument supplies that fact. The entry point selects the stated defaults or the specified repeat. |

The half flow preserves area by zero spatial divergence in the analytic clock. Reversal about the binary collision gives \(R_1 P_1^{-1}R_1\) for the second half. The certified terminal zero velocity thus implies \((0,-v_*)\) at \(T\), with the second half positive by reflection. Odd symmetry gives period \(2T\) and the unfolded trace \((\operatorname{tr}DF)^2-2\). The fixed-time to crossing conjugacy is local, analytic and nonsingular by the positive crossing speed and the absence of any additional zero. I find no lost sign or phase factor.

### Independent validated computation

[check_island.py](check_island.py) shares no code with the submission. I used a rational clock, dyadic midpoint-radius arithmetic, four univariate directional variations through the **whole** forcing period, and two complex linear systems in the original real coordinates. There is no \(\pi\) enclosure, clock oscillator, multivariate power recurrence, inversion of the half-flow jet or polynomial composition routine in this check. It uses the bracket to locate the orbit. Endpoint signs, derivative on the entire submitted interval, regularity, matrix and twist are recomputed.

For a forward variable \(\sigma\) going from 0 to 1 on each half, take \(u=\tan(\psi/2)=\sigma\) on the first and \(u=\tan((\pi-\psi)/2)=1-\sigma\) on the second. Then
\[
 r=\left(\frac{1-u^2}{1+u^2}\right)^2,\quad
 k=\frac{dt}{d\sigma}=\frac{2r}{1+u^2},\quad
 z_\sigma=kv,\quad v_\sigma=-2kzq^{-3/2},\quad q=z^2+r^2/4 .
\]
Time increases on both halves. With \(B=-2kq^{-3/2},\ P=z^2/q\), the first three ordinary coefficients of the velocity field in a displacement of \(z\) are
\[
 B(1-3P),\qquad B(z/q)(15P-9)/2,\qquad
 (B/q)(-3+30P-35P^2)/2 .
\]
For directional position coefficients \(a,c,h\), the velocity variations are \(f_1a,\ f_1c+f_2a^2,\ f_1h+2f_2ac+f_3a^3\). Initial directions are \((1,0),(0,1),(1,1),(1,-1)\), all higher terms initially zero. At the half join only the base velocity is set to its proved root value zero. All variations pass through unchanged. Negate the final directional coefficients to fold the map.

The dyadic unit is \(2^{-152}\). For product centres \(m,n\) and radii \(a,b\) in integer units the unscaled error is at most \(|m|b+a(|n|+b)\). Integer accumulation before the right shift and two units of padding cover product or convolution rounding. Positive reciprocals and square roots use directed integer endpoints. The time series engine solves \(xy=1\) and \(y^2=x\) by isolating the next coefficient. Each step first bounds the field over the whole clock interval and a padded state ball. The speed times the step must be strictly inside every padding. The coefficient of remainder order is then enclosed by restarting the same recurrences anywhere in this tube, while all lower orders use left data. A direct sum of integer-divided terms encloses the endpoint by Taylor's theorem. All assertions use integer bounds before decimal display.

Write the folded Taylor expansion as \(Mx+B_2(x,x)+B_3(x,x,x)\) through degree three with symmetric multilinear terms. Polarization gives \(B_{2,12}\) from the difference of the two diagonal data divided by four. For cubic directional values \(C_x,C_y,C_+,C_-\), the mixed entries are
\[
 B_{3,112}=(C_+-C_--2C_y)/6,\qquad
 B_{3,122}=(C_++C_--2C_x)/6.
\]
With eigenvector \(e=(1,\beta)\) and projection \(\pi_e(v)=(v_2-\bar\beta v_1)/(\beta-\bar\beta)\), my calculation solves
\[
 (\lambda^2 I-M)h_{20}=B_2(e,e),\qquad
 (I-M)h_{11}=2B_2(e,\bar e).
\]
It evaluates
\[
 D=\bar\lambda\,\pi_e\!\left(3B_3(e,e,\bar e)+
 2B_2(e,h_{11})+2B_2(\bar e,h_{20})\right).
\]
This is the resonant solvability condition of the vector conjugacy equation. The unknown cubic change cancels after projection, providing a check on the quadratic signs and multiplicities independently of the author's complex composition.

Both [192 steps per half, order 18](check_island.log) and [240 per half, order 20](check_island2.log) prove the following rounded-out bounds. The repeat uses the same independent implementation.

| Quantity | Enclosure or test |
|---|---|
| Initial root \(v_*\) | \(2.10616942577295217<v_*<2.10616942577295219\) |
| Terminal velocities at these endpoints | \((-2.780,-2.771)10^{-17}\) and \((2.480,2.489)10^{-17}\) |
| Terminal height at the root | \((0.84851746086142786,0.84851746086142794)\) |
| Terminal speed derivative on the original bracket | \((2.62999541304,2.62999541312)\) |
| Minimum \(q\) on all step tubes | \(>0.2455\) |
| Folded trace | \((-1.820056692866665,-1.820056692866610)\) |
| Real part of \(D\) | \((-1.56,1.56)10^{-9}\) |
| Imaginary part of \(D\) | \((-0.196189092,-0.196189088)\) |

The interval signs prove existence and the derivative proves uniqueness **in the given bracket**. The trace bounds prove ellipticity of the folded and unfolded maps. For the analytic area claim, after cubic normalization the map is \(\lambda w(1+D|w|^2)+O(|w|^4)\). Its Jacobian has quadratic defect \(4\Re D\,|w|^2\). In the invariance equation for the smooth positive density the angular mean of the rotated quadratic density term cancels the unrotated one. Thus \(\Re D=0\). A constant eigenbasis rescaling changes the magnitude of twist by a positive scale, and the unique quadratic normalization and resonant projection ensure nonvanishing in canonical coordinates. The classical elliptic fixed-point form of Moser's theorem used at line 486 applies. Invariant Jordan curves give two-sided invariant discs within the regular chart, Lyapunov stability and positive area of bounded states. This yields no positive incoming length.

## 10. Exact rests and sampling

For a classical period from labelled rest data, time reversal and periodicity give a brake at half the period. In the restricted problem a regular simultaneous rest would reflect the incoming parabolic past into a finite-crossing parabolic future. It cannot occur on a member of \(K\). Near a binary collision the inner regularized velocity has magnitude near one, which also excludes a hidden limiting brake there.

Fix \(H_*\) from §4. Outside the exceptional countable set of P and the null eventually-high set, a phase either passes a strict escape test or has infinitely many indices with \(H_j\le H_*\). In the latter case choose \(J+1\) nonadjacent such indices. The zero-to-zero duration is at most \(\pi(H_*^2+1/4)^{3/4}/\sqrt2\). With the margins in line 492 enlarge the chosen intervals slightly, remaining pairwise disjoint, and put both zeros strictly inside each. Choose small disjoint neighborhoods of the zeros with strict boundary dips and an intervening higher value. The amplitude margins need only be positive on this finite list. They need not be uniform in the full set of phases.

P §§5.3 and 7.2 give compact regularized continuation and convergence of elapsed times from the early section. The earlier fall excludes a true brake. On the compact prefix through the enlarged intervals there is a positive minimum of \(|U_s|+|V|\) and of both outer separations. Thus, unless a classical collision intervenes, the brake cannot precede these tests. All strict inequalities, including the bounds on **whole** interval length and height, persist for nearby phases and sufficiently small mass. In the classical problem \(Y^2\) is analytic and nonconstant by the initial fall. It has strict local minima in the two dips. If more occur, choose the nearest minima on either side of a highest intervening maximum. Analyticity excludes plateaux and accumulation on this compact regular interval. This proves the consecutive version as well.

Strict restricted escape uses P §6.3's qualitative transfer for any fixed positive margin. These neighborhoods form an open cover of a full-length subset of the phase circle. Finite unions of closed subarcs approximate unit length from below and have a common small-mass threshold. Weak convergence on such continuity sets and \(b\to0\) in probability give the assertion for every fixed \(J\), including dependent phase and mass. The \(n=1\) shorter-leg issue in R2 affects no density limit, and no computable diagonal is needed. The definition in line 490 uses a maximum number of disjoint witnesses. It does not bound all long or large excursions.

For the last paragraph, a subsequential weak limit of periodic subprobabilities is dominated by uniform phase measure by testing against nonnegative continuous functions. Transfer excludes each compact interior portion of strict escape from its support. Its mass would be positive along a positive-proportion subsequence. Countably many individual analytic tests do not rule this out. In the proposed cosine example each fixed zero phase is a null continuity set whereas the varying test with index \(n\) always succeeds. This is a valid counterexample to the sampling inference alone.

## Reproduction

Use standard-library Python 3 with assertions enabled in this directory. Files prefixed `ref_` are straight reruns. The corrected saddle file is a copy with the indicated change. The two `check_` programs are independent calculations.

```sh
python3 -B single.py > ref_single.log
python3 -B saddles.py > ref_saddles.log
python3 -B elliptic.py > ref_elliptic.log
python3 -B elliptic.py 160 18 > ref_elliptic_160.log
cmp single.log ref_single.log
cmp saddles.log ref_saddles.log
cmp elliptic.log ref_elliptic.log
python3 -B saddles_corrected.py > saddles_corrected.log
python3 -B check_connection.py > check_connection.log
python3 -B check_island.py > check_island.log
python3 -B check_island.py 240 20 > check_island2.log
```

## Verdicts by result

| Result | Verdict |
|---|---|
| §1 launch lemma and one-crossing transversality | **Accept.** The weight, sign and strict margin hold. |
| §1 collision input | **Accept P's result. Repair the extra certificate.** The corrected run verifies (9). |
| §2 compactness and coordinates | **Accept with local wording clarification.** |
| §3 long-flight problem | **Accept.** Uniform complex discs and the \(5/3\) transmission exponent hold. |
| §4 coding and pullback | **Accept.** Fixed sufficiently high tails are null with dimension below one. The upper bound \(3/5\) holds for divergent heights. |
| §5 dimensions | **Accept.** Equality for divergence and strict lower bounds above \(3/5\) in both other classes. |
| §5.1 first escape and duration | **Accept.** A single strict first-leg arc and a two-sided \(t^{-2/3}\) tail. |
| §5.2 phase law | **Accept at each fixed departure.** The stated intercept law and upper density bound follow. |
| §6 reduction | **Accept the self-contained Fubini argument.** Claims about absent sources remain unchecked. |
| §7 stable graphs, holonomy and rates | **Accept with the stated common-map and domain assumptions.** Length zero follows using P §8. |
| §8 isolated-flight test and counterexamples | **Accept in their stated scopes.** The test is sufficient. |
| §8 compact hyperbolic limits | **Accept.** Null even at tangencies, countable for convergence to a specified hyperbolic periodic orbit. |
| §9 elliptic island | **Accept.** Existence, local uniqueness, ellipticity and nonzero twist independently certified. |
| §10 arithmetic corollary | **Accept under P's sampling and transfer hypotheses.** Fixed short-excursion budgets fail in density one. |
| Almost-sure escape and unrestricted nonperiodicity in density one | **Open in these arguments.** |
