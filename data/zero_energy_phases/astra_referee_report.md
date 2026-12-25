# Referee report on ZERO_ENERGY_PHASES.md

**Decision — major revision.** I would reject the present proof of Theorem 3. The numerical observation at lines 76–78 is insufficient even if its two outcomes are correct. There is also a global problem with the proposed event index on the phase circle, a missing theorem on approach to collision, and a missing passage from an exit near the saddle to the two asserted outcomes. I give a replacement proof below, including a reproducible interval certificate.

I found **no FATAL defect in the three theorem statements** with the time and incoming-data conventions below. I use **REPAIRABLE** for a gap or incorrect assertion for which I give a fix, even where the gap breaks the submitted proof. **MINOR** denotes a clarification or a check that survives scrutiny. Line numbers refer to the supplied draft. I take the imported matching and escape results with their stated repairs as inputs. No network or CAPD was used. The missing external certificate files for the eight phases are unnecessary for the proof here.

**One literal claim is false.** The phase \(\chi/(2\pi)=0.455001\) is inside the printed first-pass escape window and turns back after one crossing. See §9.2 for two validated runs. The branch certificates are in §5, the passage and continuation arguments in §§6–7 and the conversion to periods in §8.

## 1. Normalizations and Theorem 1

**REPAIRABLE (12–20, 33).** A zero limiting energy by itself leaves a translation constant undetermined. Prescribe arrival from the negative side with
\[
 z=-y,\qquad \theta+y^{3/2}/3\longrightarrow0,\qquad
 s+\sin s=4t,\qquad t=\theta+a,\quad a=\chi/4 .
\]
Here and below \(t\) in the restricted problem denotes the clock with the binary fixed. Its period is \(P=\pi/2\). Work on the lift \(a\in\mathbb R\), modulo simultaneous translation of \(a,t\) by \(P\). Define the positive-energy analogue using the radial Kepler flight time in §2. In particular \(\theta\bmod P\) with arbitrary varying \(\chi\) is **not** a common binary phase coordinate. Use \(t\bmod P\) in the area argument.

**MINOR (24–29), the conditional implication survives.** On the outward leg,
\[
 \frac{dH}{d|z|}=\frac{2}{z^2}\left[1-\left(1+\frac{r^2}{4z^2}\right)^{-3/2}\right]\ge0.
\]
A strict positive value implies no turn, speed bounded below and escape. Thus membership in \(E\) has a finite witness on a regular segment. Earlier times far down the incoming tail are uniformly safe. On the remaining compact segment the squared light-to-heavy distance \(z^2+r^2/4\) has positive minimum. This also proves openness.

Take any sequence with \(B\to0\) and intercept tending to a point of \(E\). Use INCOMING_TAIL Theorem 1 with SQUARE_FAMILY §2a, including the tilted initial ray, the normalized orbit at infinity, and compactness in Levi–Civita (LC) time. Stop at an actual classical collision if there is one. Otherwise the full incoming state converges. In the scaled Jacobi equations the inner forcing carries a factor \(B\). In LC coordinates the outer variables and time have smooth equations on the indicated tube, including zero binary separation. Continuous dependence on a slightly extended compact LC interval suffices. The limiting physical clock is strictly increasing with isolated zero derivatives. Uniform convergence of increasing clocks implies uniform convergence of inverses on interior compact ranges, by bracketing with the limit clock at arguments displaced by \(\pm\epsilon\). There is no claim about convergence of unregularized inner velocities at binary collision.

Take a *single* sufficiently late comparison instant off binary collision for this limiting orbit. Write \(w=d|z|/d\theta>0\). In ESCAPE_CRITERIA take \(\eta=1/B\). Then
\[
 Be\to-2,\quad R/B\to2,\quad s_0/B\to|z|-2,\quad
 B\delta\to w^2/2-2/(|z|-2)>0 .
\]
The last strict inequality holds sufficiently far out by the retained positive energy. The tidal allowance scales as \(B\sqrt B/(B^{-1/2}B^2)=O(1)\), against a margin asymptotic to \(1/B\). This gives escape or inner collision, excluding a classical period. A sequence of failures on compact \(K\subset E\) has a subsequence of exactly this kind. There is no need to put all phases off binary collision at a common terminal instant.

An open full-measure subset of the circle contains a finite union of closed arcs of relative length \(>1-\epsilon\), by retaining finitely many components and trimming. Apply EXPLICIT_SKINNY_FAMILY (3)–(7) to that **fixed finite union**, then let \(\epsilon\downarrow0\). The conclusion concerns natural density. The premise remains open.

## 2. Incoming coordinates and analytic dependence

**REPAIRABLE (35–41, 61).** Two separate facts are needed. The section area must pull back to a nonsingular measure in the positive-energy parameters. At zero energy one needs analyticity in the *intercept* at fixed binary events. Neither follows just from continuity in SQUARE_FAMILY §2a or from analyticity of a graph in a different coordinate.

Write \(f(t,y)=-2y/(y^2+r(t)^2/4)^{3/2}\). Put \(T=a-t\), and define \(b=b_h(T)\) by
\[
 T=\int_0^b (2h+4/\xi)^{-1/2}\,d\xi .
\]
Normalize the incoming solution by \(t+\int_0^y(2h+4/\xi)^{-1/2}d\xi\to a\). For fixed \(h\), changing the origin of the Kepler clock only translates the phase. With \(y=b+g\) use the Volterra equation
\[
 g(t)=\int_{-\infty}^{t}(t-u)
 \left[f\big(u,b_h(a-u)+g(u)\big)+2/b_h(a-u)^2\right]du .
\]
For the converse, integrating the outer energy derivative on the incoming tail gives \(H=h+O(y^{-3})\). The flight-time error from infinity is \(O(y^{-1/2})\) for \(h=0\), \(O(y^{-2})\) for fixed \(h>0\). With the normalization these give the decay below and justify the two zero integration constants.

