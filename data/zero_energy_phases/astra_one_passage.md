# One passage in the thin right-triangle problem

I use the labelled classical convention of [P](astra_escape_intervals.md) and [S](S.md). Count **shapes**, identifying similarities and mirror images and ignoring leg order. Count strict minima of the squared distance from the original heavy barycentre in the **open first half** of the proposed period. Counting scaled copies or counting minima on the full time circle would change the question. I use [A](astra_parabolic_arrivals.md) and the reviews, in particular [S_review](S_review.md). Results using the interval theorems of those files inherit their computer-assisted status. In what follows a status on a heading covers its argument, with any further qualifications stated locally.

## 1. Conclusions and corrections

* **PROVED.** The analytic annulus in [NOTE](NOTE.md) is false as stated. At half a cycle the launch is a heavy collision. There is a useful extended family with \(C^1\) section data even in **time** phase. Integer testing in that family is exact, pointwise in \(b\), on each specified branch. The result below is on an unspecified sufficiently thin end \(0<b<b_*\le1/\sqrt2\). Neither a largest cutoff nor the first zero in a larger interval has been established.
* **COMPUTER-ASSISTED.** Up to scaling and the two reflections, there are **four** one-dip connections in S's test, all to the opposite exterior Euler point. All four are transverse. One has the close passage of the review's filter. There is no one-dip Lagrange to Lagrange connection. This includes regularized light-primary collisions in the search.
* **PROVED** given those crossings. At each connection there is one localized radial curve for each \(j=1,2,\ldots\), with \(j=1\) the first heavy maximum after the encounter. Each has one sequence of simple free-phase angular zeros on the thin end. The normalized cosine law holds with one logarithmic derivative. The sequences for large \(j\) are distinct and accumulate at a parabolic sequence. In a suitable indexing the relative displacement from that sequence has a nonzero leading term of order \(j^{-2/3}\). The countable family refers to *tests* for a right release. Even infinitely many zeros in a compact \(b\)-interval of the extended family need give no right release there.
* **COMPUTER-ASSISTED.** For fixed \(j\), an upper bound per connection for \(b\ge\epsilon\) on the thin end is \((\omega/\pi)\log(1/\epsilon)+O(1)\), with \(\omega\) defined below. Without any time or maximum-index bound, my upper bounds, for each \(\eta>0\), are
  \[
  O_\eta(\epsilon^{-3/16-\eta}),\qquad O_\eta(X^{1/12+\eta})
  \]
  for real shapes and for primitive triples of hypotenuse at most \(X\), respectively. The exponent saving uses a determinant argument for **two integer indices**. I include a simpler weaker estimate as a check.
* **OPEN.** I do not know whether even one sufficiently thin right release passes the test, whether the all-maxima counts are \(O(\log)\), or a sharp exponent if they are not. Inferring failure of the logarithmic bound from the extra sequences would require a lower bound for exact integer hits. I find no arithmetic exclusion, even on the original sequence.

### Notation and the exact test — PROVED

