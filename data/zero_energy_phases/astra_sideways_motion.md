# Sideways motion, long flights and a planar obstruction at triple collision

I use [P](astra_escape_intervals.md), [A](astra_parabolic_arrivals.md) and the reviews [R2](astra_second_referee.md) and [RA](astra_parabolic_arrivals_review.md). Periods are classical, labelled and collision free. A passage is P's strict local minimum of the squared distance from the original heavy barycentre, strictly between release and the proposed brake. The distinction from a zero of a signed coordinate matters here.

## Results and referee verdict

* The differential equation, tilt and zero incoming angular momentum in [the note](SIDEWAYS_MOTION.md) are correct on regular limits. The pair has **no first order tilt** in the regularized variables, even after any fixed number of arbitrarily long high flights. The clock and the radial motion do have mass corrections. Sections 1–2 give the transfer, including the normalization needed at infinity.
* **Computer-assisted theorem.** Every regular one-crossing limiting brake has nonzero sideways velocity. This includes arbitrarily late apocentres, with a nonzero limiting *rescaled* velocity. For the one-crossing scattering matrix \(\mathcal M\) I obtain
  \[
    .006839<\mathcal M_{11}=\mathcal M_{22}<.007092,\quad
    2.24318<\mathcal M_{12}<2.24362,\quad
    -.44581<\mathcal M_{21}<-.44566 .
  \]
  The matrix is a rotation in rescaled coordinates. The number .0067 in the note is outside this enclosure. The first two all-high tests both pass. Sections 3–4 and 9 give proofs and reproducibility details.
* **Transfer theorem with a singular alternative.** For any fixed passage budget and no time bound, the only extra obstruction I need besides the regular and broken-flight tests is a planar parabolic-binary trajectory from a Lagrange shape to a Lagrange or exterior Euler shape. It must use at least one additional passage. See §§5–6 for the precise conditions. In particular zero passages are excluded for all sufficiently thin triangles. With one passage, any possible periods as \(b\to0\) must concentrate at the **unique first-fall triple phase** \(\alpha_c\) of A §5.1, within \(O(b^{1/6})\) in P's clock. They must use a genuinely nonaxial encounter on a length scale \(o(b)\). These statements allow unlimited time.
* **The extra obstruction is real.** I prove by intervals and shooting that the planar collision problem admits a Lagrange to exterior Euler connection with exactly one passage (§7). I also give a shooting argument producing arbitrarily thin real releases with simultaneous radial turns, one passage, and all velocities tending to zero, via this encounter (§8). The small remaining angular momentum has an oscillatory leading term in log mass on a localized family (§8.3). It would have to vanish exactly. Neither this construction nor the regular nonvanishing proof decides that.
* **Open here.** I cannot conclude the requested exclusion for *every* sufficiently thin real triangle even for \(J=1\). In particular I do not infer this result from the successful infinite family check. The stronger transfer suggested in the question would need another argument at the singular configurations. I have no counterexample to nonperiodicity. I have no complete \(J=2\) check or irrationality theorem. Section 10 treats structural tests and non-thin triangles.

The incoming saddle in P has one growing **axial** mode. In the plane it also has a growing **sideways** mode. This is the main problem with the proposal to extend P Theorem D to all phases by just improving the order of the regular approximation. D imposes a separation from the exceptional phases in its contradiction argument, specifically P (25)–(26). That separation is unavailable here.

## 1. Full equations and the first variation