* For \(h=0\), \(b=(3T)^{2/3}\). Allow \(a\) in a bounded complex disk about any real center and keep the integration times real. On \(t<-T_0\) use the norm \(\sup |t|^{2/3}|g|\). The inhomogeneity is \(O(|t|^{-8/3})\). On any fixed ball the derivative bound is \((4/9+o(1))|t|^{-2}\), uniformly with the analytic branches near positive real values. The double integral of \(|u|^{-8/3}\) is \((9/10)|t|^{-2/3}\). Choose a large ball and then \(T_0\) large. The contraction constant tends to \(2/5\). Iteration gives holomorphic dependence on \(a\) for both \(g\) and \(g_t\). No complex extension of the prescribed \(r(t)\) is involved.
* For \(h>0\) work locally away from zero and set \(c=\sqrt{2h}\). Then \(b=cT+O(\log T)\), \(b_T=\sqrt{2h+4/b}\), \(b_{TT}=-2/b^2\), \(\partial_h b=O(T)\), \(\partial_h b_T\to1/c\). These follow by differentiating the flight integral. With weight \(|t|^2\) the inhomogeneity is \(O(|t|^{-4})\) and the Lipschitz coefficient inside the integral is \(O(|t|^{-3})\), giving a contraction factor \(O(1/T_0)\). The same bounds hold on sufficiently small complex parameter disks. To see uniform inversion there, write the integral as \(b\int_0^1 (2h+4/(bq))^{-1/2}dq\) in a sector about the positive ray. It is \(b/c+O(\log |b|)\) by splitting at \(1/|b|\), with derivative \(1/c+O(1/|b|)\). Solving by subtracting the error from \(cT\) contracts on a disk of radius \(C\log |T|\) there. Consequently \(g=O(|t|^{-2})\), \(g_t=O(|t|^{-3})\) with the same bounds on first parameter derivatives by Cauchy estimates. Only real differentiability is needed for the area argument.

At fixed early time, \((z,v)=(-b-g,b_T-g_t)\) with signed \(v=z_t\). The Jacobian with columns \((a,h)\) has determinant tending to \(-1\), since the cross term is \(O(T)O(T^{-2})\). The fixed-time flow has determinant one, so the parameter determinant is exactly \(-1\) wherever continued at fixed time. This supplies the missing measure transfer, including the factor \(da=d\chi/4\).

**REPAIRABLE (61), cube roots.** At fixed \(\theta\) the inverse of \(s+\sin s\) has a cube-root singularity as \(\chi\) varies through a collision phase. The event *times* \(\theta_m=(m\pi-\chi)/4\) themselves are affine. After the tail construction at fixed \(t\), propagate in \(s\) by
\[
 z_s=(r/2)v,\qquad v_s= -rz/(z^2+r^2/4)^{3/2}.
\]
This is analytic through \(r=0,z\ne0\), including as a map between fixed values of \(s\). All binary events used below are fixed values of \(s\). The same argument transports the positive-energy charts. Analyticity at arbitrary fixed \(\theta\) is neither used nor justified.

## 3. Pair and triple collisions

**REPAIRABLE (41, 61, 65–67).** Listing two possible ratios and linearizing at one of them does not classify all singular approaches. The sign can also be negative. Here is a classification, including a local isolation argument for the collision locus.

Fix one binary collision at \(t_c\), write \(u=\operatorname{sgn}(t-t_c)\sqrt r\) in a neighborhood on either side and \(A=\sqrt{1-u^2}\). The exact clock is \(dt/du=u^2/A\), since \(|dr/dt|=2\sqrt{(1-r)/r}\). On the incoming side set
\[
 \sigma=-\log(-u),\quad x=z/u^2,\quad p=x_\sigma,\quad
 v=A(2x-p)/u,\quad L=\sqrt3/2 .
\]
Then, with dots denoting \(\sigma\) derivatives,
\[
 \dot u=-u,\quad \dot x=p,\quad
 (1-u^2)\dot p=(1-2u^2)p+F(x),\quad
 F(x)=2x[1-(x^2+1/4)^{-3/2}].
\]
In particular the autonomous extension is analytic at \(u=0\). Use
\[
 V(x)=-x^2-2/\sqrt{x^2+1/4},\qquad
 \mathcal E=(1-u^2)p^2/2+V(x),\qquad
 \dot{\mathcal E}=(1-u^2)p^2.
\]