Use \(A=\sqrt{1-b^2}, M=1+A, m=M+b\), writing \(m\) for S's mass \(N\). Let \(R=q_3-q_1,\ Z=q_2-(Aq_1+q_3)/M,\ Y=|Z|,\ H=Z\times Z'\) in S's short-side units. At release \(Z=A/M-iA/b,\ Z'=0,\ Y_0=|Z|\). In the auxiliary family the pair is on the radial Kepler ellipse of energy \(-M\) with maximum 1, on the same line. The phase \(s\) is cycles **before** apocentre, measured by elapsed physical time on that ellipse. The heavy centre and total centre are chosen with zero velocity. The angular constraint and energy in inner reduced mass units are
\[
 R\times R'=-\kappa H,\quad \kappa=bM^2/(Am),\qquad
 E=e+\kappa\left(\tfrac12|Z'|^2-\tfrac mM(A/|Z+R/M|+1/|Z-AR/M|)\right),
\quad e=|R'|^2/2-M/|R|.
\]
These follow by splitting the kinetic energy in Jacobi coordinates. Put \(P_0=\pi/(2\sqrt{M/2}),\ T=\pi/2\),
\[
 F=\tfrac12Y_0^{3/2}\sqrt{M/m},\qquad N=F(b)-\alpha,\qquad s=N\bmod1 .
\]
The equality with the Kepler fall time in units \(P_0\) follows by integrating \(dY/\sqrt{2m(1/Y-1/Y_0)}\). Use a fixed lift near the first triple phase \(\alpha_c\). This is a **reference** clock. The pair in the interacting orbit does not generally make exactly \(F\) turns. At \(s=0\) and only there we have the specified right release. Indeed both pair speed zero and separation 1 are then attained. On \(0<b\le1/\sqrt2\), \(Y_0^2=b^{-2}-1+(A/M)^2\) and \(M/m\) are strictly decreasing, and \(F\sim b^{-3/2}/2,\ bF'\sim-3F/2\).

The radial equation is \(Y'=0\) at the selected maximum of \(|R|\). On its branch write \(\alpha=\alpha_{ij}(b)\) for connection \(i\), maximum \(j\), and \(H_{ij}(b)\) for the angular momentum there. For sufficiently small \(b\) the assertion is exactly
\[
 \text{right shape }b\text{ has the specified brake}
 \quad\Longleftrightarrow\quad
 b=b_{ijk}\ \text{and}\ N_{ijk}=F(b_{ijk})-\alpha_{ij}(b_{ijk})\in\mathbb Z
 \quad\text{for some }k,
\]
where the \(b_{ijk}\) are the angular zeros. One takes the union over \(i,j\) for the unrestricted one-passage test. By §5 and the radial matching of §§6 and 9, the solved intercept has bounded logarithmic derivative, uniformly for the late maxima. The clock is decreasing on each branch, so one can equivalently use a real \(N>N_{ij}(b_*)\), with the cutoff moved inside the domain if necessary. A change of lift just translates the integer test. At positive separations the two radial conditions and \(H=0\) give both vector velocities zero by the constraint. Reversal about two rests gives a period, and a period from rest gives a rest at its half by uniqueness. Collision avoidance and completeness of the branch list are proved below.

In signed Levi-Civita coordinates the initial pair data are \(U=\cos\psi,\ U_\sigma=-\sqrt{M/2}\sin\psi,\ R=U^2,\ dt=|U|^2d\sigma\), with \(\psi+\sin(2\psi)/2=-\pi s\) modulo the signed lift. At \(s=1/2\) the inverse has a cube-root singularity, \(R\) a \(2/3\)-power cusp and the physical speed is infinite. Off this seam the launch is analytic. We allow binary regularization for auxiliary evaluations. In particular no inference about classical periodicity is drawn from the half-integer sample. Section 4 proves the needed differentiability through the seam for later data.

**NUMERICAL.** The quoted \(22371.9485\) and the two small residuals at adjacent integers are exploratory. The supplied free-phase code uses a double phase inversion, even in the double-double calculation, and the energy diagnostic uses the unshifted initial state. At nonintegral \(N\) the initial tidal potential can differ. Nothing here isolates that finite zero or proves it is first.

## 2. The entire shooting semicircle — COMPUTER-ASSISTED

The reduction being used is S §§1–6. In particular the checked regular one-crossing alternatives, including a brake at infinity, are excluded there. P §3 excludes the two scalar exits, and A §5.1 gives the unique first triple intercept. Thus for any sequence of one-passage periods tending to zero, S §6.4 gives, on a subsequence, entry near that first Lagrange saddle, a nonaxial exit, and a connection with at most one strict radius minimum. A connection already uses a minimum since both ends have infinite radius. This is a necessary reduction only. Section 7 below treats what happens *after* this first test, including a possible return to another triple.

Reflect the vertical axis convention as in S §7 so the incoming shape is \((0,\ell),\ \ell=\sqrt3/2\). With \(u^2=|R|\), \(\tau=-\log u\) incoming and \(+\log u\) outgoing, \(s=-1,+1\) respectively in this section only, the limiting shape satisfies
\[
 \ddot p+s\dot p=\nabla G,\quad
 G=|p|^2+\sum_{\pm}|p\pm(1/2,0)|^{-1},\qquad
 D=|\dot p|^2/2-G,\quad \dot D=-s|\dot p|^2.
\]
At the join the physical coordinate is \(\mathcal Z=u^2p,\ t=\pm u^3/3\). These equations follow by substitution, or from S (7) at \(u=b=0\). Use the growing amplitudes \(P,Q\) with rates \(l=(1+\sqrt7)/2,\ L=(1+\sqrt{19})/2\). They are the positive roots for Hessian entries \(3/2,9/2\). Reflect horizontally to \(P\ge0\). Scaling translates incoming log time. Each orbit has a unique representative on the union of three edges given by
\[
 (P,Q)=(1/256,c/4096),\quad -8\le c\le8,\qquad
 (P,Q)=(a/256,\pm1/512),\quad 0\le a\le1 .
\]
Indeed the linear amplitude flow is exact in the chart and both absolute amplitudes increase. S §7's parameter on the middle edge is \(1000\,2^{L/l}c/4096\).

### Initial graph and finite enclosure

I used S_review's coefficient recursion in [connection.cpp](connection.cpp) with new radii \((.010,.009)\). For completeness, in the weighted absolute series norm take the sum of the two displacement norms. Each squared-distance change is majorized by \(2d+d^2\) for displacement \(d\). The nonlinear force after removing degrees zero and one in displacement is bounded by the corresponding tail of
\[
 (2.74+2d)(1-2d-d^2)^{-3/2}.
\]
This uses the sum of the offset 1-norms and the binomial series with absolute values. At \(d=.025\) the tail is below .021 and its derivative below 1.72. Divide the nonlinear coefficients on \(P^iQ^j\) by \(w(w-1)-\mu,\ w=il+jL,\ \mu=1.5,4.5\), all \(>5\) in degrees at least two. Thus \(.019+.021/5<.025\) gives an invariant contraction ball. Termwise differentiation on smaller discs proves the equations and the unstable parametrization. The code forms the two distance squares, square roots, cubes and reciprocals by convolution, solving each degree first with the new displacement omitted, then inserting it. At the edges the radius ratio is at most .391. Terms after degree 46, including velocity, cost at most \(.025\cdot141\cdot .391^{47}<10^{-18}\). Differentiation in either edge parameter costs at most an additional factor 47 in this bound by the same decreasing supremum (the normalized edge speeds are at most .391). The allowances are \(10^{-18},2\cdot10^{-15}\). The omitted past is strictly inward since \(|p|\ge\ell-.025,\ |\dot p|\le .025\sup_{n\ge1}3n(.391)^n<.04\).

[cover.cpp](cover.cpp) uses log coordinates until a large incoming shape, resets units to \(u=1\), integrates physical position and velocity in \(\eta=\sqrt[3]{3t}\) from \(-1\) to 1 with multiplier \(\eta^2\) and poles \(\pm\eta^2/2\), then uses outgoing log coordinates. At both switches subtract twice the position from the velocity. No event-time differentiation is needed. Each accepted cell uses fixed steps and switch times for every member, including a common rescaling convention at the join.

For a close pole \(a=\pm1/2\) use complex \(p=a+z^2,\ d\tau=|z|^2d\xi,\ v=z_\xi,\ G_0=G-1/|z|^2\). The equations are
\[
 z_\xi=v,\quad
 v_\xi=(D+G_0)z/2+|z|^2(\bar z\nabla G_0/2-sv),\qquad
 D_\xi=-4s|v|^2 .
\]
They follow from \(2|v|^2=1+|z|^2(D+G_0)\) by differentiation of the position equation. The other pole remains regular. At zero the multiplier vanishes only instantaneously. The chart changes use an interval branch of the square root with one component bounded off zero. The test is always on the original radius.

Here are the enclosure details for auditing the new computations.

1. [validate.hpp](validate.hpp) expands each IEEE binary64 elementary endpoint by one representable number, with a separate zero case. Use round to nearest, gradual underflow, correctly rounded square root, no contraction or fast math. Centers, choices of basis and step suggestions may be approximate. Accepted join times are dyadic with exactly representable additions. The log fields are autonomous.
2. A strict tube inclusion \(b+[0,h]f(W)\subset\operatorname{int}W\) and positive denominators certify a step by first exit. Taylor coefficients use power series products and, for \(g=q^{-3/2}\), \(qg'=-3q'g/2\). The center polynomial through degree 13 has remainder \(h^{14}\) times the order-14 coefficient on the tube. The Jacobian uses automatic differentiation through order \(n-1\) with \(n=6\) or 10. For its remainder take the differentiated order-\(n\) coefficient on the tube **times the intervening flow derivative**. If \(m=h\sup\|f'\|_\infty<.94\), the latter differs from identity in row norm by at most \(m/(1-m)\), directly from the integral equation. This explains the extra spread in the code. The nonautonomous time is held fixed when taking state derivatives.
3. Write a set as \(c+B e\) for a point basis \(B\) and interval components \(e\). The mean value theorem gives the new set from the enclosed center and \(J B e\) with interval Jacobian \(J\). An independent tangent enclosure uses \(J B\) on the tangent components. A numerical Gram-Schmidt proposal \(C\) for the new basis is checked by \(\rho=\|I-C^t C\|_\infty<10^{-5}\). On multiplying the residuals by \(C^t\), add \(2\rho\) times their maximum norm to enclose multiplication by \((C^t C)^{-1}\), by the geometric series. This also works at rank-losing chart changes. Subdivision restarts from the initial graph.
4. Outside four small panels each leaf proves one of three exclusions. A positive physical radial sign followed by a negative one forces two dips for any connection by the infinite end values. In log coordinates the sign is that of \(p\cdot\dot p+2s|p|^2\), multiplied by \(|z|^2/2\) in the pole chart. A strict sign there excludes the collision instant itself. Alternatively \(D<-3.47\) outgoing puts the energy below both possible terminal values (\(G(e_*,0)<3.47\)). Finally \(|p|>1.2\) with outward shape velocity cannot return. For \(r=|p|>1/2\) the inward radial gravity is bounded by \((r-.5)^{-2}+(r+.5)^{-2}\), using the sum of inverse squared distances maximized on the axis. The radial equation including the nonnegative centrifugal term then gives \(\ddot r+\dot r>0\) above the exterior root \(e_*<1.2\). The small rounding slack in the squared threshold 1.44 is immaterial since \(e_*<1.199\).
5. On the panels [panels.cpp](panels.cpp) checks the radial sign throughout the tubes. Wherever zero is possible, \(d(\mathcal Z\cdot\mathcal Z')/dt=|\mathcal Z'|^2+\mathcal Z\cdot\mathcal Z''>0\) in physical coordinates at the current scale. The pole chart stays off collision, the join has nonzero angular momentum, and the terminal radial sign is positive. Thus exactly one transverse minimum occurs. The sign test at an isolated multiplier zero uses ordinary physical time by continuity. Away from the pole charts the tube checks already give separation.

### The infinite ends of the panels

Here and below take \(X=-p_x,\ y=p_y,\ V=\dot X,\ W=\dot y\) on departure. Write
\[
 g(X,y)=2X-\sum_\pm (X\pm.5)((X\pm.5)^2+y^2)^{-3/2},\quad
 k=\sum_\pm((X\pm.5)^2+y^2)^{-3/2}-2,\quad
 B_y=(W+y/2)^2+.95y^2 .
\]
The terminal tests put all shots inside \(1.17<X<1.23,\ |V|<.046,\ B_y<.004\). The rounded panel locations and orientation of increasing \(X\) are

| central edge \(c\), approximate endpoints | orientation | join sign in reflected axes |
|---|---|---|
| \([-4.558551180,-4.558550880]\) | + | + |
| \([-2.186396495,-2.186396045]\) | + | + |
| \([-.16295239813,-.16295239574]\) | − | − |
| \([.25898721488,.25898721923]\) | + | − |

The actual shared endpoints are the doubles in the programs. At the inward end \(X<1.19,V<0\), at the outward end \(X>1.205,V>0\). Throughout each subpanel the oriented parameter derivative satisfies
\[
 \delta X>100,\quad \delta V>1.5\delta X,\quad
 \sqrt{(\delta W+\delta y/2)^2+.95\delta y^2}<.6\delta X .
\]

Here is why the strip decides the **global** test. In it \(|y|<.066,\ .73<k<1.54\) and
\(\dot B_y=-B_y+2(1.20-k)y(W+y/2)\le-.5 B_y\).
The force \(g\) increases in \(X,|y|\), is negative through 1.19 and positive from 1.205. Also \(|g|<.28\), so \(|V|\le.28\) and the physical radius increases. These inequalities follow by substitution at the endpoints, using \(2(X\pm.5)^2>y^2\). First wall exits are transverse by the acceleration sign even at a proposed tangency. A right exit escapes since \(V\) must stay positive and the on-axis lower force bound increases. At a left exit the following stronger energy test prevents a return to either target.

On \(1.05\le X\le1.17\) use \((W+y/2)^2+2.6y^2\), initially at most \(2.6(.004)/.95\). It decreases since \(1.49<k<4.28\) and \(|2.85-k|<\sqrt{2.6}\), keeping \(|y|<.066\). Here \(g<-.21\). The inward speed \(v=-V\) satisfies \(v'\ge.2-v\) and reaches at least .09 by displacement .04. Indeed the solution from zero of \(v'=.2-v\) reaches .09 at \(\log(20/11)\) with displacement \(<.031\). Comparison in displacement uses \(d(v^2/2)/d(1.17-X)\ge .2-v\). It stays above .09 thereafter. Thus at least \(.08(.09)=.0072\) of energy is lost by 1.05. At panel entry,
\[
 D+G(e_*,0)\le .046^2/2+W^2/2+.77y^2
 \le .046^2/2+1.5B_y<.0072 .
\]
Here \(G(X,0)\) is minimized at \(e_*\) on this ray, and \(G_y=-ky\). Consequently \(D<-G(e_*,0)\) inside the sphere \(|p|=e_*\), on which \(G\le G(e_*,0)\) by convexity in the direction cosine. Neither target nor right escape is possible. This argument also ensures consistency if different subpanels use different terminal times. The two exit outcomes are disjoint open conditions at the parameter under consideration. A trapped orbit converges to Euler by energy monotonicity on the compact strip (the only invariant set with \(\dot D=0\) is that equilibrium).

For the tangent cone, direct differentiation there gives \(g_X>7,\ |g_y|<1.1,\ .60< k-3y^2\sum d_\pm^{-5}<1.55\), with \(d_\pm^2=(X\pm.5)^2+y^2\). If \(B\) denotes the norm in the last derivative inequality, the transverse equation gives \(B'\le1.1|\delta X|\) by the same damped norm calculation and the mixed Hessian. Thus \(B\le\delta X,\ \delta V\ge1.5\delta X,\ \delta X>0\) is forward invariant. At equality for the velocity the derivative of the difference is at least \((7-1.1/\sqrt{.95}-2.5\cdot1.5)\delta X>0\). So the tangent grows and cannot lie in the stable tangent space. The same cone works for differences of two orbits staying inside, by integrating the Jacobian on the joining segment in the convex strip. In a neighborhood of each trapped parameter use its fixed integration schedule, extending it slightly by strict inequalities. A positive oriented perturbation must exit right and a negative one left by comparison with the trapped orbit. The trapped set is closed, each trap isolated, and each changes the outcome in the same orientation. Connectedness and the endpoint signs now give exactly one trap per panel. This proves transversality to the full stable manifold, independent of the selected terminal section.

[identify.cpp](identify.cpp) and [its log](identify.log) place the second panel at the first \(p_x=.2961629096\) in \(.5406< p_y<.5418\), with minimum relative separation on the checked close arc in \((.00980,.00989)\). This identifies the limiting branch by the review's filter. Identifying individual finite numerical trajectories as members is **NUMERICAL**. The last panel is the S §7 branch by the amplitude conversion and the S bracket (or by the global exclusions and uniqueness).


## 3. An exact interpolation at high apocentres — PROVED

The following device lets us differentiate on long flights without estimating derivatives of an accumulated fast binary phase. Two interpolations will be used. For NOTE itself always start the real binary at the specified time phase. For counting integer hits only, a smoother continuation between **integer** launches is advantageous. It never changes the data at an integer.

Work on heavy apocentres, taking out common rotation. Use
\[
 x=Y^{-1/2},\quad V=Y',\quad v=V/x,\quad h=V^2/2-m/Y,\quad
 \beta=d z,\quad H=d L_0 .
\]
Here \(\beta\) is the light direction relative to the heavy axis, offset by its limiting direction, vertical on arrival and exterior on departure. \(d=b\) on arrival and \(d=b^q\) on departure, where \(q=1/(2l)\). Use signed orientation consistently in each chart. For estimates on departure one may take \(d,b\) independent. The parameters include \(E\) near \(-2\). At the section, \(R\times R'=-\kappa d L_0\), and energy determines the heavy maximum analytically by the implicit function theorem since the radial Kepler potential derivative is nonzero. Let \(P(e)\) be the binary Kepler period at energy \(e\) and mass \(M\), so \(P(-M)=P_0\).

**Section lemma.** There is an interpolation with time \(n\) in cycles, equal at all integer endpoints to the exact section map, for which the following estimates hold. Remainders after factoring the indicated powers are smooth with bounded derivatives of any prescribed finite order in \(x,v,z,L_0\) and the compact parameters, for \(x\) small, \(|v|,|z|,|L_0|\) bounded. Their nonautonomous parts can be taken of arbitrarily high order in \(x\), also with any prescribed finite number of time derivatives. Write \(p=P(E-\kappa h)\). Then
\[
\begin{split}
 Y_n&=p V+O(x^5),\\
 V_n&=-pm x^4+O(d^2 L_0^2 x^6+x^8),\\
 z_n&=p x^4 L_0+O(x^6),\qquad (L_0)_n=O(x^6).
\end{split}                                                     \tag{1}
\]
Consequently on departure \(h_n=O(x^7)\). On arrival when \(L_0=O(x^3)\), \(h_n=O(x^9)\). The scaled fields in \(x,v\) start at orders 4,3 respectively. Estimates involving the extra \(L_0\) powers on arrival hold smoothly on substituting \(L_0=x^3\widehat L\).

**Proof.** On one cycle the inner Levi-Civita equation from S §1 is
\[
 U_{\sigma\sigma}=eU/2+|U|^2\bar U P_b/2,\quad e_\sigma=2\Re(U_\sigma U\overline{P_b}),
\quad P_b=b[\Phi(Z-AR/M)-\Phi(Z+R/M)],\quad\Phi(z)=z/|z|^3 .
\]
Thus \(P_b=O(bx^6)\), and the time to next maximum differs from the osculating period by \(O(bx^6)\) by smooth dependence and transverse section crossing. The osculating energy differs from \(E-\kappa h\) by \(O(bx^6+b d^2L_0^2x^4)\) by dipole cancellation. The radial perturbation from the monopole force is \(d^2L_0^2 x^6+O(x^8)\), and the torque is \(O(d x^6)\) by S (1). Indeed at collinearity the unperturbed radial inner solution stays collinear, and for vertical data the symmetry defect from unequal heavy masses is \(O(b^2)\). The inner imaginary data in initial apse axes are \(O(bd|L_0|)\). The Kepler apse does not rotate and the perturbation to its angle is \(O(bd x^6)\), by the same symmetries applied to the difference from Kepler. All these Taylor estimates are smooth through pericentre by the displayed equation, multiplying physical light equations by \(|U|^2\), with \(Y\) scaled by its initial value. In particular they require no small instantaneous angle for the pair at its minimum. This proves the map estimates by comparison over one step with the time-one map of the monopole field \(Y_n=pV,\ V_n=-pm x^4,\ z_n=px^4L_0,\ (L_0)_n=0\), for which \(h,p,L_0\) are constant. A variation of \(L_0\) by \(O(x^6)\) in a step is harmless in these orders.

Here are details for passing from the map estimates to a vector field. In \(x,v,z,L_0\) the section map is analytic at \(x=0\), tangent to identity with increments of orders at least \(4,3,4,6\). Start with the comparison field, add to it the discrepancy between the true map and the time-one map, and iterate. In \(x,v\) a discrepancy of orders \(x^{r+1},x^r\) gives a new error of orders \(x^{r+4},x^{r+3}\) when the other variables have at least order \(r\) discrepancy. In the other variables the new errors are at least order \(r+3\). This follows by the integral equation over unit time, since \(x\)-differentiation loses just one power and the \(x\) increment has the extra power. In particular the first correction in \(v\) is \(O(d^2 L_0^2 x^5+x^7)\), the first in \(x\) is \(O(x^8)\). The latter includes the effect on \(Y\) of the possible period correction \(O(bd^2 L_0^2 x^4)\) multiplied by \(V=O(x)\). With \(r=5\) the subsequent corrections start at orders 8 in \(v\) and 9 in \(x\). Converting back by \(Y=x^{-2}, V=xv\) proves the orders in (1). In particular \(h_n=V V_n+m x^4Y_n\) cancels the comparison terms. The estimates are for smooth factored errors since the map and the finite corrections have ordinary Taylor expansions at \(x=0\).

After sufficiently many corrections let \(\phi_t\) be this autonomous flow and \(S_1\) the true map. Over a unit interval use the path of maps
\[
 \phi_t\circ [\,I+\chi(t)(\phi_{-1}S_1-I)\,],
\]
where \(\chi\) goes smoothly from 0 to 1 and is constant near both ends. It consists of local diffeomorphisms and equals \(S_1\) at 1. Its velocity composed with its inverse is the autonomous field near both ends, and periodically extends. Its difference from that field is of arbitrarily high prescribed order, since only a bounded number of differentiations and smooth bounded time maps are involved. This proves the lemma. One chooses the order anew for any fixed finite differentiability argument. On composing with a time of size \(O(x^{-3})\) whose derivatives in scaled variables cost powers of \(x^{-1}\), the periodic remainder still has as many small derivatives as required by choosing the order first.

## 4. Differentiated arrival and the launch seam — PROVED

Fix a lifted intercept interval about \(\alpha_c\), and use \(D_b=b\partial_b\) **at fixed \(\alpha\)**, together with \(\partial_\alpha\). On any fixed regular incoming section before the triple the longitudinal and divided transverse data converge in these derivatives to the scalar arrival and S (3) with incoming \((\rho,L)=(1/2,0)\). A derivative in \(D_b\) of the limit is zero. For the integer-only interpolation the same statement holds through any fixed finite order. Here and below convergence of section data is modulo common rotation, sufficient for all radial and angular tests.

To prove it, let \(f_m(Y,V)\) be the remaining physical time to zero for radial monopole motion from these data, continued through the initial turning point. On the part used here \(f_m=x^{-3}f_m(1,v)\), smooth up to and through \(v=0\) and the incoming parabolic value. This follows either by integrating the radial energy or by the transverse hit of a fixed smaller radius and then the regular integral from that radius. Its derivative along the monopole field in physical time is \(-1\). Put
\[
 a=n+f_m/P_0,\qquad h_0=-m/Y_0,\qquad x_0=Y_0^{-1/2}.
\]
At the launch \(n=-N\) one has \(a=\alpha,\ h=h_0,\ z=\arctan(b/M)/b,\ L_0=0\). The integer-only continuation starts (1) at exactly this fractional \(n\) with those data and \(E\) computed at \(R=1\). It agrees with the true right orbit at integer \(N\).

For the physical continuation integrate to a nearby integer labelled apocentre one to three cycles later, choosing this label locally constant in \((b,\alpha)\). The data there obey
\[
 a-\alpha=O(x_0^4),\quad h-h_0=O(x_0^9),\quad
 z-z_{\rm launch}=O(x_0^6),\quad L_0=O(x_0^6).
 \tag{2}
\]
Indeed the time error versus the unperturbed pair is \(O(b x_0^6)\), the radial forcing error \(O(x_0^8)\), and \(\partial_V f_m=O(x_0^{-4}),\ \partial_Y f_m=O(x_0^{-1})\). On these bounded intervals \(V=O(x_0^4)\). The direction and torque estimates are those used for (1). Each first derivative costs at most \(O(x_0^{-3})\) relative to these bounds. To verify this even at the seam, differentiate the launch in signed anomaly. In projecting to a later transverse section one can subtract the full flow vector times \(1/\sqrt{M/2}\) from the launch derivative, since the section projection kills it. The remaining light acceleration term carries \(|U|^2\), the oscillator forcing has at least this factor, and \(U_\sigma U\overline{P_b}\) is \(O(b x_0^6 |U|^3)\). Thus division by the time-phase derivative proportional to \(|U|^2\) has a continuous limit. For the errors in (2) apply the same subtraction also to the monopole comparison flow. Its surviving acceleration term differs by \(O(x_0^8)\) radially and by \(O(d x_0^8)\) tangentially, and its propagation differs by the bounded-interval perturbation estimates above. More explicitly, the common monopole speed variation \(O(x_0^4)\) changes positions by \(O(x_0^4)\) over this arc, so subtraction in the accelerations adds at most \(O(x_0^{10})\) by their \(O(x_0^6)\) spatial derivative. The extra shift of section time is \(O(b x_0^6)\). The torque after division by \(d\) is \(O(x_0^6)\) including its variation. Applying the derivatives of \(f_m\) gives the stated phase bound. The energy differs from \(-M+\kappa h_0\) by \(O(bx_0^6)\) with phase derivative of that order as the quadrupole contains \(R^2\). Finally \(D_b N=O(x_0^{-3})\). At a change of integer label the sections compose exactly.

Here are details controlling the unbounded part. Use \(a,h,z,L_0\) at fixed \(n\). The inverse radial coordinates are regular through the initial turn. In fact the Jacobian of time and energy has absolute determinant one in physical units, by the transport identity for \(f_m\). By scaling, derivatives of \((\log x,v)\) cost \(O(x^3)\) in \(a\), \(O(x^{-2})\) in \(h\), and are bounded in the mass parameters. The same weights multiply for higher derivatives by rescaling near any point. As long as \(a\) stays bounded, \(x\asymp(1+|n|)^{-1/3}\) up to a fixed large negative final label, since \(f_m(1,v)\) is positive and bounded on the compact incoming range. The equations give
\[
 (h-h_0)_n=O(x^9),\quad (L_0)_n=O(x^6),\quad
 z_n=O(x^6),\quad a_n=O(x^4)+O(b|h-h_0|+b x_0^6).
 \tag{3}
\]
Use \(L_0=O(x^3)\) here. For example the period difference follows by Taylor expansion in energy and \(a_n\) follows by multiplying the radial errors in (1) by the two derivatives of \(f_m\). Integration proves \(h-h_0=O(x^6),\ L_0=O(x^3)\), a direction change \(O(x^3)\), and \(a-\alpha=O(x)\). To close the bootstrap first bound \(z,L_0\) on a slightly larger bounded set by the integrable equations, then obtain the \(x^3\) bound for \(L_0\), then the radial estimates. They keep \(v\) in the compact inward range since \(v^2=2m+2h/x^2\), and \(V_n<0\) at a turn. The argument stops at an arbitrarily large fixed height, before any small-height issue.

The same integration works for the indicated derivatives. For clarity, derivatives of \(h_0\) are \(O(x_0^2)\), so the loss \(x^{-2}\) is harmless. Use sup norms for the differentiated \(a,z\), and for differentiated \(h-h_0,L_0\) divided by \(x^6,x^3\). In the equations for the last two the feedback from \(a,h-h_0\) carries \(x^3,x^4\), and from \(L_0\) in the torque carries \(x^3\). Dependence on \(z\) costs at most a constant. In the \(h\) equation dependence on \(L_0/x^3\) also costs at most a constant. In the \(a,z\) equations every feedback after integration has a small factor \(O(x)\) or better. These estimates follow by substituting the scaled variables into (1) before differentiating. Thus bound the last two norms successively by a constant times one plus the first two and small feedback, and absorb in the first two equations by taking the final height large. Lower derivatives in induction supply bounded inhomogeneous terms. For (2) the moving start has been removed by the integer label, and the extra differentiated constant \(O(b x_0^3)\) in \(a_n\) integrates to \(O(b)\). For the smooth interpolation the lower endpoint moves. Differentiating an integral there costs \(O(x_0^{-3})\) times the integrand, the same cost as integrating its power, since at that end \(n\)-differentiation of scaled smooth quantities gains \(x_0^3\). This last assertion follows from (1) in \(x,v,z,L_0/x^3\) and the high-order time remainder of §3. Repeated endpoint differentiation therefore gives the same bounds at each fixed order.

To make the limiting assertion explicit, on fixed negative labels take limits of these integral equations from increasingly remote labels. The bounds give compactness on fixed intervals for the variables and differentiated equations by bounded time derivatives there. At infinity \(a\to\alpha,\ h\to0,\ z\to1/2,\ L_0\to0\), with the differentiated boundary values (in particular \(a_\alpha\to1\)). The terms from the launch end vanish. The difference estimates just given, with zero inhomogeneous terms, give uniqueness on a sufficiently remote tail, order by order. At integer labels this is P's parabolic arrival and S's divided angular solution by the exact map, the time intercept and the two incoming transverse data. The use of the relative apse angle has no effect on the first variation on fixed sections since the inner imaginary perturbation is \(O(b^2)\) there by S §1 or integration of the apse estimate. Continuation to a fixed incoming \(u=u_0\) section is smooth in the regularized chart, with the divided horizontal variables smooth by reflection at equal heavy masses and \(1-A=O(b^2)\). This proves the claim. It does not assert uniform bounds for higher derivatives of NOTE's physical time-phase launch.

## 5. The two saddle passages — PROVED given §2

This section supplies the differentiated matching, including the implicit radial parameter. Use S (7) with rotation dropped, in the two log times. In that chart \(p=e^{-i\phi}Z/u^2,\ w=u e^{-i\phi}Z'\), and
\[
 a_t=-\kappa p\times w,\quad
 a_r^2=2M+2Eu^2-\kappa(|w|^2-2B(p))-a_t^2,
 \quad B(p)=\tfrac mM(A/|p+1/M|+1/|p-A/M|).
\]
The field in \(d t=u^3d\sigma\) is \(u_\sigma=a_ru/2,\ p_\sigma=w-(a_r+i a_t)p,\ w_\sigma=(a_r/2-i a_t)w+\nabla B\). Thus the sheets used near the equilibria are smooth in all parameters up to \(u=0\), and the logarithmic rates for \(u\) are exactly \(-1,+1\). Collinearity is invariant. At \(b=0\) horizontal reflection preserves the vertical solution, also for independently varied light mass at \(A=1\).

### Long-interval estimate with derivatives

Here is the version of the hyperbolic passage argument used below. Diagonalize the real simple blocks, using a real rotation block for a focus. Straighten local stable and unstable manifolds to coordinate planes smoothly with parameters, by subtracting their graphs (or using their graph parametrizations added at the origin). The usual local stable manifold theorem applies since all real parts are separated from zero. One may keep \(u\) unchanged since it already solves its own scalar equation. In stable and unstable coordinates \(y,z\) the equations have the form
\[
 y'=A_s y+f(y,z)y,\qquad z'=A_u z+g(y,z)z ,
\]
with \(f,g\) vanishing at zero. Prescribe \(y(0)\) and \(z(S)\) small. Variation of constants forward and backward gives a contraction uniform in \(S\) on a small ball in
\[
 \sup_{0\le t\le S}\max(e^{\gamma t}|y(t)|,e^{\gamma(S-t)}|z(t)|)
\]
for \(\gamma\) below both spectral gaps. Indeed each convolution costs at most the reciprocal gap after subtracting \(\gamma\), and the differentiated nonlinearities have small norm there by the factored form. The estimate applies to all small segments by the forward and backward norm inequalities. All fixed orders of derivatives in the endpoint data and smooth parameters satisfy the same bounds, decreasing \(\gamma\) if needed, by differentiating the equations and inverting the contraction linearization. Duration derivatives at fixed left time obey the same bounds because the right boundary derivative is minus the field in the prescribed coordinates there, with the analogous differentiated boundary terms at higher orders. At fixed right time use the reversed argument. On fixed initial and final pieces one gets convergence with these derivatives to the stable and unstable half-orbits, respectively. For example in the left piece \(z\) and its derivatives vanish exponentially and the forward initial equation converges, with duration derivatives tending to zero. The right argument is identical with the roles exchanged. This proof allows \(C^1\) external data or higher smoothness when available.

Two consequences with **sharp** exponents are useful.

1. For the incoming unstable block propagated backwards let \(\lambda(b)\) be its smaller positive exponent, tending to \(l\). The normalized propagator after multiplying by \(e^{\lambda(b)S}\) tends to a product of end maps separated by projection to the slow line. This convergence includes derivatives in endpoints, duration, and smooth parameters, the latter understood relative to the current parameter's limiting product. Indeed the free normalized semigroup is \({\rm diag}(1,e^{-\Delta t})\) with a uniform gap \(\Delta>0\). The coefficient perturbations and differentiated perturbations are bounded by \(C(e^{-\gamma t}+e^{-\gamma(S-t)})\). The Dyson series of ordered integrals is bounded by the exponential of their \(L^1\) norm. Differentiated free kernels have uniform bounds since the fast exponentials absorb powers of time. Cutting out perturbations in the middle \([K,S-K]\) costs \(O(e^{-\gamma K})\), also after fixed differentiations, by the same series (use smooth cutoffs translated from the ends). The remaining long free factor converges to the projection. On the two end pieces use the half-orbit convergence above and then send \(K\) to infinity. For duration derivatives the integral endpoints give just the translated-end terms, equivalently split at \(S/2\) using the two time origins. The end factors applied to the slow line are close to the corresponding projection for small neighborhoods, by the same integral estimate.
2. For the outgoing transverse pair in physical shape coordinates, collinearity makes the equation homogeneous by integrating its derivative along the segment from zero transverse state. The limiting matrix is conjugate to \(-I/2+\nu J\), where \(J^2=-I,\ J^t=-J\), and
\[
 2e_*=(e_*-.5)^{-2}+(e_*+.5)^{-2},\qquad
 \nu=\sqrt{(e_*-.5)^{-3}+(e_*+.5)^{-3}-2-1/4}.
\]
This follows by differentiating \(G\). Along the nearby segments the additional constant error is \(O(b)\), since the \(u=0\) field is independent of \(E\). For \(S=O(\log(1/b))\) its integral and logarithmic derivatives are \(o(1)\). The same cutting argument after multiplying by \(e^{S/2}\) gives
\[
 B_+ \exp(\nu S J) B_- +o(1)
 \tag{4}
\]
for the transverse propagator. The two end factors are invertible, since in rotating coordinates the coefficient on each limiting tail is integrable and both evolution and inverse are bounded and Cauchy. Differentiating the rotation itself is essential. The error here and below tends to zero also with the indicated derivatives. These arguments can use either smooth independent parameters before substitution or logarithmic derivatives after substitution, for which every differentiated constant \(O(b)\) is still \(O(b)\).

### Matching on approach

Write \(\xi\) for the two incoming expanding coordinates, straightened as above, and \(y\) for the stable data including \(u_0\). At entry, near \(\alpha_c\),
\[
 \xi_x=b\,A_1(b,\alpha),\qquad \xi_z=A_2(b,\alpha).
\]
By §4 both functions and \(y\) converge with derivatives to limits depending just on \(\alpha\). In the first formula choose the graph coordinates respecting reflection at independent \(A=1\), so the pure vertical contribution is \(O(b^2)\). At \(\alpha_c\), \(A_1(0,\alpha_c)\ne0,\ A_2(0,\alpha_c)=0,\ \partial_\alpha A_2(0,\alpha_c)\ne0\). For the first test the incoming divided horizontal solution satisfies \(\rho'=L_0/Y^2,\ L_0'=K\rho,\ K\ge0\) in S (4), so \(\rho\ge1/2\). A stable variation would decay in shape, whereas \(Y/u^2\to\ell\). For the second, with scalar incoming height \(y_0\) and intercept variation \(J_a\), the incoming parabolic asymptote gives \(J_a>0,\ J_a'y_0-J_a y_0'>0\) far back (P §2). The latter derivative is \(6y_0^3 J_a/(y_0^2+r^2/4)^{5/2}>0\) while \(J_a>0\). Thus \(J_a/y_0\) stays bounded below, again excluding the stable tangent. The signs can be chosen so the horizontal growing position is positive, by the positivity just proved.

Take an exit arc in the expanding plane parametrized by \(c\) using the model unstable graph, at an arbitrarily small transverse circle as in S §8.1. Its horizontal amplitude is positive and bounded off zero on the closed subarc. Solve the mixed problem with this final expanding datum and the actual initial stable data. By consequence 1 the required initial expanding vector is
\[
 e^{-\lambda(b)S}(A_3+o(1),o(1))
\]
as \(b\to0,S\to\infty\), with \(A_3=A_3(\alpha,c)>0\) in compatible coordinates. Indeed the initial limiting stable orbit is vertical, its linear transport preserves the horizontal line, and at the other end the normalized slow coefficient is the horizontal unstable amplitude of the chosen orbit. Equivalently the latter is obtained by following the unstable chart backwards and taking the leading \(P\) coefficient. This also proves the sign on very narrow arcs by first choosing the circle sufficiently small. These identities hold on an interval of intercepts and hence for their limiting derivatives. Any matching segment has \(S=O(\log(1/b))\) by the expanding norm and the entry lower bound. Set \(S=l^{-1}\log(1/b)+s_0\), divide the horizontal matching equation by \(b\), and leave the vertical one undivided. The limiting equations are
\[
 A_1(0,\alpha)=e^{-l s_0} A_3(\alpha,c),\qquad A_2(0,\alpha)=0 .
\]
The first equation also bounds \(s_0\) on all such solutions. The Jacobian in \(s_0,\alpha\) is invertible. Uniform \(C^1\) convergence and the implicit function theorem give a unique local solution with \(s_0\) tending to a smooth function of \(c\), \(\alpha\to\alpha_c\), including the asserted derivatives. This use of the implicit theorem with a limiting parameter at infinity follows, for example, by applying the inverse limiting Jacobian iteration on a fixed small ball. The same argument on a reflected negative arc would require opposite signs. Thus no additional reflected choice is available to the specified release.

The compact central piece, rescaled by \(u_{\rm exit}^2\), is smooth in its data by pair regularization and the noncollision margins in §2. Dependence on the original energy enters with factor \(u_{\rm exit}^2\). Taking a late fixed outgoing model section near Euler gives
\[
 u_{\rm in}=b^{1/l}(c_0(c)+o(1)),\qquad c_0(c)>0 .
 \tag{5}
\]
All the estimates just proved extend with logarithmic and \(c\)-derivatives to first order for the physical family and to any fixed order for the smooth continuation.

### Matching on ejection

Choose \(u_1>0\) small and prescribe at that section the scalar radial expanding coordinate \(a\) of the outgoing saddle in addition to \(u_1\). The stable data at the initial end are given by the central shot. The duration is \(S_+=\log(u_1/u_{\rm in})\). Use the mixed problem again. Its required initial radial expanding coordinate tends to zero with derivatives. Matching this to the actual shot is one scalar equation in \(c\). Its limiting derivative is nonzero by §2, since at \(u=0\) zero expanding residual defines precisely the outgoing stable manifold. Thus \(c\to c_i\) uniquely with derivatives. The final longitudinal data converge to the corresponding collinear ejection on the local unstable manifold (collinearity contains that manifold). Combining (4) and (5), the final transverse data divided by \(b^q\) are
\[
 B(a)\exp\!\big(\omega\log(1/b)J\big)v_i+o(1),\qquad
 q=\frac1{2l},\quad \omega=\frac{\nu}{l}.
 \tag{6}
\]
Here \(B(a)\) is invertible and \(v_i\ne0\), since zero transverse data anywhere on the connection would imply collinearity back to its Lagrange past. Constant rotations and positive scale factors have been absorbed. In this formula the oscillatory phase refers to the **same** local transverse basis for all terminal \(a\). A convenient equivalent convention is to specify the rotating asymptotic vector at \(u=0\) on the limiting collinear ejection. Indeed the terminal end factor in (4) is exactly transport from that asymptote, as seen by taking its backward cutoff to infinity. The incoming central amplitude and \(c_0(c_i)\) are independent of \(a\).


## 6. The exterior family and its fixed maxima — PROVED

On the limiting ejection put time zero at the heavy collision. Its separation \(r\) is the radial ellipse with maximum 1, period \(T\). The exterior coordinate \(X>r/2\), in the direction of the terminal Euler point, satisfies
\[
 X''=f(t,X)=-\sum_\pm(X\pm r/2)^{-2}.
\]
At the first maximum \(t_1=T/2\) the homothetic solution \(X=e_*r\) has zero velocity. Until the next collision the difference from it satisfies \(D''=a(t)D,\ a(t)>0,\ D(0)=0\). The same comparison holds between any two exterior solutions until one ceases to be exterior. At a fixed small section choose \(a\) in (6) monotonically by \(X-e_*r\), possible by the radial expanding eigenvector. Any nonzero difference has the same strict signs for position and velocity there, by the maximum principle and convexity, and retains them thereafter. The same holds for the variational derivative \(X_a\), positive with positive velocity, since \(f_X>0\) and the derivative starts at zero position at the singular end. More precisely the radial growing shape mode is \(u^\mu\), with \(\mu>0\) the positive root of \(\mu(\mu+1)=g_X(e_*,0)\). Its coefficient and position at the small section are valid interchangeable coordinates by smooth dependence on the unstable manifold. This gives the strict variation also at the singular endpoint.

There are outer shots escaping with positive speed. For example on the parabolic outgoing radial unstable branch above Euler, the shape acceleration plus velocity is at least \(g(X,0)>0\) for \(X>e_*\), so arbitrarily large outward shape hits occur. By scaling and finite continuation these persist for elliptic ejections leaving the saddle at sufficiently small \(u\), and imply escape by S §6.3, or directly by exterior force comparison. Take the section earlier than this fixed exit to include a compact shooting interval from homothety to such an escape. At \(t_1\) all its positive shots are increasing and above \(e_*\), and while increasing thereafter cannot meet a pole. The acceleration is strictly negative. Every finite turn therefore depends continuously and strictly increasingly on the shot, with derivative \(-X_a'/f>0\). The turn times fill \([t_1,\infty)\) up to a unique parabolic shot \(a_\infty\). Indeed a bounded increasing orbit is impossible by strict negative acceleration on bounded sets, positive limiting speed is open by the far force bound, and two ordered increasing orbits cannot both have zero final speed by strict variation of velocity. A finite upper endpoint of turn times would persist by transversality. Thus each
\[
 t_j=(j-1/2)T,\qquad j\ge1,
\]
gives one shot \(a_j\), including homothety at \(j=1\). Negative differences cannot give a later turn since they have turned before \(t_1\) or lost exteriority. At every fixed \(j\) smooth continuation in the heavy chart, and \(X_a'(t_j)>0\), solve the true radial equation uniquely near \(a_j\). On a fixed arc the limiting pair clock is independent of \(a\). The transverse row at the maximum is nonzero, since in the limiting problem it is exterior position times perpendicular velocity at zero radial speed, pulled back by an invertible linear flow. All compact continuations in this argument use the regularized pair clock through intermediate pericentres.

We obtain
\[
 b^{-q} H_{ij}(b)=C_{ij}\cos(\omega\log(1/b)+\phi_{ij})+o_{C^1}(1),\qquad C_{ij}>0 . \tag{7}
\]
The derivative in the remainder is \(D_b\) along the solved curve. The independent partial derivative in the arrival proof was taken at fixed \(\alpha\), after which implicit differentiation is used, including for \(\alpha\) itself. A derivative at fixed launch phase would differentiate the rapid clock. Nor does (7) bound the derivative of the *unsolved* final shooting residual at fixed intercept, which can be very large.

On small disjoint fixed neighborhoods of the zeros of the leading cosine in \(\log(1/b)\), (7) gives a strict derivative sign and opposite endpoint signs. On the complement it gives nonvanishing. Hence there is exactly one simple zero in each such sufficiently late neighborhood, displaced by \(o(1)\). The spacing is \(\pi/\omega+o(1)\), and the ratio of successive clock values tends to \(\exp(3\pi/(2\omega))\). **NUMERICAL** values are \(q\simeq.274292,\ \omega\simeq.517409,\ \pi/\omega\simeq6.07178\), ratio about 9024.26.

## 7. Why there is no additional late alternative — PROVED using the earlier reductions

A small exit from the **outgoing** Euler neighborhood before macroscopic size must also be considered. If its scale tends to zero, translate log time to that exit. Backward compactness gives the nonstationary collinear unstable branch at \(u=0\), since the transverse block is stable. Above Euler there is robust escape as in §6. Below Euler the decreasing shape hits the pole in finite log time, by the negative force bounded away from zero once below a fixed wall. The regularized reflection is a strict minimum of the original radius since the exterior relative displacement is a positive quadratic to leading order in the binary regularizing coordinate and the heavy displacement in time is cubic. That would be an extra dip. On this scale the heavy potential precludes a brake on the compact comparison, since the scaled energy tends to zero. This excludes both exits. Equivalently, one can fix a sufficiently small \(u_1\) so that all sufficiently thin candidates reach it in the local chart. Otherwise use a diagonal sequence of earlier and earlier exits. If an orbit stays in the outer strip but leaves a smaller box after a long time, the same first-exit argument applies to that box. Thus the mixed passage analysis covers all candidates. Its limiting terminal data lie on the collinear ejection manifold by backward compactness. Choosing the section still earlier includes the compact family of §6.

After the one dip has occurred, any strict decrease followed by a strict increase before the brake would produce another minimum by three-point comparisons and analyticity. This observation also handles an endpoint brake that might itself be a minimum. Here are the details needed to use it.

* A regular finite limiting brake outside the pair must be on the increasing arc at its radial turn, since there \(X''<0\). A binary epoch is excluded by nonzero regularized pair velocity. If the descending exterior orbit meets a light-primary binary away from a triple, the limiting regularized exterior reflection gives an extra strict dip as above. A brake cannot truncate the comparison at that binary because rest in its pair chart requires zero regularized velocity, inconsistent with the nonzero collision velocity.
* If an increasing parabolic limit turns high and returns instead of braking, the return has an incoming exterior collinear limit on a subsequence. Indeed the high-flight bounds of S §2 apply with tilt relative to the exterior line, using collinearity and normalizing by \(b^q\) instead of \(b\). Equivalently integrate the \(O(Y^{-3})\) torque and apse changes and the \(O(Y^{-2})\) angular coefficient on the two monotone legs as in that section. The apse-relative boundedness follows by starting at a large fixed height and absorbing the small integrals. The energy relation gives \(e\to-2\) there. Strict concavity \(Y''\le-1/Y^2\) gives a unique high turn, and on return the limiting scalar velocity is inward. With \(X''<0\) this arc has no brake before a pole or a triple. The same discussion applies to a descent from a bounded turn. Hyperbolic departure cannot return by S §6.3 or P §6.3.
* At a returning **triple** the exterior shape necessarily tends to Euler. On the last binary arc \(D=X-e_*r\to0\) and \(D''=a(t)D,\ a(t)>0\). Unless identical it has one sign near the end and \(|D|\) is convex there. Thus \(|D|=O(|t-t_c|)\) and \(D'\) is bounded, by monotonicity of the slope toward the zero endpoint. This gives convergence in shape and log velocity. Enter the contracting sheet of (7) of S at that Euler point. A returning true solution must exit, since permanent residence means triple collapse, and it cannot stop inside. In scaled units a first exit has its full past there and is on the nontrivial unstable manifold at \(u=0\), just as at the first triple. Here we already have a **decreasing** physical radius and no more dips available. Consequently on every compact scaled continuation the model physical radius must be nonincreasing. A brake is impossible on such windows by the heavy energy bound.

For clarity, that last monotonicity is impossible. On approach \(D_{\rm sh}=|\dot p|^2/2-G\) strictly increases from \(-G(e_*,0)\). If position stays bounded, S §6.2's regularized energy argument either gives arbitrarily many dips at unbounded energy, or gives convergence to an equilibrium of strictly larger energy. The only such equilibria are Lagrange. In that case enter its contracting chart later and take a second, smaller-scale exit. This is justified by first taking any finite late section of the convergent model, then using backward compactness at the true exit. From Lagrange no bounded finite-energy approach is possible since its energy is maximal among equilibria. This process therefore stops. In either case unbounded incoming shape gives the regular join with nonzero physical position by S §6.2's straight extrapolation. For reference, at a first outward radius \(B\) rescaled to \(u=1\), projected velocity is at least \(-2B\) and the remaining time \(1/3\), with acceleration \(O(B^{-2})\) as long as projection exceeds \(B/4\).

On departure a nonincreasing physical radius would imply \(p=O(e^{-2\tau})\). Near the origin the velocity is bounded by the damped equation and tends to zero. The nonzero vertical component cannot decay this fast since its homogeneous equation tends to \(\ddot y+\dot y+14y=0\), so in focus coordinates the norm is bounded below by \(c e^{-.6\tau}\) and the angle winds with speed bounded away from zero, giving the same lower bound for \(|y|\) along a sequence. If the solution is identically collinear, it cannot have come from Lagrange. From exterior Euler it remains exterior up to and through the join, and on departure stays exterior since a collinear regularized pole collision reflects to the same side. In particular it cannot approach the origin in shape. Collinear uniqueness across a regularized pole follows by reflection or the local square chart. This contradiction uses no capture estimate involving a ratio of the new scale to \(b\).

These cases exhaust the possible continuations because on the limiting exterior line an inward segment with strictly negative acceleration reaches a pole or the origin in finite time, and an outward segment either turns or goes to infinity. The arguments on compact segments use finite continuation first, then subsequences, so they do not assume closeness through an unlimited number of low binary cycles. In particular one may not infer this completeness just from S's necessary list.

## 8. A uniform shooting lemma for the long climb — PROVED

Here is the detailed large-\(j\) estimate. It will also be used for counting. In estimates with a small scale \(\lambda\) the derivatives taken are \(\lambda\partial_\lambda\) and ordinary derivatives in bounded initial data and parameters. Any fixed finite number is allowed for smooth inputs. A limit independent of \(\lambda\) has zero logarithmic derivatives. For NOTE use first derivatives only, with a first logarithmic derivative in \(b\) when composing. The construction with independent section data below is smooth before that composition.

Start at a fixed, sufficiently high, integer apocentre on the outward parabolic neighborhood. Measure \(n\) from this section. Write \(x_s=Y_s^{-1/2}\) there, and \(z_s,L_s\) for its scaled angular data in (1). For nearby data define \(h_p\) as the section radial energy giving parabolic climb at the specified \(x_s,z_s,L_s\) and parameters. On that graph let \(\mathcal L_p\) be the limiting \(L_0\). For \(m_1\) further cycles to the maximum let \(\lambda=m_1^{-1/3}\). Solve for the initial radial energy with \(x_s,z_s,L_s\) held fixed, obtaining
\[
 h_s=h_p+\lambda^2(c_p+o(1)),\qquad
 L_{\rm top}=\mathcal L_p+\lambda^2(c_p\mathcal L_h+o(1)),\qquad c_p<0 .
 \tag{8}
\]
Here \(\mathcal L_h\) is the limit of the linearized angular momentum at a fixed remote height as initial \(h_s\) varies on the reference parabolic trajectory. All coefficient functions are smooth to the needed finite order. The formulas include the stated derivatives. They hold also for the real interpolation of the **outgoing** cycle number in §3. The integer values refer to exact apocentres. Moving the initial data along a curve simply uses the chain rule and the implicit function theorem, as specified below.

### Proof on the high monotone portion

While \(v\) is bounded below by a positive constant near \(\sqrt{2m}\), take \(t=\log(x_s/x)\) and \(n_0=x^3 n\). Use \(v=\sqrt{2m+2h/x^2}\). By (1) we obtain
\[
 h_t=x^4 f,\quad z_t=x g,\quad (L_0)_t=x^3 k,\quad
 (n_0)_t=-3 n_0+g_0,\qquad
 g_0=\frac{2}{P(E)v}+O(x^2).
 \tag{9}
\]
Here \(f,g,k,g_0\) are bounded smooth functions of \(x,h/x^2,z,L_0,n_0\) and parameters in the specified ranges. Dependence on \(n_0\) is of arbitrarily high order by §3. Indeed \(dt/dn=p v x^3/2+O(x^7)\) or smaller error. The same estimates hold under any previously specified number of derivatives by choosing the remainder order large enough. The initial \(n_0=0\).

Solve the first equation by integrating back from zero energy at infinity, the middle two forward from their initial data and the last by convolution with \(e^{-3t}\). In the norm \(\sup |h|/x^2\) and ordinary sup norms for the rest, the first three integral Lipschitz constants are \(O(x_s^2),O(x_s),O(x_s^3)\). The last has bounded dependence on the other three and arbitrarily small self-dependence. Give it a small fixed weight, then take \(x_s\) small. This is a contraction on bounds with \(h/x^2\) small, angles in a slightly enlarged bounded set and \(n_0\) in a sufficiently large fixed interval. It gives \(h=O(x^4)\), bounded \(z,L_0\) with limits, and smooth dependence by the differentiated contraction. This constructs \(h_p,\mathcal L_p\). A physical parabolic climb in this neighborhood must be on this graph since the radial estimates integrated to infinity give \(v\to\sqrt{2m}\), \(h=O(x^4)\), and (9) then gives uniqueness. Equivalently the same conclusion follows directly from the two equations for \(Y,V\) in (1) by integrating \(d(V^2)/dY\) on the high arc.

Now start with \(h_s=h_p+\lambda^2 w\), \(w\) in a compact interval, and go to \(x=K\lambda\) with \(K\) a large fixed constant. The differences from the parabolic solution satisfy
\[
 |\Delta h|\lesssim\lambda^2,\quad
 |\Delta z|\lesssim\lambda^2/x,\quad
 |\Delta L_0|\lesssim\lambda^2,\quad
 |\Delta n_0|\lesssim\lambda^2/x^2.                             \tag{10}
\]
To see this divide the four differences by the four displayed weights. For the first variable the integral of the feedback from \(\Delta h\) costs \(\int x^2 dt\), from \(\Delta z\) at most \(\int x^3dt\), and the others likewise small. For the third, the worst cost is \(\int x\,dt\). For the second the contribution from \(\Delta h\) costs at most \(x(t)\int_0^t x(s)^{-1}ds\le1\) times a constant, the self-dependence is small, and for the fourth the exponential convolution gives a bounded cost with small self-dependence. Absorb as before. This closes the bootstrap because \(\lambda^2/x^2\le K^{-2}\). Differentiating at fixed \(t\) proves (10) also for differences in the stated derivatives. In fact differentiated arguments in the coefficients stay bounded, and in products of differences every extra factor \(\lambda^2/x^2\) is bounded. The same linear absorption applies at each order. Initial \(x_s\) derivatives can be taken logarithmically since the section is fixed away from \(x_s=0\).

For \(\Delta h/\lambda^2,\Delta L_0/\lambda^2\) the differentiated integrands are bounded by \(C x^2,C x\) respectively, including fixed \(t\) derivatives of the integrands, by (9)–(10). On each finite interval the differences divided by \(\lambda^2\) converge to the initial-energy variation times \(w\), by ordinary smooth dependence. Integration and the bounds on the omitted tails therefore give, at \(K\lambda\),
\[
 h/\lambda^2\longrightarrow A_h w,\qquad
 (L_0-\mathcal L_p)/\lambda^2\longrightarrow \mathcal L_h w ,
 \qquad A_h=1+O(x_s^2)>0 .                                      \tag{11}
\]
The parabolic remainders there were \(O(x^4),O(x^3)\), respectively. The moving-end derivatives contribute vanishing integrands times bounded endpoint derivatives in \(t\). This proves the derivative assertions of (11) and existence of the linear limits. For the time at this section the limit is
\[
 \lambda^3 n(K\lambda)\longrightarrow
 \int_K^\infty\frac{2\,dr}{P(E)\,r^4\sqrt{2m+2A_h w/r^2}} .
 \tag{12}
\]
Indeed use \(x=\lambda r\) in the integral for \(n\). For fixed \(r\ge K\), (11) applies with \(r\) in place of \(K\), and the differentiated integrands are bounded by \(C r^{-4}\) by (9)–(10). Moving-upper-limit terms are \(O(\lambda^3)\). This proves (12) with derivatives.

### Through the turn and uniqueness

Use \(\bar Y=\lambda^2Y,\ \bar V=V/\lambda,\ \bar n=\lambda^3 n\) for the rest. On compact positive \(\bar Y\) sets the limiting field from (1) is
\[
 \bar Y_{\bar n}=P(E)\bar V,\qquad
 \bar V_{\bar n}=-P(E)m/\bar Y^2 .
\]
The angular changes are \(O(\lambda),O(\lambda^3)\) for \(z,L_0\) respectively. Smooth convergence including the time variable on the compact scaled interval follows from the high-order time remainder in §3. By (11)–(12) this is the monopole ejection of energy \(A_h w\) starting at zero scaled time. Its first turning time for \(w<0\) is
\[
 \frac{\pi m}{2\sqrt 2 P(E)(-A_h w)^{3/2}} .
\]
This has nonzero derivative at the unique \(w=c_p\) giving time one. The velocity derivative in time is nonzero at the turn. This proves (8) by the implicit function theorem. Integrating to a fixed scaled time or to the zero of velocity gives the same coefficients.

For completeness, any long first turn approaching this parabolic neighborhood falls in the range just analyzed. If \(h_s-h_p\ne0\), first set \(\lambda=|h_s-h_p|^{1/2}\) and \(w=\pm1\). Positive sign gives robust escape at a sufficiently large fixed scaled radius, by integration of the far acceleration bound or positive outward energy with a strict margin. Negative sign gives the first turn on the indicated scaled arc. In the former case one can choose the radius so large that the worst \(C/Y^2\) remaining speed-squared cost is smaller than the positive scaled energy margin. The continuous interpolation agrees on integer sections, and physical radial acceleration is negative in the high region. Thus a prescribed integer turn must have \(|h_s-h_p|\asymp m_1^{-2/3}\) and the negative sign. The zero-defect case stays parabolic. This establishes the needed uniqueness, also for sequences of parameters in a compact neighborhood.


## 9. Angular separation, accumulation and collision checks — PROVED

At the fixed high initial apocentre for §8 let \(\beta_0\) denote all the section parameters other than the launch variable \(a\), so the section coordinates are smooth functions of \((a,\beta_0)\) before substitution. In the limiting radial family the derivative of
\[
 D_s(a)=h_s(a)-h_p(x_s(a),z_s(a),L_s(a))
\]
is strictly positive at the parabolic member. At \(b=d=0\) the radial map is independent of the angular data (take the interpolation also respecting this triangular form, as in §3). By (9), \(h_p=O(x_s^4)\) with the same logarithmic \(x_s\) bound. Meanwhile at fixed apocentre
\[
 h_s'=X' X_a'+m X_a/X^2,\qquad X_a>0,\quad X_a'>0 .
\]
The \(h_p\) derivative costs \(O(X_a/X^3)\), smaller than the last positive term at a sufficiently high section. Thus transversality holds also for the nearby true shoots. Solve \(D_s=0\) first, then (8). For \(j\) large, \(m_1=j-\text{constant}\), so replacing \(\lambda^2\) by \(j^{-2/3}\) has no effect on leading coefficients. In particular on each connection
\[
 a_j(b)=a_\infty(b)+j^{-2/3}\left(\frac{c_p}{D_s'}+o(1)\right),
\quad
 b^{-q}H_{ij}(b)=G_i(b)+j^{-2/3}(B_i(b)+o(1)).                 \tag{13}
\]
Here \(G_i\) is the divided limiting angular momentum on the parabolic shot. \(B_i\) is \(c_p/D_s'\) times the angular derivative obtained by varying \(a\) along the section curve and propagating the linearization to infinity. Indeed differentiating the graph term \(\mathcal L_p\) in (8) contributes the tangent variation along the graph, and \(\mathcal L_h D_s'\) supplies its complementary initial-energy variation. This is also seen by decomposing the initial tangent into those two vectors before taking the limits in (11).

All convergence in \(j\) in (13) is uniform on a sufficiently small thin end. To detail the parameter issue, at the high initial section take the coordinates themselves and the mass, scale and energy parameters as independent inputs to the estimates in (8). They range over a compact set as the oscillatory phase varies. Their actual dependence on \(a,\log b\) has the regularity of §5. For the physical family one may need \(a\)-derivatives beyond first when expanding (13). This can be avoided as follows. In the smooth central and saddle matching equations keep the **incoming data independent** of \(\alpha\), solving the vertical matching equation instead for the incoming expanding vertical coordinate. The remaining incoming data consist of the divided horizontal expanding coordinate, stable variables, and energy. The horizontal equation solves for \(s_0\) and the outgoing match solves for \(c\). The derivative in \(c\) is unchanged at the limit, since the limiting shot is independent of the entry stable data. Thus these maps have arbitrary fixed orders in the independent parameters on a small neighborhood, by §5. In this description the required vertical coordinate is \(o(b)\) with derivatives, since its normalized slow projection vanishes for limiting vertical data. For freely varied stable data one needs only \(O(b)\), with derivatives. One can restrict the independent stable horizontal variable to \(b\) times a bounded coordinate by §4. Substitute the \(C^1\) launch curve and solve the vertical equation last, using its nonzero \(\alpha\) derivative. In particular the composed maps have first derivatives uniformly converging, after extracting the rotation, to smooth limiting derivatives. The physical version of (13) needs only first-order expansion in values, convergence of first derivatives of the **unexpanded** top map, and the leading \(j\partial_j\) derivative of the difference. To see this, use the mean value formula and first implicit differentiation. The inhomogeneity differentiated in \(\log j\) is \((-2/3)j^{-2/3}\) times its coefficient plus \(o(j^{-2/3})\). The other Jacobian tends to the parabolic one. Uniform continuity needed here follows from convergence in \(C^1\) on the thin end modulo the rotation and ordinary continuity on compact remainders. For the smooth integer interpolation (13) holds with every required fixed number of derivatives in both logarithms by Taylor's formula and §8, choosing the interpolation order accordingly.

We next show that \(G_i\) has the same cosine law as (7) and that \(B_i\) is bounded away from zero near its late zeros. At the limit \(b=0\), write \(\theta\) for the infinitesimal angular displacement from the exterior ray and \(H_1\) for the corresponding specific angular momentum, with sign chosen so
\[
 \theta'=P H_1,\quad H_1'=-K\theta,\quad
 P=X^{-2},\qquad
 K=\frac{Xr}{2}\big((X-r/2)^{-3}-(X+r/2)^{-3}\big).
 \tag{14}
\]
This follows by taking the torque, or subtracting \(X''\theta\) from the perpendicular equation for \(X\theta\). This \(P\) is a coefficient, independent of the period notation in §3. Along parabolic escape \(P,K\) are integrable at infinity. The end fundamental matrix and its inverse are finite by the integral equation and have determinant one. Hence the limiting \(H_1(\infty)\) is a nonzero row acting on (6). The convergence of §8, or the contraction on the parabolic graph, gives the \(C^1\) cosine law for \(G_i\). At its limiting zero \(\theta(\infty)\ne0\).

In differentiating (14) in \(a\) hold fixed the rotating input at ejection in (6). The identity
\[
 (\theta\,\partial_a H_1-H_1\,\partial_a\theta)'
 =-K_a\theta^2-P_a H_1^2                                       \tag{15}
\]
has strictly positive integral. Indeed \(X_a>0,\ P_a<0\), and \(K\) decreases strictly with \(X\) when \(r>0\), by expanding the inverse cubes in positive odd powers of \(r/(2X)\). The initial boundary term is zero. Near ejection \(\theta=O(u^{-1/2}),\ H_1=O(u^{1/2})\), and their \(a\)-derivatives gain \(O(u^\mu)\) from the radial variation on the unstable manifold. To see the gain, put the transverse equation in rotating normalized form on the half-orbit. Its coefficient variation from changing \(a\) is \(O(u^\mu)\), integrable from log time minus infinity with integral of the same order. The change from shape to angle and momentum has the displayed powers since \(H=u p\times w\). The angular input is fixed, so variation of constants proves the boundary claim.

At infinity \(X_a=O(X^2),\ X_a'=O(\sqrt X)\). For instance the linear version of (10) gives \(O(1)\) energy variation at fixed height and \(O(X^{5/2})\) variation of cycle time there. Converting at \(Y_n\asymp X^{-1/2}\) gives these bounds at fixed integer labels, then on each intervening cycle by bounded-time variation. At \(b=0\) the binary time is independent of \(a\). At the angular zero \(H_1=O(X^{-3/2})\), and \(\partial_a\theta=O(\sqrt X)\) suffices, by (10) or the integral equation. The fixed-height and fixed-time limits of \(\partial_a H_1\) agree since the time correction costs \(O(X^{5/2}X^{-3})\). The integral in (15) converges, using \(K_a=O(X^{-2}), P_a=O(X^{-1})\) and \(dt=O(\sqrt X)dX\). Thus
\[
 \theta(\infty)\,\partial_a H_1(\infty)>0 .
\]
The derivative is exactly the nonzero derivative needed in (13). By compactness for the two opposite normalized input vectors at the cosine zeros the lower bound persists. This argument is specific to the parabolic endpoint. At a moving finite turn there would also be an endpoint term.

Index late zeros by matching to the parabolic zeros \(b_{i\infty k}\), and write \(\ell_b=\log(1/b)\). Equations (7), (13) and the nonzero derivative of the limiting cosine imply, after shrinking the thin end and increasing a fixed \(j_0\) if needed,
\[
 \ell_{b_{ijk}}-\ell_{b_{i\infty k}}
     = j^{-2/3}(d_{ik}+o(1)),\qquad
 d_{ik}=-B_i(b_{i\infty k})/(\partial_{\ell_b}G_i)(b_{i\infty k}).
 \tag{16}
\]
The \(d_{ik}\) are bounded above in magnitude and away from zero, with a nonzero limit as \(k\to\infty\) because both numerator and denominator reverse sign at the opposite input. The uniform first derivative statement in \(j\) from (13) gives strict monotonicity for the tail and spacing asymptotic in magnitude to \((2/3)|d_{ik}| j^{-5/3}\) in log scale. For the smooth interpolation (16) has arbitrarily many prescribed logarithmic derivatives. The same expansion for \(N_{ijk}-N_{i\infty k}\) has a coefficient comparable in magnitude to \(N_{i\infty k}\) because \(F_{\ell_b}\sim3F/2\), and the changes of the solved intercept have bounded coefficients by the same implicit equations. For physical first derivatives in \(j\) it suffices to differentiate the implicit angular equation before expanding. This proves that there are countably infinitely many distinct sequences even for one connection. No claim of disjointness between different connections or every pair of early indices is needed. In any closed interval strictly inside the sufficiently thin end the only possible accumulation points of the auxiliary tests are the parabolic zeros, each of which is indeed approached locally. On the full end add the accumulation at zero.

### Classical arcs at integer hits

For the original right launch there is no earlier heavy collision on approach since the argument of S §8.1 applies uniformly at the intercept under consideration. Briefly, at high \(Y\), \(\beta/b\) from the vertical stays between \(1/4\) and \(3/4\), the imaginary inner oscillator data are \(O(b^2)\), and S (1) gives \(H'\ge -C b^2Y^{-3}\) everywhere and \(\ge c bY^{-3}\) on the fixed fraction with absolute reference cosine above .8. Integrating with the regularized multiplier gives \(H>0\) from every initial prefix starting at apocentre through the tail (weights comparable within a cycle). The fixed approach has strictly positive divided momentum by S (4). Then \(2\Im(\bar U U_\sigma)=-\kappa H\) excludes a heavy collision. The incoming and outgoing saddle charts have \(u>0\) and separated shapes. On the scaled central compact piece the nonzero join momentum in §2 excludes the only possible heavy collision. Pole clearance, strict signs and the transverse minimum persist. The rest of the motion to the prescribed maximum is increasing in \(Y\) up to the terminal turn by finite convergence, strict negative radial acceleration near a finite turn, and high concavity on a long climb.

One more check is required at intervening heavy minima after ejection. For a limiting zero of the angular test normalize the solution of (14) by \(\theta=1,\ H_1=0\) at the top (including infinity). It has \(\theta>0,\ H_1>0\) on the interval from the first post-encounter heavy **minimum after the first maximum** up to the top, with the top excluded. Indeed at time \(T\), if the climb continues that far, \(X\ge 2^{2/3}\). To see this, at any increasing height \(R\) integrate \(X''\le-2/X^2\) backwards from that height, discarding the endpoint speed. This gives \(t\le\pi R^{3/2}/4\). For \(X\ge R=2^{2/3}\),
\[
 K\le \frac{3}{2X^3}\frac{1+1/(12R^2)}{(1-1/(4R^2))^3}<2.2X^{-3}.
\]
From a maximum \(B\) the speed is at least \(2\sqrt{1/X-1/B}\). Substitution of \(\sqrt{1/X-1/B}\) gives \(\int P\,dt\le R^{-1/2}\) and \(\int K\,dt\le 2.2 R^{-3/2}\) from \(R\) to the top. Their product is less than one. Until a first backward zero of \(\theta\), the backward integral for \(H_1\) is positive and bounded by \(\int K\), and \(1-\theta\) is bounded by the product. This proves the assertion, with strict margins also at infinity.

Hence on fixed earlier pericentres the divided momentum cannot vanish. To justify it uniformly near a very late top, consider any sequence with a suspected heavy collision receding on the high climb. At a sufficiently high fixed apocentre the normalized direction has definite nonzero sign by the parabolic limit, and keeps it on the high arc by the \(O(Y^{-1/2})\) bound on its remaining change from (1) or S §2. The divided momenta are bounded there. Choose the sign of \(\theta\) positive. The exact torque over a full cycle, or from a heavy minimum to the following apocentre, is then strictly negative. In fact in axes of that cycle's apocentre, \(R\) is a real nonnegative radial ellipse plus \(O(bd)\) in the regularized variables, uniformly on that cycle, by the angular constraint at the apocentre and the bounded-time oscillator estimate of §3. The displacement of the light direction within a cycle is \(O(dY^{-2})\). In S (1) use \(|D_+|^2-|D_-|^2=2 Z\cdot R+(1-A)|R|^2/M\). Dividing the torque by \(dY^{-3}\) gives a negative multiple of the positive normalized angle times the squared radial separation, up to \(O(b+d+Y^{-1})\), with the multiple bounded below. The time multiplier is bounded and the weighted squared separation has a positive integral on each indicated arc, even starting at a regularized collision. The error is absorbed by taking the height large and \(b\) small. Summation backwards from zero at the brake therefore excludes zero at every such minimum. These estimates use the regularized orbit first. The auxiliary launch at a half-integer is itself a collision and is used only by extension. This completes the sufficiency check and the domain assertion of §1.


## 10. Counting both integer indices — PROVED given the transfer and crossings

For a fixed maximum (7) immediately gives the logarithmic bound in §1. A union over an unbounded set of maxima needs a separate argument. Group by one connection and one parabolic zero index \(k\). Write \(B=b_{i\infty k},\ Q=N_{i\infty k}\asymp B^{-3/2}\). For the physical family (16) shows that beyond a fixed \(j_0\) the clock is strictly monotone toward \(Q\), with distance \(O(Qj^{-2/3})\). Thus this cluster has at most
\[
 O(J+1+QJ^{-2/3})=O(Q^{3/5})\quad (J\asymp Q^{3/5})
\]
integer hits, by counting first indices, then possible integers. In particular every compact subinterval of the sufficiently thin end has only finitely many hits. This argument uses the leading derivative, not just the value error in (16). The bound alone would give \(O(\epsilon^{-9/10})\) on real shapes.

For a stronger estimate use §3's **smooth integer interpolation** both at the initial launch and on the final climb. At a right release with the stated brake it reproduces the same orbit at all section endpoints. Its zeros therefore include all the required integer pairs, though its noninteger outputs can differ from NOTE's. All the derivations of (7), (13), (16) apply as smooth estimates of any fixed finite order for this continuation. For each such order the cutoff might shrink, which is harmless by the preceding compact finiteness argument. Take \(B,Q\) now for this continuation. On a dyadic block \(J\le j\le2J\) put \(t=j/J,\ M_1=QJ^{-2/3}\). By (16) and the clock expansion following it,
\[
 \frac{N_{ijk}-Q}{M_1}=\gamma_k t^{-2/3}+o(1)\quad(1\le t\le2)       \tag{17}
\]
in every prescribed finite \(C^r\) norm, \(|\gamma_k|\) bounded above and below by positive constants. The assertion is uniform as \(J\to\infty\) on the sufficiently thin end for this order. Real \(j\) in this formula means the interpolated terminal section time. The finite index shift at the high starting section changes the right side by \(o(1)\) with all these derivatives. Equivalently one can apply the implicit theorem on each block to the equation for \((\ell_b-\ell_B)J^{2/3}\) after multiplying the angular equation by \(J^{2/3}\). Its limiting derivative is bounded away from zero, and the smooth estimates of §8 give (17) directly. This avoids any assertion of smoothness for a real launch through the collision seam to order \(r\).

Only \(1\le J\le Q^{3/2}\) matters, up to a factor two, since the rest gives \(O(1)\) by monotonicity. I detail the small determinant argument so no definability or transcendence hypothesis is needed. For integers \(U\ge2,V\ge3\), take the downward closed set
\[
 \mathcal A=\{0\le i<U,\ 0\le h<3\}\ \cup\
             \{0\le i<2,\ 0\le h<V\}.
\]
Write \(D=|\mathcal A|=3U+2V-6,\ S=\sum_{\mathcal A}i,\ R=\sum_{\mathcal A}h\).
The exponents \(i-2h/3\) are distinct, because an equal pair would differ by a positive multiple of \((2,3)\) in some order and the larger point would be outside the union. Consequently the functions
\[
 t^i\left((N_{ijk}-Q)/M_1\right)^h
\]
have all successive initial Wronskians bounded away from zero for \(J\) large, by (17) through order \(D-1\). For the limiting powers these are a nonzero Vandermonde times a power of \(t\) and nonzero powers of \(\gamma_k\). This means any \(D\) evaluations at distinct arguments have nonzero determinant. Indeed divide a vanishing linear combination by the first function and differentiate. The initial Wronskians of the new functions are the old ones with the first function included divided by its corresponding power, by row subtraction and the product rule. Induction using Rolle's theorem excludes \(D\) zeros of a nontrivial combination.

At integer pairs \((j,N_{ijk})\) the determinant of the **unscaled** monomials is a nonzero integer. Translating the second coordinate by the real \(Q\) leaves that determinant unchanged by triangular column operations. Thus for \(D\) points in a \(t\)-interval of length \(s\) we have
\[
 1\le C_D J^S M_1^R s^{D(D-1)/2}.
\]
For the upper bound use successive divided differences of the rows, extracting the product of pairwise argument differences. Their remaining entries are bounded by the derivative bounds divided by factorials by repeated Rolle (interpolate and subtract the polynomial). Cover \([1,2]\) by intervals just shorter than the resulting minimum length. The count is
\[
 O_D\left(1+(J^S M_1^R)^{2/(D(D-1))}\right).
\]
For \(u=\log J/\log Q,\ v=1-2u/3\), the limiting exponent as \(U,V\) increase in a fixed ratio is
\[
 \frac{3u U^2+2v V^2}{(3U+2V)^2}.
\]
Indeed \(S=3U(U-1)/2+V-3,\ R=V(V-1)+3(U-2)\). Optimizing with \(U:V=v:u\) gives \(uv/(3v+2u)=uv/3\le1/8\) for \(0\le u\le3/2\). At endpoints use one ratio tending to zero. By continuity and compactness a finite list of integer choices achieves \(1/8+\eta\) uniformly for any \(\eta>0\). Choose the differentiability order for that finite list first. Small \(J\) costs a constant, and the \(\log Q\) blocks can be absorbed by enlarging \(\eta\). This proves \(O_\eta(Q^{1/8+\eta})\) hits per cluster. The resonance \(3i-2h=\text{constant}\) explains the particular monomials and why simply using all monomials up to a growing degree in this proof would be invalid.

There are four connections, only finitely many earlier maximum indices to add for this choice of accuracy, and the \(Q\)'s grow geometrically. For \(b\ge\epsilon\) the relevant \(Q\)'s are \(O(\epsilon^{-3/2})\), since the \(b\)'s of a late cluster are comparable to \(B\). Sum and rename \(\eta\).

### A second determinant for primitive triples

For primitive triples of hypotenuse \(c\le X\) and short leg \(a\), \(a^2=(c-\sqrt{c^2-a^2})(c+\sqrt{c^2-a^2})\ge c\), because the difference is a positive integer. Hence \(b\ge X^{-1/2}\) and one shape gives at most one unordered primitive triple. This already gives \(O_\eta(X^{3/32+\eta})\). To improve it, use the rational
\[
 u_b=(1+A)/b=p/r
\]
in lowest terms. The legs and hypotenuse are proportional to \(2pr,p^2-r^2,p^2+r^2\), by the unit circle parametrization. The common divisor is at most two since \(p,r\) are coprime, so \(p\le\sqrt{2X},\ r\le b\sqrt{2X}\). In a late cluster \(r\lesssim B\sqrt X\).

Apply the determinant argument on exactly the same blocks but use \(u_b\) instead of \(N\). By (16), the translated ordinate \(u_{b_{ijk}}-u_B\) divided by \(M_2=B^{-1}J^{-2/3}\) converges to a nonzero bounded multiple of \(t^{-2/3}\) in the same derivative norms, uniformly bounded away from degeneracy since \(B\partial_{\ell_B}u_B\to2\). Thus the nonvanishing proof is unchanged. For integer \(j\) and rational \(u_b\), clearing the denominator of each row of the unshifted monomials costs at most \((C B\sqrt X)^{V-1}\) per row. Translating by the real \(u_B\) again leaves the determinant unchanged. We obtain the upper bound
\[
 O_{U,V}\left(1+
 [J^S M_2^R(CB\sqrt X)^{D(V-1)}]^{2/(D(D-1))}\right).
\]
This works even when \(M_2<1\). Choose \(U=2n,V=3n\) for a large fixed integer \(n\). The three exponents of \(J,M_2,CB\sqrt X\) tend respectively to \(1/12,1/8,1/2\). Thus the powers of \(J\) cancel, and the resulting bound is
\[
 O_\eta\left(1+X^{1/4+\eta} B^{3/8}\right).
\]
Indeed \(B\gtrsim X^{-1/2},\ J\lesssim Q^{3/2}\lesssim X^{9/8}\) whenever a block under consideration has a hit, so the \(O(1/n)\) errors on logarithmic exponents are absorbed by choosing \(n\) large. The still later tail was already bounded by monotonicity of the clock. Use this estimate for \(B\le X^{-4/9}\) and the real-shape estimate \(O_\eta(B^{-3/16-\eta})\) per cluster for \(B\ge X^{-4/9}\). Both give \(O_\eta(X^{1/12+\eta})\) at the join after renaming \(\eta\). There are \(O(\log X)\) clusters and \(O(\log X)\) blocks per cluster, absorbed by a further arbitrary exponent loss. Fixed early indices cost \(O(\log X)\) by (7). This completes the bounds in §1. They are upper bounds only. No distribution assumption on fractional parts was used.

## 11. What arithmetic does and does not give

**PROVED.** For rational \(b\), \(F(b)\) is algebraic. For primitive triples both legs divided by the hypotenuse are rational, a stronger restriction than rational \(b\) alone. In that case \(F^4=Y_0^6(M/m)^2/16\) is rational. An integer hit forces the intercept in the selected lift to be exactly \(F(b)-n\), so in particular algebraic of degree at most four in this latter case. The converse requirement is equality including the integer translate. Algebraicity alone supplies no such translate. Implicit integration, even of a rational vector field, need not preserve algebraicity of a time or of section coordinates. The equations in regularized coordinates and their real analyticity away from the seam give no theorem of arithmetic independence of that intercept. Small algebraic lower bounds for distances between *two algebraic* numbers do not apply when the other quantity is an unspecified shooting value. Even a transcendence result for an asymptotic multiplier would not transfer to individual terms with relative \(o(1)\) errors. For example rounding each large term of a geometric sequence gives the same relative asymptotic and can give an integer every time. The existence of a \(C^1\) error tending to zero on log scale still allows this example since one can interpolate the relative corrections with disjoint fixed-width smooth bumps in log scale, with derivatives tending to zero.

**PROVED.** Zero total angular momentum gives a relation between the two angular velocities, not their separate vanishing. Reversal at a true second rest is compatible with that relation and with conservation of energy. The incoming positivity argument is broken by the planar encounter. On the exterior arc the angular system (14) is restoring, and the zero-energy ejection focus rotates through unbounded angle as the mass tends to zero. There is no sign exclusion by that variational equation. Even the strict Wronskian (15) controls variation *between* the outward shots. It imposes no congruence on the number of revolutions before the shot. One can express the boundary equations variationally by integrating the first variation of the action by parts. The endpoint terms are momenta paired with independent endpoint displacements, and at two rests they vanish identically. With fixed duration the interior equations are Newton's equations. Varying duration gives the energy term, or it cancels in the fixed-energy action. None of these identities quantizes a classical action or an apsidal count. Varying the mass also changes the Lagrangian, so stationarity with respect to \(b\) is not an endpoint condition. Equidistribution, a measure-zero argument and generic codimension counts all allow exceptional exact hits. Even for arbitrary test sequences, rounding on a zero-density subsequence preserves any limiting fractional-part distribution.

**OPEN.** These observations rule out specific inferences. They do not prove the nonexistence of a stronger arithmetic or dynamical obstruction. In particular (17) and the determinant argument are not a lower bound for exceptions and do not establish a true positive counting exponent.

## 12. Programs and logs

**COMPUTER-ASSISTED.** Run `sh reproduce.sh` from this directory. It uses the supplied [compile](compile) with temporary directory here, the supplied interval primitives and coefficient calculation, [cover.cpp](cover.cpp), [batch.sh](batch.sh), [panels.cpp](panels.cpp), [identify.cpp](identify.cpp) and [check.py](check.py). The renamed unused main from the included connection source produces a compiler warning and is never called. Assertions must be enabled. The global files `global-a.log` through `global-g.log` cover the side edges and the middle edge apart from four coarse brackets in [panels.cpp](panels.cpp). The eight `gap-i-j.log` files fill both sides of each fine bracket. The files [panel 0](panel-0.log), [panel 1](panel-1.log), [panel 2](panel-2.log), [panel 3](panel-3.log) give the endpoint and derivative checks. The proof uses the program inequalities before decimal formatting. [check.log](check.log) records 11,718 leaves outside the fine brackets, including 1,091 sign reversals, 3,982 outward exits and 6,645 energy exclusions. [identify.log](identify.log) records the filter and distance checks. The existing results of P, A and S are used as results in those documents, with their review qualifications. This run does not re-certify their earlier interval integrations.

**NUMERICAL.** Run `sh explore.sh` separately to reproduce the reconnaissance. [scout.cpp](scout.cpp) and [scout.log](scout.log) locate likely transitions. [brackets.py](brackets.py) uses [point probes](bracket_probe.cpp) to narrow the search, with results in [brackets.log](brackets.log). It stops on an undecided query or a fixed iteration count. A question mark in this exploratory log has no bearing on the closed-interval panels. Neither bisection nor the coarse scan proves completeness. The directory `exploration` contains preliminary diagnostics from development, including an earlier finite-time bisection.