Let \(A=\sqrt{1-b^2}, M=1+A, N=M+b\), with masses \(A,b,1\) and lengths in short sides as in P. I write \(\mathcal M\) for the matrix to avoid a clash. Put \(R=q_3-q_1,\ Z=q_2-(Aq_1+q_3)/M,\ Y=|Z|,\ V=Z'\), identifying the plane with \(\mathbb C\). Initial values are \(1,A/M-iA/b\) for \(R,Z\), and both velocities vanish. With \(\Phi(D)=D/|D|^3\), the two forces seen by the light body involve \(D_+=Z+R/M,\ D_-=Z-AR/M\). Subtraction for the heavy bodies and recoil of their centre give
\[
 R''=-M\Phi(R)+P_b,\quad P_b=b(\Phi(D_-)-\Phi(D_+)),\qquad
 V'=-\frac NM(A\Phi(D_+)+\Phi(D_-)).
\]
In particular, for \(H=Z\times V,\ \kappa=b M^2/(AN)\),
\[
 R\times R'=-\kappa H,\qquad
 H'=\frac{NA}{M^2}(Z\times R)(|D_-|^{-3}-|D_+|^{-3}).
 \tag{1}
\]
These are specific momenta. In \(R=U^2,\ d\theta=|U|^2ds\) the inner equation is
\[
 U_{ss}=eU/2+|U|^2\bar U P_b/2,\quad
 e_s=2\Re(U_s U\overline {P_b}),\quad 2|U_s|^2=M+e|U|^2 ,
\]
by substituting \(R'=2U_s/\bar U\), \(e=|R'|^2/2-M/|R|\). The light equations in this chart multiply their physical right sides by \(|U|^2\). This also gives a comparison flow through heavy collisions away from the light body. A real collision already precludes a classical period.

Use P's \(F=\frac12 Y_0^{3/2}\sqrt{M/N}\), \(Y_0=|Z(0)|,\ T=\pi/2,\ a=T\{F\}\), allowing lifts. By P §§5.1–5.3, in \(\psi=\sqrt{M/2}\,s-\pi\lfloor F\rfloor\), with the corresponding sign of \(U\), the regular limit is \(U=\cos\psi,\ R=r=\cos^2\psi,\ Z=iz,\ dt=r\,d\psi,\ t(0)=0\) in the reference clock. In particular
\[
 z''=-2z/q^{3/2},\quad q=z^2+r^2/4,\qquad
 -z=w+O(1/w),\quad w=(3(a-t))^{2/3}
\]
on arrival. The time here has the shift of P §5.2. Ignoring finite \(N\) in the initial long fall can change the phase by many cycles.

Here and below compact regular means positive light-to-primary distances. For clarity, the following improves the transverse estimates of P. Write \(\beta\) for the angle of \(Z\) from the downward vertical, positive toward the right. Exactly \(\beta(0)=\arctan(b/M)\) and \(H(0)=0\). P (13)–(15) give, uniformly on the initial fall down to any sufficiently large \(D\),
\[
 \beta=\arctan(b/M)+O(b/Y^2),\quad H=O(bY^{-3/2}).
\]
The bound for the increment follows by integrating \(H/Y^2\) with the factor \(g\) in P's bound for \(H\). Also
\[
 |\Im U|+|\Im U_s|=O(b^2).
 \tag{2}
\]
Indeed \(P_b\) is real at equal heavy masses, horizontal \(R\) and vertical \(Z\). By differentiation on the far region,
\[
 |P_b|\le CbY^{-3},\qquad
 |\Im P_b|\le CbY^{-3}(|\Im U|+|\sin\beta|+b^2).
\]
For the second bound take the difference of the fields first, using the second derivative for direction changes of \(Z\). Use the imaginary oscillator with real frequency squared \(-e/2\) bounded between positive constants, as in P §6.3. The variation of its norm is bounded by \(C|e_s|\) times the norm plus the absolute imaginary forcing times a constant. Now \(\int Y^{-3}ds=O(1)\) by P §5.1. This proves (2). The same argument and ordinary Gronwall on a compact regular interval propagate \(\Re Z,\Re V=O(b)\) and (2) jointly, since the light horizontal acceleration is bounded by \(C(|\Re Z|+|\Im U|+b^2)\). Equivalently divide the light horizontal equations by \(b\) and the imaginary oscillator by \(b^2\) before applying Gronwall. There is no pointwise small-angle assertion about \(R\) at its zeros.

Take a subsequence with convergent phase. The preceding bounds and the smooth chart give compactness for \((\Re Z,\Re V)/b\). At \(\Re Z=0\) the horizontal field vanishes for *every* real \(R\) and vertical height when \(A=1\). Thus radial and clock errors need only tend to zero in the coefficient. The additive errors from \(1-A=O(b^2)\) and (2) vanish after division. Using \(D\Phi=I/|D|^3-3DD^t/|D|^5\) gives, with physical-time velocities continued through the cusps,
\[
 x''=\left(-2q^{-3/2}+\tfrac32r^2q^{-5/2}\right)x,\qquad
 (zx'-xz')'=\tfrac32r^2xzq^{-5/2}.
 \tag{3}
\]
In particular \(N/M=1+b/M\) supplies no extra term. The limiting sideways displacement is relative to the heavy barycentre in the fixed frame. Coordinates rotating with the instantaneous binary near pericentre would require separate care.

On any leg put \(y=|z|,\ \rho=x/y,\ L=yx'-xy'\). Then
\[
 \rho'=L/y^2,\qquad L'=K\rho,\quad K=\tfrac32 r^2 y^2/(y^2+r^2/4)^{5/2}.
 \tag{4}
\]
Here \(L=-\operatorname{sgn}(z)\lim H/b\). The initial estimates at arbitrarily large fixed \(Y=D\) give \((\rho,L)\to(1/2,0)\) at the incoming end. Both coefficients in (4) are time integrable on a parabolic tail. Picard iteration or Gronwall from infinity therefore gives uniqueness and proves full convergence on regular compacta. The tilt alone would allow a free second solution. All these estimates include sequences of phases approaching the seam.

## 2. Passage through infinity

Consider a regular outgoing parabolic limit and nearby true trajectories. I give details because an arbitrarily long time is allowed between the two core windows. At any sufficiently large fixed exit \(D\) we have bounded \(\beta/b,H/b\) with \(\beta\) now measured from the appropriate vertical, (2), and \(e\to-2\). Bounds on those data can be taken independent of large \(D\) in the successive limits by (4) and the oscillator estimate below, starting at one fixed section.

On the true high region \(Y\ge D\), bootstrap \(-3<e<-1,\ |H|\le1\) and small inclination. The multipole cancellation in P (12) gives
\[
 -3/Y^2\le Y''\le -1/Y^2
\]
for large \(D\), using \(Y''=Z\cdot V'/Y+H^2/Y^3\). On either monotone piece up to any truncation, with upper height \(B\), the speed is at least \(\sqrt{2(1/Y-1/B)}\) by integrating from \(B\), even with nonzero endpoint speed. Consequently \(\int Y^{-p}d\theta=O(D^{3/2-p})\) for \(p=2,3\), uniformly even at a turn. This follows by substituting \(u=\sqrt{1/Y-1/B}\). For \(p=3\) the same bound holds in \(s\) by the complete-block duration estimate of P §6.3, summing monotone weights with one endpoint allowance per piece. Until the first turn and then on the descent these bounds apply to every partial interval.

By (1), or the tangential remainder estimate in P (15) with the actual horizontal projection as reference,
\[
 |H'|\le CY^{-3}(|\beta|+|\Im U|+b^2),\qquad |\beta'|=|H|/Y^2 .
\]
Together with the imaginary oscillator estimate of §1 and \(|e_s|\le CbY^{-3}\), integration bounds the three suprema of \(|H|/b,|\beta|/b,(|\Im U|+|\Im U_s|)/b^2\) by a constant times their initial bounds plus a constant. Indeed the new terms in the inequalities for these normalized suprema are at most \(C D^{-1/2}\) times one plus their sum, and can be absorbed. This closes the bootstraps and bounds the change of \(e\) by \(CbD^{-3/2}\). In particular the changes of \(H/b,\beta/b\) are \(O(D^{-3/2}),O(D^{-1/2})\), respectively. The estimate for the imaginary data is a norm bound, independent of accumulated binary phase.

On a periodic candidate the climb must turn or end at the brake. With a parabolic limit the maximum tends to infinity by finite continuation, and a return through \(D\) has a subsequential incoming parabolic limit. Indeed radial integration from the maximum gives \(Y'^2=2N(1/Y-1/B)+O(Y^{-3}+b^2/Y^2)\). On every fixed high segment in the reversed direction the limit moves out monotonically with speed tending to zero at infinity. The binary has an independently extracted phase at reentry by the constraint and (2). The descent reaches \(D\) if the orbit continues without braking, by strict concavity. The only possible high brake is at the unique turn. Taking first the sequence limit then \(D\to\infty\), the same \((\rho,L)\) leaves and enters at infinity, in the sense of **limiting end data**. This uses \(\rho\) equal to the limiting horizontal direction divided by \(b\), and (1) with unchanged vertical side. A diagonal extraction on larger fixed sections gives the same conclusion. A brake on top forces \(H=0\), hence **\(L_\infty=0\)**. The unscaled limiting \(x'\) there is always zero for a parabolic end.

At either parabolic end with data \((\tau,L_\infty)\), (4) and P (6) give
\[
 L=L_\infty+O(y^{-3/2}),\qquad
 x=\tau y\mp L_\infty\sqrt y+O(y^{-1}),
\]
with minus on departure. These are asymptotes. They are not a uniform formula at the top of a finite long ellipse. Even for a monopole with finite maximum \(B\) the square-root correction contains \(\sqrt{1-y/B}\). A high scalar turn has \(yx'=L\) there. All these arguments for high arcs work also at \(b=0\) for (4) directly. They require only finitely many returns to compact sections.

## 3. Scattering and brakes

For any regular parabolic-to-parabolic block the linear end map has determinant one. Indeed \((x,x')\mapsto(\rho,L)\) has determinant one on either side and the Cartesian Wronskian is constant across the whole core, including ordinary zeros. For the one-crossing connection, unique by A §1, put the upward crossing at apocentre zero. The solution \(z\) is odd by uniqueness and the coefficient in (3) is even. If
\[
 C=\begin{pmatrix}a_1&b_1\\c_1&d_1\end{pmatrix}
\]
takes incoming end data to \((x(0),x'(0))\), reversal acts by \(D=\operatorname{diag}(1,-1)\) on both kinds of data. Thus
\[
 \mathcal M=D C^{-1}D C
 =\begin{pmatrix}
 a_1d_1+b_1c_1&2b_1d_1\\2a_1c_1&a_1d_1+b_1c_1
 \end{pmatrix}.
\]
Reflection of the vertical coordinate leaves (3) unchanged. This explains why the same matrix is used again when **each adjacent flight tends to infinity**, regardless of which side is up. For other blocks their own transfer matrices are needed.

Write \(d=\mathcal M_{11},\ \theta=\arccos d\). By the certificate in §9 a positive diagonal change of scale conjugates the matrix to a clockwise rotation by \(\theta\). After \(j\) such passages the last limiting angular momentum is
\[
 \tfrac12 \mathcal M_{21}\,\sin(j\theta)/\sin\theta.
 \tag{5}
\]
It is negative after one and two and positive after three. In fact \(0<1/2-\theta/\pi<.002259\) by \(\arcsin d\le d/\sqrt{1-d^2}\). A nonzero distance of a rational \(p/q\) from \(1/2\) is at least \(1/(2q)\). This proves nonvanishing for \(1\le j\le221\) in (5).

There are genuine restricted brakes realizing these limits for each fixed \(j\). Use the finite version of A §§2–4 with \(2j\) crossings, incoming \(v_0=0\), terminal \(u_{2j-1}=0\) in A's coordinates, and a palindromic sequence of \(2j-1\) sufficiently large gaps with even middle gap. The same sup-norm contraction gives a unique solution. Reverse time about the middle of the two central labels, with the first crossing upward. Reversal preserves the alternating orientations in reversed order for an even number of crossings. Uniqueness makes the solution symmetric there. The middle is a binary apocentre and a light turn. Letting all gaps diverge proves the assertion by §2, including one-crossing brakes at every sufficiently late apocentre. This argument uses only the real high arcs and contraction of A. No statistical assumption enters.

## 4. Complete regular one-crossing check (computer assisted)

For a crossing in the gap around zero write \(t_0\in(-T/2,T/2)\). By A §§1,5.1, negative \(t_0\) escapes and zero gives the connection. Thus we need \(0<t_0<T/2\) and a brake at \(kT,\ k\ge1\), with \(z\) increasing from zero to that brake. The reversed past launch speed is the unique outward parabolic speed at \(-t_0\).

**Late launch comparison.** For \(q_0=r(t_0)\le21/32\), scale lengths by \(q_0\) and physical durations by \(q_0^{3/2}\). In scaled anomaly \(s=|\psi-\psi_0|/\sqrt{q_0}\) the scaled binary separation is \(U^2\), the time multiplier is \(U^2\), and \(U''=-q_0U,\ U(0)=1,\ U'(0)=\mp\sqrt{1-q_0}\) forward/backward. [late.cpp](late.cpp) checks on the entire closed parameter range down to zero that the same trial scaled speed (binary64 2.67) escapes backwards by \(y v^2>4,\ v>0\), and turns forward while \(U'<0\), hence before the next apocentre. A §1's increasing ratio for the faster positive solution implies the true speed is smaller and turns no later. In the latter comparison at the faster solution's turn the slower solution, if still positive, must already be descending. This avoids numerical resolution of a singular boundary in intercept.

**Remaining launch times.** Use \(\alpha=a/T\) in \([-20,76]/256\). From \(-T\) the left endpoint has already crossed by 0 with positive speed and the right endpoint is still negative at \(\psi=206\pi/1024\), where \(r<21/32\). Both checks include positive speeds throughout the indicated intervals. The cover below continues every member regularly through \(T\). At \(-T\) all are still incoming. Thus all required first crossing times occur between these parameters. For example for any prescribed intervening time, the open alternatives of crossing strictly earlier and remaining strictly negative through that time cannot partition this connected interval. Uniqueness of the parabolic past at a given first crossing gives the desired coverage.

**Infinite remainder.** At a still ascending section \(z=R>2\) with a future turn at \(B\) (possibly infinity),
\[
 z'\ge 2(1+1/(4R^2))^{-3/4}\sqrt{1/z-1/B}.
\]
Integrate the minimum force in height. Substitution as in §2 gives
\[
 \int K\,dt\le \frac{3}{2}(1+1/(4R^2))^{3/4}R^{-3/2}
 \max_{0\le u\le1}\sqrt{1-u}\,[u+(1-u)/3]<.76R^{-3/2}
\]
(the maximum is \(\sqrt2/3\)). Until a first zero of negative \(L\), \(\rho\) cannot increase. Therefore
\[
 L+.76\max(0,x)R^{-5/2}<0
 \tag{6}
\]
excludes every subsequent brake with no further crossing, and also vanishing terminal \(L\) at infinity.

[one.cpp](one.cpp) checks \(k=1,2,3\) successively, stopping on \(z<0\) or \(v<0\), or (6). At any remaining possible brake at the current apocentre it requires \(0\notin x'\) before proceeding. The sign stops are valid even for trajectories with extra crossings since a candidate with just one crossing must stay on the positive ascending arc up to its brake. All 434 closed subcells passed. The counts at \(k=1,2,3\) were \(140,177,21\) by sign and \(91,4,1\) by (6), with largest upper bound in (6) below \(-.00059\) for the doubled sideways solution. This completes the check, including the accumulation end. See §9 for the initial conditions and enclosure algorithms.

## 5. Transfer theorem

Here is a precise necessary list. Start with any sequence of thin real triangles tending to \(b=0\) with a second rest and at most \(J\) passages before it. Pass to subsequences. Begin with the parabolic arrival of P, sideways data \((1/2,0)\). Allow finitely many complete regular parabolic-to-parabolic blocks, passing their outgoing data unchanged to the next incoming end, with independently chosen binary phases, joining on the same vertical side. Count every regular zero in all blocks, including the final part. One of the following is necessary.

1. A finite regular terminal brake at a pair apocentre with \(z'=x'=0\).
2. A final regular parabolic departure with \(L_\infty=0\).
3. A final restricted triple at a binary epoch, **plus** a nonaxial planar solution described in §6. The solution comes from an equilateral shape at minus infinity and goes to an equilateral or exterior collinear central shape at plus infinity, for the parabolic binary. Include its strict distance minima in the count, at least one.

The total count is \(\le J\). In particular, exclusion of all three tests implies an all-sufficiently-thin theorem with no time limit. On sequences without the third degeneration the first two tests suffice. The third test is deliberately only necessary. Passing it need not realize a brake. In §7 it actually passes for the one-passage collision problem, so simply appending it as an exclusion hypothesis gives no unconditional \(J=1\) theorem.

**Proof up to a first triple.** By uniqueness and time reversal a period gives a second rest at its half. Conversely two regular rests suffice by reflection. No rest occurs on the initial fall through \(Y=20\) by P. At a true brake \(U_s=0,\ V=0\), so compact regular convergence and §1 give the first alternative if the brakes stay in such a window. The limiting \(U_s\) excludes binary epochs, and the centre cannot be stationary by uniqueness. Each simple zero strictly before the limiting event supplies a persisting dip in \(Y^2\), by three strict value comparisons and analyticity on a collision-free orbit as in P §7.2. Thus an infinite-crossing regular continuation exceeds the budget on some finite prefix. Hyperbolic escape is excluded by the strict late escape test of P §6.3, also valid from any fixed regular prefix with \(e\to-2\) and imaginary data tending to zero. For a parabolic departure §2 gives either the second test or a new incoming limit. Every complete regular block has at least one zero by inward acceleration. This procedure therefore terminates. On each prefix one can first extract the stopping location in regularized time, or continue over successively longer compact intervals if it recedes. No uniform approximation during an unbounded number of binary cycles at low height is being assumed.

## 6. Why a third alternative is needed

### 6.1. A full shape chart

Write \(R=u^2 e^{i\phi}\) and, in axes rotating with \(R\), set
\[
 p=e^{-i\phi}Z/u^2,\quad w=u e^{-i\phi}V,\quad
 a_r+i a_t=u e^{-i\phi} R',\qquad d\theta=u^3d\sigma .
\]
Local notation \(w\) here denotes a vector. With \(E\) the conserved energy divided by the inner reduced mass and
\(B(p)=\frac NM(A/|p+1/M|+1/|p-A/M|)\), the exact constraints are
\[
 a_t=-\kappa p\times w,\qquad
 a_r^2=2M+2Eu^2-\kappa(|w|^2-2B(p))-a_t^2.
\]
Here \(E\to-2\). On either sign sheet with \(a_r\ne0\) the equations are
\[
 u_\sigma=a_ru/2,\quad \phi_\sigma=a_t,\quad
 p_\sigma=w-(a_r+i a_t)p,\quad
 w_\sigma=(a_r/2-i a_t)w+\nabla B(p).
 \tag{7}
\]
They follow by differentiation using (1). They are smooth near either equilateral limiting shape including \(u=0\). Time \(\tau=-\log u\) on approach or \(\tau=\log u\) on departure has positive rate close to one there. At \(u=b=0\), with \(s=-1\) on approach and \(+1\) on departure,
\[
 \ddot p+s\dot p=\nabla G(p),\qquad
 G=|p|^2+|p-1/2|^{-1}+|p+1/2|^{-1}.
 \tag{8}
\]
The dots refer to the respective log times. In ordinary model variables the heavy separation is \((3|t|)^{2/3}\), and \(\mathcal Z=(3|t|)^{2/3}p\). The two halves join using the ordinary position and velocity of \(\mathcal Z\), with continuous passage at zero if \(\mathcal Z(0)\ne0\). Light-primary binaries away from zero can be continued in the Levi-Civita chart.

The scalar limiting first triple enters \(p=(0,\pm\sqrt3/2)\) by P §3. The two eigenvalues of the Hessian are \(3/2,9/2\), horizontal and vertical. Thus the expanding exponents on approach are
\[
 \lambda_x=(1+\sqrt7)/2<2,\qquad \lambda_z=(1+\sqrt{19})/2>2 .
\]
The other two shape exponents and the \(u\) exponent are negative. In particular it would be incorrect to assume that the expanding direction is necessarily axial. For the first-fall triple the incoming sideways solution has a growing component in shape coordinates. Indeed \(\rho\) starts positive with \(L=0\) and increases by (4). The horizontal shape \(x/u^2\) cannot tend to zero. A stable transverse variation would do so.

Take a small isolating neighborhood at this saddle, dropping the rotation variable. A true returning orbit must leave, since \(u\) would otherwise decrease to zero in finite physical time. It cannot brake while inside. The exit times in log time diverge. The limit of exit points has its whole past inside the neighborhood, hence is on the nontrivial local unstable manifold at \(b=u=0\). This uses the ordinary hyperbolic stable and unstable manifold theorem, or the backward compactness argument of P §3.3 with (7). If the exit has \(u=\epsilon\), rescale lengths by \(\epsilon^2\), times by \(\epsilon^3\) and rotate the axes at exit. The initial inner energy in these units tends to zero by the constraints. The subsequent motion converges on fixed regularized windows of the parabolic model. At a single binary use the same Levi-Civita equations as in §1 with the colliding pair as inner pair. Its mass sum stays positive and its relative perturbing acceleration is smooth from the distant third body, including when the new inner pair contains the light body. Thus no division by a vanishing reduced mass is required in the differential equations. There is no true stop on any such compact scaled window with bounded separations, since \(E\epsilon^2\to0\) whereas the potential from the heavy pair alone is bounded below in magnitude. Dips in model distance persist by value comparisons even across regularized binaries.

If the exit solution is axial, P §§3.2–3.3 give arbitrarily many dips or strict escape, with the scaled escape justification below. If it is nonaxial then
\[
                         \epsilon^2/b\longrightarrow0 .
 \tag{9}
\]
To see this, write (7) in incoming log time. The two horizontal variables at fixed entry are \(O(b)\) by §§1–2. Their field at horizontal variables zero is \(O(b^2)\) uniformly in the neighborhood, since the equal-heavy problem preserves the vertical subspace for any light mass. In a fixed eigenbasis the upper norm growth rate of the homogeneous difference is at most \(\lambda_x+\delta<2\) in a sufficiently small neighborhood. The mean value formula and integration give \(C b\exp((\lambda_x+\delta)\Delta\tau)\). A nonaxial exit has nonzero horizontal position or velocity by uniqueness. This proves (9). It also explains why keeping the unscaled inner energy near \(-2\) on arbitrary shrinking scales would be problematic.

### 6.2. Classification needed on the parabolic model

Here are details to handle possible binaries and escape in this argument. For (8),
\[
 D=|\dot p|^2/2-G,\qquad \dot D=-s|\dot p|^2 .
\]
The minimum of \(G\) is \(11/4\) only at the two equilateral points. Indeed write \(|p|^2\) as the average squared distance to the poles minus \(1/4\) and minimize each \(d^2/2+1/d\). Other critical points are the origin and one exterior point on each ray of the horizontal axis. Off the axis the two inverse cubes must be equal by the two equations, and on each collinear interval the horizontal force derivative is strictly positive.

On bounded position sets there is no finite-log-time breakdown after binary regularization. For detail, near a pole put \(q=p-p_*\) and use \(\dot p=v\). Then
\[
 (q\cdot v)^{\displaystyle\cdot}=|v|^2-1/|q|+O(1+|q||v|).
\]
Cut off \(q\cdot v\) smoothly around each pole and sum to obtain \(W\). Near the poles \(1/|q|=|v|^2/2-D+O(1)\), and elsewhere \(|v|^2\le C(1+|D|)\). Thus
\[
 |v|^2\le C(1+|D|)+C_0\dot W,\qquad
 |W|\le C(1+\sqrt{|D|}).
\]
Integrating, absorbing the final square root, and using Gronwall bounds \(|D|\) on finite intervals. For a direct regularization of the drag term take \(q=U^2,\ d\tau=|U|^2d\xi\). In the oscillator equation the force \(-s v\) contributes \(-s |U|^2 U_\xi\), and in \(D_\xi\) it contributes \(-4s|U_\xi|^2\). The rest is smooth by §1 with relative Kepler energy \(D+G-1/|q|\). At a pole \(2|U_\xi|^2=1\). Cutoff \(W\) is continuous there. These bounds justify the integration across collisions and continuation, since on the compact regularized set a time multiplier vanishing only at isolated transverse chart zeros cannot have finite integral over an infinite regularized future (take time translates). With bounded \(p,D\) over an infinite future the same compactness and monotonicity force convergence to a single equilibrium. One can use a smooth positive clock multiplier away from the pole charts matching the collision multipliers near them. A constant-energy invariant limit cannot contain a pole or nonzero velocity.

On approach \(D\) has strictly increased from \(-11/4\), excluding bounded convergence. If \(p\) stays bounded with \(D\to+\infty\) there must be infinitely many physical distance dips. Here is a useful proof. Otherwise \(e^{-2\tau}|p|\), which tends to zero, must eventually be nonincreasing. Any strict down-up comparison would give a dip, so the same conclusion holds if one assumes only a bounded number of disjoint dips. There are arbitrarily late visits a fixed distance from both poles. Indeed in either sufficiently small pole disk for large positive \(D\), the displayed virial derivative is at least \(c|v|^2=c\dot D\), inconsistent with the square-root bound on \(W\) for permanent residence. At such visits magnify log time by the instantaneous speed. On each bounded new time interval away from the poles, the equation tends to free unit-speed straight motion, by continuous dependence. The forward and backward rays must each encounter a pole in finite new time, since otherwise they leave the bounded position set. Thus the limit is a chord between the two poles. Its radius strictly increases on part of the chord, contradicting monotonicity since the exponential prefactor has vanishing relative change there.

Otherwise the incoming branch reaches arbitrarily large \(|p|\). Normalize a first outward hit of radius \(B\gg1\) to \(u=1\). The physical position there is \(p\) and velocity \(\dot p-2p\). The straight extrapolation to binary time zero has component at least \(B/3\) along \(p/B\) throughout the remaining \(1/3\) time, since \(p\cdot\dot p\ge0\). The true acceleration is \(O(B^{-2})\) while this component exceeds \(B/4\). Thus the join is regular with nonzero light position.

On departure, unbounded \(|p|\) gives robust escape. At an arbitrarily large first outward hit normalized as above the light outward radial speed is at least \(2B\). On the bounded alternative with \(D\) bounded below we have convergence to an equilibrium. The central equilibrium gives arbitrarily many distance dips. In fact the vertical component solves a homogeneous linear equation with coefficients tending to those of \(\ddot y+\dot y+14y=0\). It cannot vanish identically, by collinear invariance and uniqueness through the binaries back to the incoming equilateral past. In focus coordinates it winds with angular speed bounded above and away from zero and has norm bounded below by \(c e^{-.6\tau}\) eventually. The horizontal component satisfies \(\ddot x+\dot x=k(\tau)x\) with \(k\to34\). A bounded decaying solution is \(O(e^{-2\tau})\) by comparison with a multiple of \(e^{-2\tau}\) for the operator \(\partial^2+\partial-k\) on the half line (use the zero limit at infinity). Thus at successive vertical zeros the physical radius \(e^{2\tau}|p|\) is bounded, with intervening values tending to infinity.

If \(p\) stays bounded and \(D\to-\infty\), the light body is trapped near one pole because \(G\ge-D\). This option is excluded at positive mass by (9) as detailed next. The remaining two types of equilibrium give the third test. The physical radius goes to infinity at both ends of such a connection, so a strict value dip exists, regardless of any extra near-pole encounters.

### 6.3. Two robust escape tests

For the large outward hit on departure, use the scaled units of the hit. At fixed large \(B\), on the approaching sequence the heavy distance is close to one, the light height close to \(B\), and its velocity component along the initial outward direction exceeds \(3B/2\). Bootstrap a component of position \(h\ge B/2+Bt\) from the hit and \(|R|<h/2\). The acceleration of this projection costs at most \(C/h^2\). By total negative energy and the large light speed the inner specific energy is negative. Hence \(|R|^{3/2}\le |R(0)|^{3/2}+C t\), by the Kepler speed bound. Both bootstraps improve for large \(B\). This excludes a later brake for as long as the classical solution exists. For the axial P escape option one may take the unbounded outgoing shape hits of P §3.3, so the same proof applies.

For capture near a pole, choose a fixed late noncollision point with \(D<-K\), \(K\) arbitrarily large, and normalize again to \(u=1\). In model physical variables the relative position of the new close pair is \(q=p-p_*\) and relative velocity \(v+2q\). Its specific Kepler energy is \(D+O(1)\) since \(|q||v|\) is bounded. At the corresponding true states its energy \(e_i<-K/2\), new inner distance \(O(1/K)\), and the other heavy body is at barycentric distance \(S\to1\) moving outward. The total energy in physical mass units after this fixed rescaling is \(o(b)\) by (9). The new inner reduced mass is comparable to \(b\), the outer one to 1. The new outer angular momentum is \(O_K(b)\) by zero total angular momentum. Cancellation of the dipole gives an outer potential error \(O(b |q|^2/S^3)\) and acceleration error \(O(b|q|^2/S^4)\) as long as the hierarchy persists, by the same Taylor estimate as P (12), retaining the light mass in the second moment. Thus \(S'^2/2-N/S\ge c bK\) initially for sufficiently small \(b\) at fixed \(K\). Bootstrap outward motion and \(|q|\le C_1/K\) with a large absolute \(C_1\). The derivative of this radial energy in \(S\) is bounded below by \(-C b C_1^2/(K^2 S^4)\), since centrifugal acceleration helps. Integration preserves half the margin. Total energy now forces \(e_i\le-c'K\), improving the distance bound with \(C_1\) chosen first and \(K\) sufficiently large afterwards. There can be no brake. This completes the necessary list.

### 6.4. Consequence for a single passage

With \(J=1\), §§3–4 exclude the first two tests. The third consumes a dip and leaves none for earlier crossings. Hence it must occur at the first-fall triple of A §5.1. In fact
\[
                  \operatorname{dist}(\{F\},\alpha_c)=O(b^{1/6}).
\]
At a fixed small entry \(u=u_0\) use a smooth local defining function \(\xi\) of the *scalar* stable manifold, in scalar coordinates \((u,p_y,w_y)\). Its derivative in the incoming parameter is nonzero. To see this write \(y=-z\), \(J=y_a\). Far back \(J>0\), \(J'y-Jy'>0\) by P §2 and the differentiated integral (or \(J'>0\) on that tail by \(f_y>0\)). The Wronskian derivative is \((f_y+g)Jy>0\) with \(g=2/q^{3/2}\). Thus \(J/y\) stays bounded below by a positive constant. A tangent variation to the stable manifold would decay in shape at fixed \(u\), which is impossible. In these coordinates the true entry differs from the current-phase scalar one by \(O(b^{1/6})\) by the following small optimization of P §5, the fixed regular prefix and transversality of the \(u\) section.

For this rate use \(Q=b^{-1/3}\) in P §5.2. The clock difference at \(Q\) is \(O(Q^{-1/2}+b Q^{5/2})=O(b^{1/6})\), since \(Q/Y_0=O(b^{2/3})\). The squared-speed discrepancy there is \(O(Q^{-3}+b)=O(b)\) by P (6),(13). The independent binary clock estimate and P (17) are unchanged. Both speeds still exceed \(1.8/\sqrt Y\) up to \(Q\). If \(E_t\) is the supremum clock error on \([20,Q]\), integrating (17) as in P bounds the reciprocal-speed difference by
\[
 (Y^{3/2}/10)\left[O(b)+O(b/Y)+(400\sqrt b+4 E_t)/(3Y^3)\right].
\]
Integration costs \(O(b Q^{5/2}+\sqrt b)+E_t/4\) at most. Thus the error at 20 in physical time and speed is \(O(b^{1/6})\). For comparison at the actual hit anomaly, use the regular physical-time velocity bounds there and the binary clock estimate, without differentiating the inverse anomaly at a cusp.

Inside the saddle chart, \(\dot\xi=a(\tau)\xi+O(b+|h|^2)\) where \(h\) denotes the two horizontal components, \(a\ge\lambda_z-\delta\), by (7), reflection at \(b=0\) and straightening the scalar stable manifold. We have \(|h|\le\min(C,Cb e^{(\lambda_x+\delta)\tau})\) measuring log time from entry. Exit takes at least \(\log(c/b)/(\lambda_x+\delta)\) on the nonaxial subsequence. Integrating backwards from bounded exit data gives \(\xi_{\rm entry}=O(b)\), since \(\lambda_z-\delta>\lambda_x+\delta\) and one may bound \(|h|^2\le C|h|\). This proves the claimed rate by transversality. As throughout, a contradiction sequence violating the rate would admit just such a subsequence.

For example, in P's sample \((4n^2-1,4n,4n^2+1)\), at most \(O(X^{5/6})\) indices up to \(X\) can have such a period, **with no time bound**. For \(D<n\le2D\), \(n\ge2\), the required clock arc has length \(O(D^{-1/6})\) and P §7.3's second derivative and Erdős–Turán bounds give discrepancy \(O(D^{-1/6})\). Sum dyadically. This arithmetic consequence uses the indexing correction of R2.

## 7. A planar connection with just one dip (computer assisted)

I now prove that the extra alternative cannot be removed by invoking the scalar saddle dichotomy for all planar exits. Use \(p=(x,y)\) locally, reflecting \(y\) so the incoming equilibrium has \(y=\ell=\sqrt3/2\). In this and the next section \(x\) in shape coordinates is an actual component of shape, **without division by \(b\)**.

On the incoming unstable manifold use two positive amplitudes \(P,Q\) growing at rates \(\lambda_x,\lambda_z\) in incoming log time. In [bridge.cpp](bridge.cpp) the initial conditions at \(\tau=-2\) are defined by
\[
 P=1/128,\qquad Q=c/1000,\qquad
 p=(P,\ell+Q)+O((|P|+|Q|)^2).
\]
The nonlinear terms are determined by (8), as specified below. Integrate to \(u=1\) at \(\tau=0\), then through the binary in the signed variable \(\eta=\sqrt[3]{3t}\) from \(-1\) to 1. Here \(r=\eta^2,\ dt/d\eta=\eta^2\), the state is physical position and velocity, and the velocity at either chart change is updated by subtracting twice the position (incoming log to physical, then physical to outgoing log). Finally integrate (8) with \(s=1\) to log time 4.5.

**Initial series.** In the absolutely summable coefficient norm weighted by polyradii \((.018,.001)\), using the sum of both position norms, solve the coefficient equations for terms of degree \(\ge2\). On \(P^i Q^j\) divide the nonlinear force by \(\lambda^2-\lambda-\mu\), \(\lambda=i\lambda_x+j\lambda_z,\ \mu=1.5,4.5\) respectively. Each divisor exceeds 5. On the ball of radius \(D=.025\) for displacement from equilibrium, a nonnegative scalar majorant for the nonlinear terms is the degree \(\ge2\) part of
\[
 (2.74+2D)(1-2D-D^2)^{-3/2}.
\]
Indeed each pole is at unit distance, and summing the two equilibrium offset 1-norms costs less than 2.74. The majorant at .025 is below .021 and its derivative below 1.72 (by squaring positive quantities). Thus \(.019+.021/5<.025\) and there is a contraction. Differentiation in a smaller polydisc proves (8) and the prescribed growing tangent gives the local unstable parametrization. Terms past total degree 49 cost less than \(10^{-16}\) even for velocity, by \(.025\sup_{n\ge50}3n(.435)^n\). The whole earlier past has negative physical radial derivative, since the displacement is at most .025 and the velocity norm at most \(.025\sup_{n\ge1}3n(.435)^n<.04\). The code uses total-degree differentiation for the power \(-3/2\) of each squared distance, first omitting the current unknown coefficient and then inserting its linear contribution. This is the multivariate form of the recurrence in §9.

**Finite check.** The closed shooting interval has binary64 endpoints printed in [bridge.log](bridge.log), approximately .175147105 and .175147250. Write \(X=-p_x\) in the outgoing chart. At log time 4.5 the full interval satisfies
\[
 1.171<X<1.229,\quad |\dot X|<.12,\quad
 E_y=(\dot y+y/2)^2+.95 y^2 <.01099 .
\]
At the left endpoint \(X<1.179,\dot X<-.04\), and at the right \(X>1.211,\dot X>.04\). Five subintervals suffice. All along, the position stays off the poles and off the origin. At the binary join \(\mathcal Z\times\mathcal Z'<-.5\) in the indicated axes. There is exactly one physical distance minimum. The code tests the sign of \(p\cdot\dot p+2s|p|^2\) on the log charts, and \(\mathcal Z\cdot\mathcal Z'\) on the middle chart. A possible transition through zero there requires positive derivative in \(\eta\). Once such a transition region starts no negative box is allowed, and the final sign is strictly positive. Hence there is only one zero, transverse, away from the binary. The time cusp itself creates no reversal.

**Infinite check.** While \(1.17\le X\le1.23,\ E_y\le .011\), we have \(|y|<.11\) and
\[
 \ddot y+\dot y=-k y,\quad .67<k=\sum_\pm((X\pm1/2)^2+y^2)^{-3/2}-2<1.55 .
\]
Differentiation gives \(\dot E_y=-E_y+2(1.20-k)y(\dot y+y/2)\le-.4 E_y\). Also
\[
 \ddot X+\dot X=2X-\sum_\pm (X\pm1/2)((X\pm1/2)^2+y^2)^{-3/2}.
\]
The right side is between \(-.3\) and .4, strictly negative through \(X=1.18\) and strictly positive from \(1.21\) on. These follow by monotonicity in \(X,|y|\) and the endpoints. Hence \(|\dot X|\le .4\) and physical radius is strictly increasing. First exits through the two walls are transverse, even a putative tangency would have acceleration to the outside and be outside immediately beforehand. The two shooting endpoints exit on opposite sides. By connectedness some trajectory stays forever. Its bounded position and velocity imply convergence to the exterior Euler equilibrium by §6.2. This proves the connection and the claimed passage count.

## 8. What the obstruction means for actual releases

Here is a stronger warning about compactness at a triple. For arbitrarily small positive \(b\) one can realize **both** \((|R|)'=0\) and \(Y'=0\) at the first large heavy maximum after this encounter, with only one passage, and with \(|R'|+|V|\to0\). This section proves a near-rest theorem. It makes no assertion of a zero transverse velocity at these turns.

### 8.1. Reaching the interval of §7

Vary \(b\) on a single large clock cycle \(F=n+\alpha\) through a small fixed closed interval about the first triple fraction (use a lift). This parametrization exists continuously since \(F\sim b^{-3/2}/2\) with strictly negative derivative for small \(b\) by its formula. Fix the small incoming \(u_0\) section before the triple as in §6.4, shrinking the interval so all entries are regular up to it. Orient the \(y\) axis toward the initial light body, using reflection of coordinates if necessary.

There is no intervening classical heavy collision on this approach for all sufficiently large \(n\). Here are details of the sign precaution. On the initial tail \(\beta/b\) stays between \(1/4\) and \(3/4\) for \(Y\ge D\) with \(D\) fixed sufficiently large. Using (1), the difference of squared distances
\[
 |D_+|^2-|D_-|^2=2Z\cdot R+(1-A)|R|^2/M
\]
and (2) give \(H'\ge c bY^{-3}\) where \(|\cos(\sqrt{M/2}\,s)|\ge .8\), and \(H'\ge-C b^2Y^{-3}\) everywhere on this tail. For the latter inequality the product of the two directional projections has nonnegative leading term proportional to \(b(\Re U)^4\), with error \(O(b^2)\) after dividing the projections by \(Y\). Multiply by \(|U|^2\) to integrate in \(s\). On each full cosine period and on a prefix starting at a cosine maximum in modulus, a fixed positive proportion has modulus at least .8, with \(|U|^2\) bounded below there. The weights \(Y^{-3}\) on one period differ by a bounded factor by P (13)–(14). Thus \(H>0\) after release through that tail. On the remaining fixed approach to entry \(H/b\) has positive limit by (4), uniformly after shrinking the interval. Equation (1) and the regularized constraint exclude \(U=0\) when \(H\ne0\). The fall itself is strictly inward, by P and compact convergence. These arguments can first be made on the regularized solutions.

Choose a small local exit surface around the incoming saddle of (7). More explicitly, straighten the local stable manifold and use a small circle \(|\xi|=\delta\) in its two expanding coordinates. Take these coordinates tangent to the horizontal and vertical expanding projections, with the stable graph subtracted. Use the true nearby hyperbolic saddle for each mass and energy, which depends smoothly on the parameters by the implicit function theorem. In a small chart \((|\xi|^2)^{\displaystyle\cdot}\ge c|\xi|^2\) by the positive diagonal expanding linearization and invariance of \(\xi=0\). The stable coordinates stay inside a slightly larger box up to this exit by their negative diagonal linearization and small nonlinear terms. Take \(u_0\) small first as needed for entry into this neighborhood and the parameter interval small enough to start strictly inside the exit circle. All exits are transverse.

No member can lie on the local stable manifold for large \(n\). Otherwise a limiting entry is the first-fall triple. At \(b=0\) the horizontal stable-graph residual vanishes for all vertical data. This holds identically even with variable light mass for equal heavy masses, by the reflection symmetry, choosing the graph over the corresponding stable eigenspace. One may treat \(A\) and \(b\) as independent parameters in (7). Thus the additive change of this residual at purely vertical data is \(O(1-A)=O(b^2)\). At entry the actual horizontal variables divided by \(b\) converge to the shape variation of §1, since rotation and tangential heavy velocity contribute \(O(b^2)\) at fixed \(u_0\). The derivative of the horizontal graph residual on this variation is nonzero. Otherwise the transverse variation would be tangent to the stable manifold and decay, contrary to §6.1. This argument is at the *limiting entry*, where the linearized equations split by reflection, and does not require differentiating the oscillating clock with respect to \(b\). Consequently the horizontal residual divided by \(b\) has a fixed nonzero limit along any such putative stable subsequence.

At the endpoints of the fixed parameter interval the limiting vertical residuals have opposite signs by §6.4. Hence the continuous curve of exits traverses one of the two semicircles between neighborhoods of the vertical directions. More precisely it covers any required closed subarc strictly between them on one side for large \(n\), by lifting its argument. Either side works by reflection of the horizontal model coordinate. On a closed subarc away from the vertical directions all exit points approach the corresponding unstable-manifold arc uniformly. Otherwise take a subsequence. A limiting entry off the stable manifold would have an axial exit by finite continuation. At the stable entry the backward compactness argument of §6.1 applies. The projection of the local unstable manifold to the expanding coordinates is regular and one-to-one for small \(\delta\).

To specify the subarc, follow the family of §7 backwards to the exit circle, choosing it sufficiently small. These points form a simple arc strictly inside one semicircle. Indeed the unstable chart there has coordinates \(P,Q\) with \(Q/P^{\lambda_z/\lambda_x}\) constant along orbits and strictly varying with \(c\). The circle hit is transverse, the projection is a local diffeomorphism, and the horizontal expanding coordinate has leading term \(P\) there. The preceding coverage can be used on a **parameter subinterval** with projected endpoints those of this arc and projection staying in the arc, by first and last hits. No differentiability of this parametrization is needed. Normalize length at exit and then by the continuous model scaling taking the \(P=1/128\) hit to \(\tau=-2\). All central comparisons now follow on fixed compact windows by (7), §6.1 and §7. This includes the finite segment from the small exit circle to the initial series section. Its physical distance decreases by the series estimate. Inside the incoming saddle chart it also decreases by (7). At the scaled binary join the nonzero model angular momentum of the light body and (1) rule out a true heavy collision, even if its minimum distance is much smaller than the scaling length. All other compact pieces stay separated. The one transverse minimum persists with no additional dips, by the strict signs and local derivative test. In particular the two endpoint inequalities in §7 persist, and so does entrance into its outgoing strip with strict slack. The outgoing section is taken at the corresponding fixed scaled \(u\), which is transverse.

### 8.2. Following the exterior configuration out to macroscopic size

Use outgoing \(\log u\) in (7), taking \(X\) toward the exterior side of §7. Use positions and their log derivatives as coordinates. This is a smooth change near the compact strip for small \(u,b\), since it is invertible at \(u=b=0\). The field is a \(C^1\)-small perturbation of (8), uniformly up to a small fixed \(u=u_1\). Collinearity \(y=\dot y=0\) is invariant for every mass. Thus the perturbation of the transverse equation is small **times** \(|y|+|\dot y|\), and \(\dot E_y\le-.3 E_y\) persists. The radial wall signs and the bound \(|\dot X|\le .45\) persist as well. The two endpoint trajectories leave through opposite walls before reaching \(u_1\), since the log durations available diverge and the endpoint accelerations plus damping give bounded exit times. There is no radial reversal of the heavy pair or of \(Y\) while in the strip.

For clarity, one can shoot to the section \(u_1\) as follows. Record the final \(X\), stopped at the first wall or at \(u_1\), whichever is earlier. This is continuous by transversality, also for a wall reached at the terminal time. It spans the full interval of wall values. Let \(e_*>0\) be the exterior root of \(2X=\sum_\pm (X\pm1/2)^{-2}\), between 1.19 and 1.20. Take a parameter subinterval spanning \(e_*\pm\eta_0\) and staying between them in recorded values, for any sufficiently small fixed \(\eta_0>0\). These trajectories all reach \(u_1\).

Any limit on this last section has \(y=\dot y=0\) by exponential decay and extends backwards within the collinear strip to \(u=0\), by compactness on finite backward log intervals. In this limit \(b=0,\ E=-2\). The heavy motion is the radial elliptic ejection \(r=u^2\) to apocentre 1. If \(Z_\parallel\) denotes signed exterior distance, then \(d=Z_\parallel-e_*r\) satisfies
\[
 d''=a(t)d,\qquad a(t)>0,
\]
by the strictly increasing exterior scalar force in position and the homothetic solution. Also \(d\to0\) at ejection. Thus \(d=0\) identically if zero at \(u_1\), and otherwise \(d'\) there has the same strict sign as \(d\). This follows by the maximum principle followed by strict convexity or concavity. As \(\eta_0\downarrow0\) all such limiting data approach the homothetic ones by compactness, including velocities.

Choose \(\eta_0\) small enough that the continuations to the first large heavy maximum stay close to the homothetic one and separated. This is a fixed ordinary compact interval starting at \(u_1\). The heavy maximum is transverse and \(Y\) increases up to its vicinity, with \(Y''<0\) throughout that vicinity. At the two parameter endpoints the limiting \(Y'\) at the heavy maximum has opposite signs by the preceding equation for \(d\), since \(r'=0\) there. The signs are strict for all large \(n\) by subsequence compactness. The intermediate value theorem gives a true simultaneous radial turn with exactly the one earlier dip. Any limit of such turns must have \(d=0\) identically by the same sign test. It has zero velocities, including the transverse ones by collinearity and zero total angular momentum. This proves the assertion at the start of §8.

There is one remaining scalar angular-momentum requirement at these simultaneous radial turns. The intermediate value argument alone gives no sign or exact zero for it. In particular the limiting brake now has the light body **on the line of the heavy binary outside it**, at order-one horizontal displacement. Dividing the original horizontal coordinate by \(b\) does not give (3) through this event.

### 8.3. A further restriction on exact zeros for this family

One can localize this construction to a single connection in §7. For the corresponding choices of simultaneous radial turn, one in every sufficiently large clock cycle, there are constants \(C>0,\varphi\) such that
\[
 \frac{H_{\rm turn}}{b^{1/(2\lambda_x)}}=
 C\cos\left(\frac{\nu}{\lambda_x}\log(1/b)+\varphi\right)+o(1),
 \qquad
 \nu=\sqrt{\sum_\pm(e_*\pm1/2)^{-3}-2-1/4}.
 \tag{9a}
\]
In particular **both signs occur for actual real releases at simultaneous radial turns with one passage**, and even this normalization has zero as an accumulation value. This is a statement about the localized construction, not a classification of every orbit passing near a triple.

Here are the details. The trapped parameters in the closed interval of §7 form a finite set. They are closed by transverse exit. Locally at a trapped one, membership is an analytic condition from the stable manifold of the outgoing Euler saddle of (8). Indeed at sufficiently late entry, nearby trapped solutions must stay in a small saddle neighborhood thereafter. Otherwise first exits tending to infinite time would give a nonstationary local unstable point by backward compactness. This unstable manifold is collinear by invariance and its one positive eigenvalue. Its two branches exit through the respective walls by the strict increasing radial force on the collinear strip. Nearby orbits must then exit as well. Conversely nearby points on the local stable manifold stay in the strip. Analyticity in \(c\) follows from the initial series, the central regular integration and analytic stable manifold theorem. An interval of trapped parameters would therefore continue at its endpoints, impossible by the two shooting endpoint signs. A closed locally discrete subset of the compact interval is finite. Choose one \(c_*\) separating opposite exits and a small closed bracket with no other trapped parameter. Apply §8.1 to this smaller arc. Its endpoints still leave in bounded time by transverse exit. For every radial shooting solution retained in §8.2 the projected parameter must tend to \(c_*\) by compactness.

We record two elementary long-interval estimates to justify phase matching. In a small hyperbolic chart containing an orbit segment of duration \(S\), distance to the equilibrium is bounded by \(C(e^{-\gamma t}+e^{-\gamma(S-t)})\) for \(0\le t\le S\), for some fixed \(\gamma>0\). Straighten both local stable and unstable manifolds to coordinate planes, using norms giving strict contraction and expansion for the respective linear parts. Each component now has its own linear field plus an error bounded by a small constant times that component's norm by invariance. Integrate from opposite ends. This works uniformly at the nearby equilibria of (7), using \(u\) as one state variable and dropping rotation, with \(\log u\) or its negative as time. The equilibria at \(u=0\) shift by \(O(b)\) since the energy parameter enters multiplied by \(u^2\).

First use incoming log time from the fixed section \(u_0\) to the small exit circle, with duration \(S\). We have \(S=O(\log(1/b))\) by the expanding norm inequality and the nonzero entry residual of order \(b\). In the fixed horizontal eigenbasis of §6.1,
\[
 \dot h=(A_0+B(t))h+O(b^2),\quad
 A_0=\operatorname{diag}(\lambda_x,1-\lambda_x),\qquad
 \|B(t)\|\le C(b+e^{-\gamma t}+e^{-\gamma(S-t)}).
\]
This follows by (7) and the horizontal reflection estimate, using the distance bound just proved. Normalize \(h\) by \(b e^{\lambda_x t}\). The normalized vector stays bounded by Gronwall, because the diagonal propagator has norm at most one and the perturbation has bounded integral. On each fixed initial interval it tends to the similarly normalized first variation along the incoming scalar triple. That normalized variation tends to \((a,0)\) with \(a\ne0\). In fact the expanding coordinate has an integrable derivative and the stable one tends to zero by variation of constants. The limiting expanding coefficient is a nonzero functional of initial data, since starting the normalized system sufficiently late on the first unit vector changes that coordinate by arbitrarily little. Its kernel is precisely the one-dimensional stable variation line, which is excluded by §6.1.

Consequently \(b e^{\lambda_x S}\) has a positive finite limit. To check both bounds, the horizontal exit coordinate is bounded away from zero on the chosen arc, giving the lower bound. For fixed large \(K\), at \(S-K\) the normalized growing coordinate is within \(o_K(1)\) of \(a\) in the successive limits \(b\to0,\ K\to\infty\). Indeed between \(K\) and \(S-K\) the perturbation has integral \(O(b S+e^{-\gamma K})\) and the normalized additive term has integral \(O(b)\). The actual horizontal coordinates are bounded there, giving the upper bound with \(K\) fixed. For uniqueness of the limit, take any subsequential value \(D_0\). The last \(K\) units converge to the selected unstable orbit. Multiply its growing component at time \(-K\) relative to exit by \(e^{\lambda_x K}\) and let \(K\to\infty\). The result must equal \(aD_0\), and it is fixed by that orbit's unstable amplitude. Normalize the growing eigenvector to positive unit horizontal position. Then \(a>0\) by positivity of the incoming \(x/u^2\), so only the positive horizontal arc occurs in these axes. Equivalently one can first pass to a subsequence choosing one reflected arc and this argument fixes its sign. In particular the true \(u\) at entrance to the outgoing strip is
\[
 u_{\rm in}=c_0 b^{1/\lambda_x}(1+o(1)),\qquad c_0>0,
\]
since the scale conversion after the circle hit tends to a fixed positive factor. The net rotation of the heavy axes over the incoming saddle interval is \(O(b S)=o(1)\) by (7).

Now take \(S_+=\log(u_1/u_{\rm in})\). In the outgoing strip on the chosen simultaneous turns, the initial end converges to the trapped orbit and the terminal end to homothetic motion as in §8.2. In between, the orbit stays in an arbitrarily small neighborhood of the outgoing equilibrium after discarding sufficiently long fixed end intervals. Otherwise time translates with both ends receding would give a complete trajectory in the compact strip at \(u=b=0\). Its transverse energy must be zero by the exponential decay estimate applied from arbitrarily far back. The only complete collinear orbit there is the equilibrium, by the scalar maximum principle or monotonicity of energy. The same hyperbolic estimate thus holds on the middle interval.

Write \(v=(y,\dot y)\) in fixed real linear coordinates putting the limiting transverse system in the form \(-I/2+\nu J_0\), \(J_0\) a quarter-turn. By collinearity invariance, along each trajectory the equation is homogeneous linear in \(v\) with coefficient obtained by integrating the transverse derivative along the segment from zero transverse state. Its difference from the limiting matrix has integral on \([K,S_+-K]\) at most \(C(b S_++e^{-\gamma K})\) for large \(K\), by the middle estimate with fixed discarded ends. For the normalized variable \(e^{t/2}v\), the free propagator is orthogonal. Variation of constants therefore approximates the middle propagator by rotation through \(\nu(S_+-2K)\) with error tending to zero in the successive limits. The end propagators over fixed lengths converge by ordinary dependence. After removing the free rotations from the inner ends of these limiting propagators, they converge as \(K\to\infty\) to invertible matrices. Indeed the limiting coefficient errors decay exponentially on the infinite tails by the same estimate, and in rotating coordinates both the evolution and its inverse are bounded and Cauchy by integration. This proves
\[
 e^{S_+/2}v(S_+)=B_+\,\exp(\nu S_+J_0)\,v_-+o(1)
\]
with \(B_+\) invertible and \(v_-\ne0\). The latter follows also from the strictly positive \(y\) in the terminal box of §7 and uniqueness.

Finally the map from the \(u_1\) section to \(H\) at the heavy maximum vanishes identically on collinear data. Its first transverse derivative at the limiting homothetic data is a nonzero row. Indeed at \(b=0\) it is the physical perpendicular velocity times the nonzero signed exterior position at apocentre, pulled back by an invertible two-dimensional transverse flow and the nonsingular change from shape data. The binary motion there is independent of the light state. Smooth dependence and the mean value formula now give (9a). The scalar amplitude is nonzero because a nonzero row applied to rotations of a nonzero vector is a sinusoid of nonzero amplitude.

For \(F=n+\alpha\) with bounded lift, \(\log(1/b)=\tfrac23\log(2n)+o(1)\). The resulting phase runs to infinity with vanishing mesh, giving the sign and accumulation claims. Any exact zeros in this construction would have to approach the zero phases of (9a). In particular the set of cycles allowing such zeros in this localized shooting problem has natural density zero. For fixed small tolerance \(\delta\) and large \(n\), the candidate \(\log n\)'s lie in intervals of width \(O(\delta)\) separated by a fixed positive period. Exponentiating and summing a geometric series up to \(n\le X\) gives \(O(\delta X+\log X)\) integers. Let \(\delta\to0\). This is not an exclusion of every cycle. The radial choices at different \(n\)'s need not lie on a continuous curve, so changing sign across cycles supplies no exact zero either.


## 9. Certificates and audit details

Run `sh check.sh` here with Python 3 and clang++ supporting C++17, assertions enabled. No network, external libraries or missing programs from the prior reports are needed. The logs are [scalar](scalar.log), [late](late.log), [one](one.log), [matrix](matrix.log), [signs](signs.log) and [bridge](bridge.log). Printed decimals are diagnostic. The interval inequalities are checked in the programs. The numerical hypotheses for the C++ proofs are correctly rounded IEEE binary64 basic operations and square root, nearest rounding, gradual underflow, no reassociation or contraction, as in P. The compile script disables fast math and contraction. No accuracy of the library power function or hypot is assumed. The former proposes a cube-root bracket verified by cubing, the latter proposes a basis inverted with intervals.

### 9.1. Scalar inputs and incoming end

I use the reviewed analytic arguments of P and A. [scalar.py](scalar.py) checks P (9) with the extrema rule of P §3.2, including **both** minima on the minus branch as required in RA, and checks the short sum, tail and height inequalities of A §1. It uses integer square roots, floors and rational arithmetic. The first half-cycle lower sum is greater than .07723 against a loss below .070. No large escape-window computation is needed.

At \(\psi=-m\pi\), \(w=(3T(m+\alpha))^{2/3}>44\), use P (20) for \(y=-z\) and velocity. For the two columns of the incoming data use the following bounds, on the whole tail.
\[
\begin{array}{c|cc}
 (\rho,L)_{-\infty}&\rho&L\\ \hline
 (1,0)&1+(5/64)w^{-2}&(5/16)w^{-3/2}\\
 (0,1)&w^{-1/2}+(1/64)w^{-5/2}&1+(15/64)w^{-2}
\end{array}
\]
with errors at most \(w^{-7/2}\) and \(w^{-3}\), respectively. The first column is twice the physical solution. Here is a verification. Put \(I(w^{-p})=w^{3/2-p}/(2p-3)\) for integration from minus infinity. Use \(w\le y\le w+.079/w\), by P (20). Positivity and (4) give \(\rho\le1.01\) for either column, by \(L-L_0\le 1.5\sup\rho\, I(w^{-3})\) and a second integration. More precisely with \(P_0=\rho_0+L_0w^{-1/2}\),
\[
 |\rho-P_0|\le .505 I(w^{-7/2})+.158 I(w^{-4})<.14w^{-2}.
\]
Also \(|K-1.5r^2w^{-3}|\le1.5(3\cdot.079+5/8)w^{-5}\). Thus replacing \(K\rho\) by \(1.5r^2w^{-3}P_0\) costs at most \(1.6 I(w^{-5})\) after integration. Replacing \(r^2\) by \(5/8\) costs at most \(3(3/16)w^{-3}\), by one integration by parts with P's primitive \(G_1\), bounded by \(3/16\). This proves the \(L\) column. With \(c=5/64\),
\[
 |y^{-2}-w^{-2}+2cw^{-4}|\le .05 w^{-6}
\]
by P (20) and the quadratic Taylor bound. In \(\rho'\) retain \(L_0(w^{-2}-2cw^{-4})\) and the displayed correction to \(L\) times \(w^{-2}\). The discarded terms cost at most \(2I(w^{-5})<w^{-7/2}\). This proves the table.

The start grid is transported to \(-T\) in variables \((z,v,\rho,L)\). All four are convex in \(\alpha\) and each is monotone there (increasing for \(v\), decreasing for the other three). For \(z,v\) use P §6.1 with time translated one cycle. On this range \(y\ge w>2.6\) and \(f_y\ge0,\ f_{yy}\le0\) for the positive height force. Its first parameter variation and that of its velocity are positive and the second variations nonpositive, by cooperative propagation from the truncated monopole start. For (4) both \(1/y^2\) and \(K\) are nonnegative decreasing convex functions of \(y\) on this range (differentiate \(y^2/(y^2+d)^{5/2}\), \(0\le d\le1/4\)). Composition with the increasing concave height and then Picard iteration gives the claim, since products of nonnegative decreasing convex functions are decreasing convex. Pass to limits as in P. This proves the endpoint hull rule for [matrix.cpp](matrix.cpp) and the two-secant rule of [one.cpp](one.cpp). In the latter, for each coordinate the slope from the left node to any point of the cell is enclosed between the preceding and current grid secants. The common within-cell parameter is retained as a linear term. Conversion to Cartesian uses
\[
 x=-z\rho,\qquad x'=-v\rho+L/(-z).
\]
Ordinary product remainders and the exact geometric remainder of the last reciprocal are put in the error box. The denominator \(-z\) stays strictly positive.

### 9.2. Integration

[proof.cpp](proof.cpp) supplies the intervals, the plain Taylor solver and the start. Each rounded endpoint is enlarged outwards by \(2^{-51}\) times its magnitude plus \(10^{-200}\) before the final rounding, leaving slack for both roundings. The two constants for \(\pi\) can be checked by the alternating arctangent series in the Machin identity. On the \(\pi/1024\) mesh, cosine and sine of twice the folded anomaly use degrees 40 and 41 on \([-\pi,\pi]\) with \(10^{-25}\) remainder. The full-step bounds use \(|r_\psi|\le1,\ |r_{\psi\psi}|\le2\). In [late.cpp](late.cpp) the scaled cosine and sine series use degrees 48 and 49 on \(0\le s\le6.25,\ q_0\le21/32\) with error allowance \(10^{-19}\) each (bound the next terms using \(6.25\sqrt{21/32}<5.07\)). The tube for \(U,U'\) uses \(|U'|\le1,\ |U''|\le1\) by the scaled oscillator integral. In both versions \(r''=2-4q_0r\), with \(q_0=1\) on the ordinary mesh.

All solvers use normalized Taylor coefficients through degree 12 at the initial state, plus degree 13 on a tube for the whole step times the thirteenth power of the step. A product is convolution, derivatives use division by the new order when integrating, and \(g=a^k\) uses
\[
 n a_0 g_n=\sum_{i=1}^n ((k+1)i-n)a_i g_{n-i}.
\]
The recurrence follows from \(ag'=ka'g\). In the plain solver a trial position radius gives acceleration bounds hence velocity bounds throughout until first exit. The strict integrated velocity test prevents that exit. The same test then applies to the linear pair using its position radius and the corresponding coefficient bounds. In the planar certificate the tube uses strict containment of initial box plus time interval times field on the tube. Failed steps do not advance the solution.

[center.cpp](center.cpp) transports a set \(c+d t+B E,\ |t|\le1\) with two 2-dimensional rotated error boxes. If \(P_h\) is the degree 12 step polynomial, enclose it by \(P_h(c)+[DP_h]d t+[DP_h]BE\) with the derivative on the hull of the input. This is the mean value formula. The derivative is computed by Taylor recurrence on the variational equations, i.e. it differentiates the polynomial, so no extra derivative remainder is needed. Writing \(g=q^{-3/2}, f=q^{-5/2}\), the acceleration derivatives are
\[
 -2g+6z^2 f,\qquad xz(6f-7.5r^2 f/q),\qquad -2g+1.5r^2 f
\]
in lower triangular order. The propagated first column of each diagonal block proposes the new pair of perpendicular axes. Transform the old errors, recentring, slope errors and remainder by the interval inverse, dividing by the actual sum of squared components. In [bridge.cpp](bridge.cpp) a full four-dimensional version uses the Cartesian derivative of each pole field, and proposes axes by Gram–Schmidt. For proposed matrix \(B\) the enclosure of \(B^t\) times the error is corrected for \(d=\|B^t B-I\|_\infty<1\) by adding the sup bound times \(d/(1-d)\) in each coordinate, by the geometric series. The step times there are exact dyadics.

For the matrix the edge signs at 0, including positive velocity up to that section, bracket the unique crossing there. In the \(m=384\) run the resulting incoming columns have
\[
 a_1\in[.356897,.356951],\quad c_1\in[-.624457,-.624354],\quad
 b_1\in[.795146,.795221],\quad d_1\in[1.410546,1.410687].
\]
Use the unrounded intervals and \(\det C=1\) in §3. [signs.cpp](signs.cpp) also brackets actual scalar brakes by opposite velocity signs at parameter endpoints, checking the full closed interval for the indicated sideways sign. When a step can contain zero it requires strict sign of the axial velocity. Successive zero directions alternate, so the number of runs of signs on those steps bounds the zero count above. Endpoint sign gives parity. For the two-crossing example one must additionally exclude **zero** crossings. A trajectory staying negative from \(-T\) has strictly increasing positive velocity throughout, impossible at a brake. These checks use the entire interval, regardless of how many roots it contains.

## 10. Structural tests, limits of inference and other triangles

**Sign and comparison.** At fixed crossing count even the sign of \(x'\) at a scalar brake is not universal. The following are existence brackets from [signs.log](signs.log), with the physical factor \(1/2\) restored.

| crossings | apocentre \(k\) | intercept fraction | enclosure for \(x'\) at a root |
|---|---|---|---|
| 1 | 1 | \([50,51]/256\) | \([.20,.24]\) |
| 1 | 2 | \([24,25]/256\) | \([-.024,-.0025]\) |
| 2 | 1 | \([103,104]/256\) | \([86,103]\) |

Two-crossing examples with negative \(x'\) follow from the palindromic construction and (5). The negative sign is strict for sufficiently high finite examples. In particular a proof based on a prescribed sign for each crossing count, or positivity of every transfer across a core in the \((\rho,L)\) quadrant, fails. On a single leg (4) has positive off-diagonal entries, but the transformation is singular at zero. The signed Wronskian's derivative in (3) involves the changing product \(xz\). Its integral is not sign definite. Sturm comparison with the axial equation does give an ordering of oscillations. For example on an interval between consecutive sideways zeros there must be an axial zero by the strictly larger axial restoring coefficient on an open subinterval. It supplies no strict exclusion of a common Neumann endpoint after different numbers of zeros. Even constant restoring frequencies in ratio \(3:1\) allow a common later Neumann condition from Neumann data. This last example concerns the comparison principle alone.

**Rotation and exact zeros.** A rational-angle proof or disproof would need more than finite enclosures. Transcendence of \(\pi\) by itself says nothing about whether \(d\) is the cosine of a rational multiple of \(\pi\). The symmetry, Wronskian and bounds above also admit rational angles, by choosing such an angle in the interior and rescaling the axes. I have no proof for the exact \(\theta/\pi\) beyond the finite denominator exclusion. Irrationality would settle every fixed all-high test (5), with no positive uniform lower bound since multiples come arbitrarily close to integers by pigeonholing. Rationality would produce zero tests at infinity, not actual finite brakes. Neither case handles arbitrary finite-height blocks, the singular connection, or accumulated errors for an unbounded number of passages. There is no general logarithmic breakdown time proved by the note. Elliptic powers themselves are bounded, and Gronwall upper bounds on a varying itinerary are not lower growth bounds.

**Zero angular momentum, parameter counting and exact symmetry.** Zero total angular momentum eliminates one velocity, as (1) shows. At simultaneous radial maxima or minima one tangential velocity still remains. The construction of §8 illustrates how small it can become outside the axial model. In the outgoing Euler problem the transverse exponents in log time solve \(\lambda^2+\lambda+k_*=0\), \(k_*=\sum(e_*\pm1/2)^{-3}-2>1/4\). A decaying oscillation does not supply a sign law either. Counting two equations in one real parameter is a heuristic for nongeneric coincidence. Even an isolated coincidence is consistent with that count, and a countable list of tests can have no common uniform neighborhood of exclusion. A second exact rest would give the reflected orbit with zero momentum and all conserved quantities unchanged. No contradiction follows from the continuous modification of the heavy ellipse. I find no structural exclusion for all passage counts. The sign examples disprove particular candidates, not the possibility of another invariant.

**Non-thin cases.** The exact equations, reversal criterion and angular constraint hold at all mass ratios in P. The perturbative and clock conclusions here have no uniform extension to thick triangles. A separate elementary case is the isosceles right endpoint \(A=b\). The two equal masses at the ends of the hypotenuse remain symmetric about its perpendicular bisector, with the third body on the bisector. Their half-separation \(h>0\) has \(h''\le -b/(4h^2)\) from mutual attraction alone. From rest it must collapse in finite time unless a collision occurs even earlier. This gives classical nonperiodicity there. For other non-thin triangles I get no new general exclusion.

**Numerical versus proved.** The original three Python searches are ordinary floating-point explorations and are not used for a certificate. The local exploratory files in `work/` were used to choose brackets or as scratch files and are outside the proofs. All quantitative conclusions used above are either inequalities in the text, reviewed inputs with the cited qualifications, or from the supplied checks. The conjectural step would be to rule out exact tangential zeros in the remaining real shooting problems, including the singular one. The existence of the one-passage planar connection makes a proof using only the two regular tests incomplete.