1. Every solution has a finite limiting \(z\) at the event. Indeed \(|z_{tt}|\le 8/r^2\) gives \(v=O(1/|u|)\) by integration and \(z-z_c=O(u^2)\). On compact intervals away from pair events the acceleration is bounded. If \(z_c\ne0\), the velocity also has a finite limit and the regularized solution continues. If \(z_c=0\), both \(x,p\) are bounded, including for a putative solution with infinitely many crossings.
2. In the latter case the compact connected omega limit set lies in \(u=0\) and has constant \(\mathcal E\). Invariance gives \(p=0,F(x)=0\), hence convergence to one of \(0,\pm L\). Near zero, \(V\) has a strict local minimum. Monotonicity forbids approaching it except on \(x=p=0\), excluded by uniqueness from arrival. Thus every incoming triple has a definite eventual sign and approaches one of \(\pm L\). It has only finitely many earlier crossings. On a regular compact interval crossings are simple, cannot occur at a pair event, and cannot accumulate.
3. At either nonzero equilibrium \(F'=9/2\), with eigenvalues \(-1,(1\pm\sqrt{19})/2\). The analytic hyperbolic stable manifold has dimension two, with the \(u\) direction tangent. Its slice at fixed small negative \(u\) is an analytic curve, cut out by one regular equation. The one-dimensional unstable manifold lies in \(u=0\). These statements use the ordinary local analytic stable/unstable manifold theorem for a hyperbolic equilibrium.

**REPAIRABLE, global versus local stable sheets.** A local stable equation is useful only if nearby colliders must belong to that sheet. Around the chosen saddle take small smooth coordinates \((b,d)\), one unstable and two stable coordinates, straightening both manifolds to the axes. Use an eigenbasis for the stable linear block, whose eigenvalues are distinct and negative. In a small product box the equations give
\[
 (\lambda-\epsilon)|b|\le \frac{d}{d\sigma}|b|\le(\lambda+\epsilon)|b|,\qquad
 \frac{d}{d\sigma}\|d\|\le-c\|d\|,\qquad
 \lambda=(1+\sqrt{19})/2,\quad c>0 .
\]
Indeed each block vanishes when its own coordinate is zero, so factoring that variable leaves an arbitrarily small perturbation of its linear block. Use one-sided inequalities at zero. Follow the colliding reference orbit into the interior at fixed negative \(u\). Nearby data on \(b=0\) collide. All other nearby data exit at one of \(b=\pm b_0\), with exit time tending to infinity and stable coordinates tending to zero. This is uniform as the entry data approach the reference point, by the upper exponential bound on \(|b|\) and the contraction of \(d\).

At **both** limiting exit points \(\mathcal E>V(L)=-11/4\), by strict increase along the nonconstant unstable orbit from \(\sigma=-\infty\). The same strict inequality holds at all sufficiently close exits. It precludes a triple at this pair event, even via the opposite saddle. This proves the required local equivalence, and rules out extra sheets accumulating at the given collider. It also supplies the uniform exit result needed in §6. The argument does not require transverse intersection of the incoming curve with the stable sheet.

## 4. Theorem 2

**MINOR (35), the flux survives.** Use \(z=0,\ r>0,\ v\ne0\). The extended field \(((r/2)v,-rz/(z^2+r^2/4)^{3/2},1)\) in \((z,v,s)\) is divergence free even through regular pair events. The section flux in absolute value is
\[
 |v|(r/2)\,dv\,ds=|v|\,dv\,dt .
\]
This follows by carrying a thin flow tube between the transverse sections, or contracting volume with the field. Identify the two orientations by \((z,v)\mapsto(-z,-v)\), a symmetry, and reduce time modulo \(P\). The resulting first return is a one-to-one partial map, since a regular point has a unique preceding crossing if one exists. The quotient retains \(v\,dv\,dt\) for positive speed. No division at \(r=0\) occurs. From §2, arrival parameters mapped to first regular crossing have this absolute area element equal to \(da\,dh\). Equivalently carry flux from a fixed early time slice, where the parameter Jacobian has modulus one.

**MINOR (36–38), the near-collision exit estimate is valid.** For \(r_0>0\), \(|(r^{3/2})_t|\le3\). On \(0\le\Delta t\le r_0^{3/2}/8\) this gives \(r\ge r_0/2\). Then \(|z_{tt}|\le32/r_0^2\). Orient outward to the right from zero with \(v_0=C/\sqrt{r_0}\). Throughout this interval \(v\ge(C-4)/\sqrt{r_0}\) and at its end \(z\ge(C-4)r_0/8\). Thus
\[
 H\ge\big[(C-4)^2/2-16/(C-4)\big]/r_0>0\qquad(C\ge8).
\]
The same bound holds for every larger speed with its own \(C\). Hence the returning domain has area at most \(32\int_0^P dt/r=32\pi\). The removed \(r=0\) line consists of triples on this section.

**REPAIRABLE (39–40).** “Whose past is an arrival” must mean *first* crossing from infinity. If it just means an orbit having arrived in the remote past, its second crossing has a preimage and the proposed disjointness argument is circular. Take the larger Borel set of all points with no predecessor and with all positive iterates defined. The finite return domains and their images are open by transversality and regular dependence on any one finite excursion. This gives measurability by countable operations. If the images at \(i>j\) meet, injectivity cancels \(j\) iterates, producing a predecessor for a member of the set. Thus all forward images including iterate zero are disjoint inside \(D\), have equal area, and have area zero. A first arrival cannot have an earlier crossing even in the quotient, by backwards uniqueness and symmetry.

**REPAIRABLE (41).** One cannot discard collision at first arrival with the section argument. Work instead in the early fixed-time charts of §2. For a fixed future binary event each collider is carried by a regular flow diffeomorphism to the fixed pre-event slice of §3, where changing from \((z,v)\) to \((x,p)\) is invertible. The local stable curve therefore pulls back to a regular curve in \((a,h)\). Use a countable subcover and countably many events. This includes collisions after any number of earlier passages. An exactly parabolic future goes to one side and eventually enters the analytic outgoing graph of PARABOLIC_MANIFOLD Lemma 1 at a fixed binary phase. Indeed \(H=O(|z|^{-3})\) there by integration from infinity, giving the required parabolic sector. Pull back from countably many late apocentres on both sides, using only regular segments. These sets are null. The latter exclusion is needed for a claim of hyperbolic escape.

Finally, an arrival must reach the plane in finite time or suffer a triple, since on the negative side \(v>0\) increases. Infinitely many crossings cannot accumulate at finite time by §3. After a final regular crossing, signed outward speed decreases until a turn, which would force another crossing or a triple. Remaining forever on that side while bounded and increasing in distance is impossible by a uniform inward acceleration once away from zero. Thus the remaining orbits escape, with positive limiting speed except for the parabolic curves. This proves the area claim even counting oscillatory infinite returns as capture. It says nothing by itself about the line \(h=0\).

## 5. The two branches, with an integer interval certificate

**REPAIRABLE (69–78).** Finite tangent offsets, changing a tolerance and observing a few zeros do not enclose the unstable manifold or prove convergence. The following replaces that input completely. The program uses a different normalization from triple_collision_branches.py.

### 5.1 The actual unstable manifold

For the parabolic binary use \(u=(3(t-t_c))^{1/3}\) signed, \(r=u^2,\ dt/du=u^2\). The incoming shape system is precisely the \(u=0\) boundary system of §3, \(\dot x=p,\ \dot p=p+F(x)\). Orient so the incoming saddle is \(+L\). Put \(x=L+Y(w)\), \(Y=w+O(w^2)\), \(p=\lambda D Y,\ D=w\partial_w,\ \dot w=\lambda w\). The homological equation is
\[
 (\lambda^2D^2-\lambda D-9/2)Y=N(Y),\qquad
 N(Y)=F(L+Y)-(9/2)Y.
\]
The coefficient of order \(n\ge2\) on the right uses only earlier coefficients. Divide by \(d_n=(n\lambda)^2-n\lambda-9/2\ge d_2>0\).

Here is a convergence and truncation proof. Take \(R=1/16,\ \rho=1/8\). In the sum-of-absolute-coefficients norm weighted by \(R^n\), for argument of norm at most \(\rho\), the nonlinear terms have majorant
\[
 M(\rho)=2\left[(L+\rho)\{(1-2L\rho-\rho^2)^{-3/2}-1\}-3L^2\rho\right].
\]
Indeed expand the inverse power about one, replace each binomial coefficient by its absolute value and remove the sole linear contribution. The program checks a positive radicand and \(R+M(\rho)/d_2<\rho\). Induct on the partial sum degree by substituting the preceding polynomial into \(N\). All partial norms are at most \(\rho\). This proves convergence, the differential equation in the open disk, and by backward convergence and the tangent, the local unstable parameterization. At \(w=\pm1/32\), after degree \(m\), the absolute errors in \(Y,p\) are at most
\[
 \rho\,2^{-(m+1)},\qquad \lambda\rho(m+1)2^{-(m+1)}
\]
since \(n2^{-n}\) is decreasing there. For the entire earlier piece \(u\le-1\), take \(w=w_0(-u)^{-\lambda}\), so \(x>0\). Set \(w_0=\pm1/32\) at \(u=-1\). The initial state is \(z=x,\ v=p-2x\). Other points on the same branch change the choice of scale.

### 5.2 What validate.py checks

All intervals have integer endpoints in units of \(2^{-192}\). Division uses floors and negated floors, with positive denominators enforced. Square roots use integer square roots of the scaled radicands with a ceiling for the upper end. Multiplication takes all four endpoint products. Decimal printing also rounds out. No floating-point library, solver output or imported starting boxes enter this calculation.

* The routine start computes the above series through degree 112, with powers of \(w_0\) included. Write \(X=L+Y,\ Q=X^2+1/4,\ B=Q^{-3/2}\). For \(n>0\) use
  \[
  B_n=-\frac{\sum_{j=1}^n(2n+j)Q_j B_{n-j}}{2nQ_0},
  \]
  from \(2QB'=-3Q'B\). With \(X_n\) temporarily zero the right side for the shape equation at order \(n\ge2\) is \(-2(XB)_n\). Restoring \(X_n\) adds \(2LX_n\) to \(Q_n\) and \(-3LX_n\) to \(B_n\). The code includes both infinite tails.
* In signed \(u\) it integrates
  \[
    z_u=u^2v,\qquad v_u=-2u^2z\,q^{-3/2},\qquad q=z^2+u^4/4 .
  \]
  For each step of length \(h=1/256\), tube checks strict inclusion of the starting box plus \([0,h]\) times the vector field range inside a proposed box, with \(q>0\) on it. This first-exit test proves existence there and bounds the entire step, including the center \(u=0\). Taylor coefficients are normalized derivatives, calculated by convolution and the same inverse-power recurrence. Horner evaluation uses orders 0 through 13 at the start and order 14 over the whole tube for the Taylor remainder. The two component remainder evaluation times may differ.
* A failed inequality aborts. The following are weakened outward bounds from validation.log. The second run in refined.log halves the step, increases the series degree to 128 and uses remainder order 16. It is a consistency check using the same implementation.

| Branch | Steps | Tube lower bound for \(q\) | \(z(0)\) | Terminal test |
|---|---:|---:|---|---|
| \(+\) | 384 | \(>0.002792\) | \([0.09840698,0.09840700]\) | \(u=1/2,\ z<0,\ H\in[17.41895528,17.41895529]\) |
| \(-\) | 448 | \(>0.001387\) | \([-0.03967944,-0.03967943]\) | \(u=3/4,\ x\in[0.70990426,0.70990428],\ \mathcal E_+\in[-2.805824,-2.805823]\) |

### 5.3 Deductions beyond the finite computation

For \(+\), the code bounds \(v<0\) on **every tube**. Together with positivity at \(u=0\), negativity at the terminal point and the incoming series this gives exactly one crossing, strictly after binary collision. Strict outward \(H>0\) gives permanent escape by §1 even for the parabolic binary.

For \(-\), use \(\tau=\log u\) on \(u>0\), \(p_+=x_\tau=uv-2x\). Then
\[
 x_\tau=p_+,\qquad (p_+)_\tau=-p_++F(x),\qquad
 \mathcal E_+=p_+^2/2+V(x),\quad (\mathcal E_+)_\tau=-p_+^2 .
\]
The tested point has \(0<x<L\) and \(\mathcal E_+<-11/4\). It is trapped in a compact sublevel component strictly inside \(|x|<L\), since \(V(\pm L)=-11/4\). The limit-set argument from §3 now forces \(x,p_+\to0\). The linearization has eigenvalues \((-1\pm i\sqrt{55})/2\). After a real linear change to rotation and contraction, the polar equations are \((\log R)'=-1/2+O(R^2)\), \(\varphi'=\sqrt{55}/2+O(R^2)\), choosing the angular orientation. The trajectory cannot hit the origin by uniqueness. There are infinitely many transverse zeros. Moreover \(R^2\) is integrable eventually, yielding a nonzero leading oscillatory amplitude for \(z\), with power \(1/2\) and logarithmic frequency \(\sqrt{55}/6\) in \(t-t_c\). The decimal 1.23 in the draft is imprecise.

**Scope.** The code certifies two finite, nonsingular enclosures and strict tests. The manifold bound, crossing count, escape and infinite oscillation use the analytic deductions above. This certifies the two parabolic-pair branches up to sign reflection and scaling. It does not integrate the true three-body orbits or establish any almost-everywhere result by sampling.

## 6. Uniform passage from the elliptic problem to those branches

**REPAIRABLE (66–72).** The unscaled elliptic binary is never the parabolic binary on an interval. The conclusion is a rescaled compact-interval limit. Use the two exit faces in §3. On either selected face the shape converges uniformly to its one limiting point. The incoming scale \(\delta=-u_{\rm exit}\to0\). If necessary reflect \(z,v\) to put the limiting saddle at \(+L\).

Write \(U=u/\delta,\ Z=z/\delta^2,\ W=\delta v\). At \(U=-1\) the data are \(Z=x,\ W=\sqrt{1-\delta^2}(p-2x)\). The exact equations become
\[
 Z_U=\frac{U^2W}{\sqrt{1-\delta^2U^2}},\qquad
 W_U=\frac{-2U^2 Z}{\sqrt{1-\delta^2 U^2}(Z^2+U^4/4)^{3/2}} .
\]
The limiting face point can be taken on the local series by choosing the box small. Its parameter \(w_e\) may differ from the tested \(w_0\) of the same sign. With \(k=(w_e/w_0)^{1/\lambda}>0\), the normalized solution is \(Z(U)=k^2 z_0(U/k),\ W(U)=v_0(U/k)/k\), since the incoming unstable parameter at \(U=-1\) is then \(w_0 k^\lambda\). Take the faces small enough that \(k\le1\). This covers the earlier part by the series and the rest by §5.

There is positive clearance from the joint singularity on **each fixed compact** tested interval in \(U\). Smooth dependence therefore passes through \(U=0\). The elapsed physical clock is given by \(dt/dU=\delta^3 U^2/\sqrt{1-\delta^2 U^2}\). For \(+\) a strictly positive rescaled outward energy is reached within \(O(\delta^3)\) of \(t_c\), and the actual restricted \(H\) there is at least \(c/\delta^2\). It precludes all later rests and triples. For \(-\), prescribe **any finite number** \(m\) of post-event crossings. Choose disjoint sign brackets on the limiting branch up to a finite \(U_m\), then take \(\delta\) sufficiently small. All \(m\) occur before any prescribed later binary event a fixed positive time away. Uniformity for that \(m\) holds on the indicated exit side. No uniform-in-\(m\) shadowing or infinite oscillation of an elliptic near-miss is required. Even a sequence alternating between the two sides admits a fixed-side subsequence.

## 7. Theorem 3, the bad set

**REPAIRABLE (57–65), the continuation in the draft is ill-defined.** There are infinitely many apocentres with \(\theta\le\Theta\). Further, following one labeled event around the phase circle changes its index. A cut at the origin or at the time cutoff might produce a spurious endpoint with no triple collision. Here is a replacement that handles both problems.

For a fixed integer \(j\), use the **fixed** event
\[
 s_j=j\pi,\qquad t_j=j\pi/4,\qquad \theta_j(a)=t_j-a
\]
on the real lift of §1. Even \(j\) denotes apocentre, odd \(j\) pair collision. For now remove the time cutoff. Let \(U_j\subset\mathbb R\) consist of arrivals regular at every earlier binary collision. This is open. Locally the common incoming tail covers all sufficiently early times, and only finitely many events remain to check by continuous dependence. Its missing points have a first triple at some strictly earlier event. Section 3 excludes any other finite obstruction.

In \(U_j\) define \(B_j\) by \(v(t_j)=0\) for even \(j\), and by triple collision at \(t_j\) for odd \(j\). Each is relatively closed. At a regular orbit continuity extends a little past the event. At a triple the incoming side and the local stable equation in §3 apply. Near every point of \(B_j\) the condition is the vanishing of one real analytic function of \(a\), by §§2–3. A nonisolated zero implies an interval of zeros. The relative interior of the locus is then also closed in that component, since every limit of interior points belongs to the locus and the local analytic equation vanishes on a sequence accumulating there. Thus any nondiscrete case gives a whole component \(J\) of \(U_j\) in \(B_j\). This uses no global analytic defining function.

It cannot be \(J=\mathbb R\). As \(a\to+\infty\) the fixed event lies arbitrarily far back on the uniformly regular, strictly incoming tail. Uniformity follows by translating the time origin by integer multiples of \(P\) and using a bounded set of intercepts. This obstruction replaces the citation of \(j=4\) in the draft. Any proper nonempty interval component has at least one finite endpoint \(a_*\). It lies outside \(U_j\), so its orbit has a first triple at some \(t_i<t_j\).

**REPAIRABLE (64), crossing count.** On this putative \(J\) count ordinary zeros strictly before \(t_j\), excluding a possible terminal triple. The count is finite and locally constant. On regular compact segments transversality and compactness give this, and the far tail is uniformly zero-free locally. For a terminal rest \(z(t_j)\ne0\) by uniqueness. For a terminal triple the nearby colliders in \(J\) enter the same stable sheet and stay in a box with \(x\) bounded away from zero all the way to the event. Thus no crossing can enter through the singular endpoint either. Merely invoking uniqueness at a regular zero misses this second argument. Connectedness gives a single finite count on \(J\).

Approach \(a_*\) from \(J\). The approaching orbits are regular at \(t_i\) and must exit as in §6. On the plus side they escape strictly before \(t_j\), incompatible with either target condition. On the minus side they exceed the common crossing count already before \(t_j\), by taking \(m\) larger than that count. The time gap is at least \(\pi/4\). Neither side works. This rules out every such component, without induction on the number of earlier collisions.

**MINOR (58–64), infinitely many components pose no problem once this is done.** Each open set in the real line has at most countably many interval components. Discrete subsets of them are countable. The countable union over all \(j\), projected to the circle, is still countable. In fact this proves countability for all finite rest and triple events together. Such a union need not be closed or suitable for direct equidistribution.

**REPAIRABLE (58–59), the time cutoff matters for closedness.** Keep just events with \(\theta_j(a)\le\Theta\) and take the union on the circle, including the earlier triples. Denote it by \(B_\Theta\). For a convergent sequence in it take bounded lifts converging to a lift of the limit. There is a common early cutoff by §2, hence only finitely many relevant indices. Pass to a constant index. The time inequality persists. If the limit is outside \(U_j\), a strictly earlier triple qualifies. Otherwise relative closedness gives the event itself. Thus \(B_\Theta\) is **compact and null**. An infinite pileup of components at a triple cannot spoil this conclusion. Equidistribution would not control hits of an arbitrary countable dense set.

## 8. Theorem 3, true brakes and units

**REPAIRABLE (50–57).** Let \(t_{\rm ph}\) be physical time in the normalization with hypotenuse and its mass one. Here
\[
 B=B_n=\frac{4n}{4n^2+1},\quad
 t_{\rm ph}=t_{\rm mono}(B)+B^{3/2}\theta,\quad
 \Omega_B=\sqrt{8M},\quad M=1+\sqrt{1-B^2}.
\]
Use the exact collapsed-pair reference time, with \(2\pi F(n)=\Omega_B t_{\rm mono}/B^{3/2}\) before reduction. A precise, slightly stronger assertion is that the set of \(n\) admitting a positive classical period \(T_n\) with
\[
 T_n/2\le t_{\rm mono}(B_n)+B_n^{3/2}\Theta
\]
has natural density zero for each fixed finite \(\Theta\). If using the original integer side lengths and masses with the same gravitational constant, multiply the whole right hand side by \(4n^2+1\). Scaling lengths and masses together scales times by the same factor. A fixed additive physical-time allowance in normalized units would give a growing scaled horizon.

* For a classical release from rest, uniqueness and time reversal give \(q(-t_{\rm ph})=q(t_{\rm ph})\). Periodicity then gives reflection about \(T_n/2\) and zero velocities there, even for a nonminimal period. Collisional continuations are excluded. PREPLUNGE_MATCHING (14) and INCOMING_TAIL (6) exclude every positive brake up to the large fixed incoming radius. One should not just assert inward motion through the reference arrival.
* **Synchronize the clocks.** A state on a section modulo binary phase alone does not recover the cycle number. At \(Y_e=B^{\alpha-1}\) the normalized overlap time error divided by \(B^{3/2}\) is \(O(B^{1/2-3\alpha})=o(1)\) for \(0<\alpha<1/6\). Use the radial section \(Y=|Z|\). At fixed sufficiently large \(Y\), PREPLUNGE_MATCHING (4) and INCOMING_TAIL (10)–(10d) give the unreduced time
  \[
  \begin{split}
   \theta_B(Y)&=-F_B(Y)/\Omega_B+
      \int_Y^{Y_e}(1/v_B-1/v_{0,B})\,ds+o(1)\\
    &=-Y^{3/2}/3+O(Y^{-1/2})+o_B(1).
  \end{split}
  \]
  Here \(F_B\) is the remaining phase of INCOMING_TAIL (10), distinct from the full clock \(F(n)\). The integral estimate uses \(Cs^{-3/2}\). The correction at fixed \(Y\) need not vanish. This bounds the section times and, by taking subsequential limits first at fixed radii and then \(Y\to\infty\), fixes the normalized time origin of §1. More explicitly, carry time as one extra state in the incoming compactness proof. The diagonal limit has the above time asymptote and \(\Lambda=\chi+4\theta\bmod 2\pi\) by the overlap clock and (9) there. The normalized solution is unique by §2. The axial section and radial section agree in the limit by transverse uniqueness. This removes any possible integer-period shift.
* Thus a sequence of candidate half-periods has \(\theta\) bounded below by the section bound and above by \(\Theta\). Take subsequences with intercepts and brake times converging. If the limiting orbit has a triple by that time the phase is already bad. Otherwise apply §1 on a slightly extended regular interval. A true brake has \(R'=Z'=0\) in the scaled Jacobi variables, since \((\dot X,\dot Y)=B^{-1/2}(R',Z')\) in physical time. In the LC notation of PREPLUNGE_MATCHING (18), \(R=\zeta^2,\ p_{\rm LC}=\zeta_s\) with its own regularized clock. At a classical binary rest \(\zeta\ne0\), hence \(p_{\rm LC}=0\). This identity passes to the limit. The constraint \(2|p_{\rm LC}|^2=1+E_{\rm LC}|\zeta|^2\) and \(E_{\rm LC}\to-1\) force \(|\zeta|^2=1\), the apocentre. A limiting pair collision is impossible. Outer scaled velocity converges through pair events, so \(v=0\) at this apocentre. This is a rest in the sense of the draft. The reasoning is one-way.
* Cover the compact null set \(B_\Theta\) by a finite union of open arcs of arbitrarily small total length. Infinitely many failures outside this union would have a limiting phase in its closed complement, contradicting the previous step. Apply equidistribution to the finite union. This proves the stated density bound and covers half-periods earlier than reference arrival as well.

**REPAIRABLE (53), “first fall plus K cycles.”** A safe formula for \(K\) reference cycles uses
\[
 T_n/2\le t_{\rm mono}(B_n)+K\,2\pi B_n^{3/2}/\Omega_{B_n}.
\]
Choose any fixed \(\Theta>K\pi/2\) since \(\Omega_B\to4\). In units of the reference binary period the half-period bound is \(F(n)+K\). This does not identify the actual first minimum with the reference time.

If actual cycles are desired, define the end of the fall, for instance, as the first local minimum of the outer Jacobi radius, and count subsequent maxima of binary separation. That version needs another argument. On the common large incoming section the restricted speed has a uniform positive lower bound and the section time a uniform upper bound. While \(z<0\), \(v\) increases. Hence the first plane crossing must occur by a common finite \(C\), barring an earlier triple. Exclude small open covers of the bad set through \(C+(K+3)P\). On the remaining compact phases, the true radial derivative changes from negative to positive across the first transverse limiting crossing, by comparison on either side away from \(z=0\). A first local minimum occurs no later than \(C+P\) in scaled time. On the following fixed window the LC separation converges with its first two LC derivatives. The limiting maxima are simple and separated by \(P\) in scaled time, so at least \(K\) subsequent maxima occur before the enlarged cutoff on collision-free candidates. The slack accommodates partial cycles. The same subsequence and arc argument applies. A convention involving a much later return or an unbounded number of cycles is outside this theorem.

## 9. Numerical audit

### 9.1 Independent survey

**MINOR (82–88), early columns reproduced. REPAIRABLE, tail reporting and reproducibility.** I used the same midpoint grid \((i+1/2)/n\) with a different integrator and starting section. In sample.cpp the independent variable is \(\psi=s/2\), \(r=\cos^2\psi\), \(d\theta=r\,d\psi\). Start at \(\psi=-b\pi\), solve the asymptotic time equation of SQUARE_FAMILY §3 for the radius, and use its energy through \(y^{-5}\) there, where \(G=0\). The solver extrapolates modified midpoint over even meshes 2 to 14, with local error estimated by the last extrapolation correction. Count sign changes and stop at strict outward \(H>0\), the 61st crossing or an anomaly limit. The main run has \(b=128\), tolerance \(10^{-11}\), and limit \(\Delta\psi=2\,000\,000\), equivalent to the draft's \(\Delta s=4\,000\,000\). These are ordinary double calculations. Neither the initial asymptotics nor crossings are validated in this survey.

| Passes \(k\) | Draft % | No recorded escape by \(k\), count | My % | Already time-limited at \(\le k\) | Observed \(>k\) crossings, % |
|---:|---:|---:|---:|---:|---:|
| 1 | 52.9 | 42,316 | 52.89500 | 5 | 52.88875 |
| 2 | 42.2 | 33,789 | 42.23625 | 6 | 42.22875 |
| 3 | 31.1 | 24,858 | 31.07250 | 7 | 31.06375 |
| 5 | 15.1 | 12,095 | 15.11875 | 17 | 15.09750 |
| 10 | 4.2 | 3,426 | 4.28250 | 18 | 4.26000 |
| 20 | 0.79 | 632 | 0.79000 | 19 | 0.76625 |
| 40 | 0.074 | 73 | 0.09125 | 19 | 0.06750 |
| 60 | 0.028 | 26 | 0.03250 | 19 | 0.00875 |

The fourth column conservatively includes early timeouts. The last column removes them. The distinction dominates at 60. Of 80,000 cases, 79,974 were flagged escaping, 19 reached the time cap and 7 passed 60. Continuing those seven with unchanged settings produced seven escape flags, between 66 and 209 crossings. I did **not** reproduce exactly 16 timeouts or the bound of five crossings on all timeouts. Mine included counts 6 and 14. Changing to \(b=160\), tolerance \(3\cdot10^{-11}\), on the capped cases changed both of those to escape and left 16 timeouts, all with at most five crossings. This was a selected rerun, not a second full count. For grid index 32076 the escape count changed from 209 to 19. The separate 8,000 run with a shorter time limit gives 52.8875%, 42.275%, 31.0625%, 15.0625% in the first four columns. See summary.log and replay.log.

Give tolerance, pass cutoff, time cutoff, timeout convention and raw counts. A regular grid with sensitive outcomes has no automatic binomial “sampling error.” The survey.c comment about RK4 is inaccurate. The coefficients implement an embedded Dormand–Prince 5(4) step. The code can accept an over-tolerance step at the step floor, has no rigorous event isolation, and substitutes a zero acceleration contribution at \(q=0\). Halt and flag such cases as unresolved. The table gives no estimate certifying nullity. The open question at line 46 survives.

### 9.2 An exact counterexample to a literal window

**REPAIRABLE (89–90).** As a strict inclusion, the displayed first-pass escape interval is false. Take
\[
                  \boxed{\chi/(2\pi)=455001/1000000}.
\]
This lies inside the stated window. The first crossing is followed by a turn. This is a counterexample to the decimal window only. The reported endpoints make sense as rough rounding of numerical observations.

In the ordinary grid data the transition into first-pass escape is between .45503125 and .45504375. The last first-pass escape flag is .92608125, followed by five first-pass timeouts before a second crossing is observed at .92615625. No grid scan establishes connectedness or exact endpoints. Report sampled flags and rounded transitions. The four cited eighths agree with SQUARE_FAMILY.md. The name SQUARE_FAMILY_EXPLICIT.md in the draft does not match the supplied file.

**Certificate for the counterexample.** The separate endpoint.py run uses the integer intervals from validate.py and imports only the **analytic tail error estimates** in SQUARE_FAMILY §3 for its initialization. At \(\psi=-128\pi\) set \(D=(128+455001/1000000)\pi/2=-\theta\). The radius exceeds 40 since the incoming \(\theta(40)\ge-40^{3/2}/3\) by \(v\le 2/\sqrt y\) and normalization. The code brackets the root with
\[
 \left|y^{3/2}/3-(5/128-57/(81920y^2))/\sqrt y-D\right|
       \le \tfrac15 y^{-7/2},\quad
 \left|H+5/(32y^3)-189/(8192 y^5)\right|\le4y^{-6}.
\]
Both error allowances dominate the supplied ones there. Both time envelopes are strictly increasing on \(y\ge40\) by differentiation. Bisection merely proposes endpoints, and the two final strict signs are tested. The resulting initial box is in endpoint.log.

Here are details for checking the additional integrator.

1. The grid is \(\psi=\pi j/2^{18}\). The code uses Machin's identity with 48 terms of the alternating arctangent series and the next term as error, and Taylor polynomials of degree 63 with degree-64 error bounds for cosine and sine of \(2\psi\) reduced to \([-\pi,\pi]\). Over a step \(h\) in \(\psi\), both vary by at most \(2h\), and \(r\le(\sqrt{r_{\rm start}}+h)^2\) by the cosine Lipschitz bound. The exact physical increment is \(h/2+\Delta\sin(2\psi)/4\).
2. On that physical interval check strict tube inclusion with \(z_t=v,\ v_t=-2z/q^{3/2},\ q=z^2+r^2/4\), and \(q>0\). Integrate the midpoint of the initial box in \(\psi\) by degree 15 Taylor and order 16 remainder on the tube, using \(r\) as clock multiplier. The cosine and sine coefficient recurrences differentiate at frequency 2. The initial midpoint trajectory is included in the same tube.
3. To cover initial radii \(a,b\) in \(z,v\), let \(l\) bound \(|4z^2-r^2/2|/q^{5/2}\), the force derivative in \(z\). Over a physical step of length \(d\), add the radii
   \[
      (a+db)/(1-ld^2/2),\qquad (b+dla)/(1-ld^2/2).
   \]
   These follow by integrating the two difference equations twice and taking suprema, substituting the bound for one variable into the integral for the other. The denominator is checked above \(1/2\). This bounds propagation for the whole input box independently of the Taylor truncation.
4. All 5,983 steps pass with \(q>2.8155\cdot10^{-7}\). Each tube has \(v>0\) or \(z>0\), so there is no reverse crossing. From negative initial \(z\), the orbit has \(z>0\) already at \(j=128072\). At binary collision \(j=131072\), \(z>0.000582,\ v>0.725\). At \(j=132344\), \(z>0.000578,\ v<-0.557\). Hence precisely one crossing has occurred and the first outward leg has turned. This test does not determine the eventual escape pass.

A check from \(\psi=-160\pi\) with remainder order 18 also passed, in 6,994 steps. It gives positive \(z\) and \(v<-0.55\) at \(j=132240\). See endpoint_refined.log. Both checks share the tail estimates and interval implementation.

## 10. Reproduction and limits

Run from this directory. The Python programs use only the standard library. The second validation line changes the mesh and orders within the same solver. In sample logs E means escape, T time limit, P pass limit and F numerical failure. There were no F rows.

    python3 -B validate.py > validation.log
    python3 -B -c 'import validate as v; v.GRID=512; v.N=16; v.M=128; print(v.BITS,v.GRID,v.N,v.M); v.run(1); v.run(-1)' > refined.log
    python3 -B endpoint.py > endpoint.log
    python3 -B -c 'import endpoint as e; e.order=18; e.back=160; print(e.order,e.back); e.run()' > endpoint_refined.log
    TMPDIR="$PWD" clang++ -std=c++17 -O3 -fno-fast-math sample.cpp -o sample
    ./sample 8000 80 1e-10 100000 > sample8k.log
    ./sample 80000 128 1e-11 2000000 > sample80k.log
    python3 -B summarize.py sample8k.log sample80k.log > summary.log
    python3 -B replay.py > replay.log

**MINOR (95–99).** For the separate assertion about all primitive triples, specify the ordering and limiting measure. With a hypotenuse cutoff the Euclidean lattice sector gives uniform angle in \(\arctan u\), hence a density proportional to \(1/(1+u^2)\) in \(u\), equivalent to Lebesgue measure on the parameter interval. An almost-everywhere statement requires a finite-arc approximation using an open robust outcome or another boundary argument. Equidistribution alone cannot handle arbitrary null exceptional sets. I made no external literature or novelty check.

## Final verdicts

* **Theorem 1 — ACCEPT as a conditional implication.** Compact transfer and the finite-arc argument work. Specify the normalized incoming orbit. The full-measure premise is unproved.
* **Theorem 2 — REPAIRABLE.** The area and exit estimates are sound. The submitted proof omits the incoming measure transfer, the precise first-crossing set and the singular exceptions. With §§2–4 the result holds for the stated positive-energy arrival measure.
* **Theorem 3 — REJECT the submitted proof, REPAIRABLE theorem.** The draft fails to establish its analytic, dynamical and computational inputs. With the lift, isolation and uniform exit arguments, both integer interval certificates for the branches, and the unreduced clock comparison, the bounded-scaled-time density statement follows from the supplied matching results. It gives no general density conclusion for unrestricted periods.
