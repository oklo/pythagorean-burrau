# A clock, two escape intervals, and the remaining infinite-crossing problem

I did **not** prove the whole integer conjecture or almost-sure escape on the zero-energy curve. I get an unconditional **51.5% lower density** of nonperiodicity, an explicit sufficient condition for individual triples, and a density-one exclusion with **no time bound** if the number of outer passages is bounded. I also get a density-one exclusion of short periods without a passage bound. With both budgets fixed the exceptional count has a power saving (Theorem D, Section 7.3). Here and below, unconditional includes the two small computer-assisted proofs supplied with this report.

There are two distinct ideas.

* Near a restricted triple collision one can test for a connection between two equilateral solutions by just **two scalar speed bounds**. This eliminates intervals of exceptional phases, even for the parabolic-to-parabolic problem with arbitrarily long excursions. It addresses the missing local input in `ZERO_ENERGY_PHASES.md`. An extra continuation argument is needed for the global conclusion.
* At one fixed binary apocentre, two coordinates of the arriving parabolic orbit are convex functions of the intercept. Secants give rigorous enclosures **between** mesh points. This makes it practical to cover whole intervals, including an interval of later escapes. The transfer below gives an explicit, deliberately very conservative threshold. No external integration certificates or literature-specific results on Sitnikov dynamics are assumed.

## 1. Statements

Divide the masses and lengths by the hypotenuse. Relabel so the masses are \(A,b,1\), with \(b\) the shorter leg in these units, \(A=\sqrt{1-b^2}\). Take the gravitational constant to be one and use the short side as length unit in the normalized problem, with time divided by \(b^{3/2}\). Rescaling preserves periodicity. Put
\[
 M=1+A,\quad N=M+b,\quad
 Y_0=A\sqrt{M^{-2}+b^{-2}},\quad
 t_m=\frac{\pi Y_0^{3/2}}{2\sqrt{2N}},\qquad
 F=\tfrac12 Y_0^{3/2}\sqrt{M/N}.
\]
Time elapsed since release in these units is \(\theta\). Let \(Y\) be the distance of the light body from the heavy centre of mass. A passage in the statements means a strict local minimum of \(Y^2\) at positive time, strictly before the specified brake. It is defined without changing pair labels.

**Theorem A (individual triples).** If
\[
 0<b\le 10^{-400},\qquad
 \{F\}\in [0.300,0.365]\ \cup\ [0.470,0.920],
 \tag{1}
\]
then there is a classical collision or an escape. This applies also to real triangles. The test on an integer triple is algebraic. For example **every odd integer \(k\ge 10^{101}\)** works in
\[
 p=162k^4+4k+1,\qquad ((p^2-1)/2,\ p,\ (p^2+1)/2).
\]
The estimates dictate the cutoff. I make no claim of a transition there.

**Theorem B (zero-energy exceptional sets).** In the eccentricity-one restricted problem specified in Section 2, the arrival phases giving a triple collision or parabolic escape after finitely many centre crossings form a countable set. In particular the phases giving a regular simultaneous brake form a countable set. Apart from a countable set, the alternatives are hyperbolic escape and infinitely many transverse centre crossings into the indefinite future. The second alternative is the only remaining measure question.

**Theorem C (arithmetic).** Use any one of these sampling conventions.

1. Sample \(1\le n\le X\) in \((4n^2-1,4n,4n^2+1)\).
2. Sample **all primitive triples** of hypotenuse at most \(H\) and shorter leg fraction \(b\le\delta(H)\), with \(\delta\to0\) and \(\delta(H)\ge 2/\sqrt H\) eventually. Count without leg order.
3. More generally take any sequence of finite probability samples with \(b\to0\) in probability and the distribution of \(\{F\}\) tending weakly to uniform.

The lower limiting proportion of collision or escape is at least \(103/200\). For every fixed \(L>0\) and integer \(J\ge0\), the proportion having **any** period \(P\) such that
\[
 P/2\le t_m+L\quad\text{or}\quad
 \#\{\text{passages before }P/2\}\le J
 \tag{2}
\]
tends to zero. In particular, even allowing unlimited time, any fixed passage budget fails on a density-one set. Both bounds can be replaced by the same function tending to infinity sufficiently slowly. In sampling convention 1 it can even be chosen computable (Section 7). I give no useful growth rate.

**Conditional conclusion.** If the set of infinite-crossing phases in Theorem B has length zero, the collision-or-escape proportion in Theorem C tends to one. The periodicity question could conceivably be easier than this hypothesis.

## 2. The incoming parameter and the two ends at infinity

Use an absolute restricted time \(t\) with the pair at apocentre at zero. Write
\[
 r=\cos^2\psi,\quad t=\psi/2+\sin(2\psi)/4,\quad
 z''=f(t,z)=-\frac{2z}{(z^2+r^2/4)^{3/2}}.
 \tag{3}
\]
Thus \(dt=r\,d\psi\), the forcing period is \(T=\pi/2\), and the binary collisions are \(c_j=(j+1/2)T\), \(j\in\mathbb Z\). At these times a nonzero \(z\) is regular. The first-order equations for \((z,v=z')\) in \(\psi\) are analytic there. A triple collision means \(z\to0\) at a \(c_j\). The parameter is \(a\in\mathbb R\), with phase fraction \(a/T=\chi/(2\pi)\) modulo one. Time measured from the monopole arrival is \(t-a\), so the mean anomaly is \(4(t-a)+\chi\). We enter from below, \(y=-z\), with
\[
 w=(3(a-t))^{2/3},\qquad y=w+O(w^{-1})\qquad(t\to-\infty).
 \tag{4}
\]

Here are details establishing uniqueness, analytic dependence **in the intercept**, and the needed local analytic test at the other end. With \(Dg(t)=\int_{-\infty}^t(t-s)g(s)\,ds\), solve
\[
 h=D[f(\cdot,w+h)+2/w^2],\qquad y=w+h.
\]
The identities \(w'=-2/\sqrt w,\ w''=-2/w^2\) give
\[
 D(w^{-m-3})=w^{-m}/[2m(2m+3)]\qquad(m>0).
 \tag{5}
\]
The inhomogeneity at zero is at most \(3/(4w^4)\). On a fixed ball in \(\sup w|h|\), the derivative of the integrand is bounded by \((4+o(1))/w^3\) far back. Thus a ball of radius one is invariant and the contraction constant tends to \(2/5\). Any solution of (4) satisfies the integral identity by integrating twice, since the acceleration difference is integrable with a first moment and the difference tends to zero. Uniqueness follows also on a larger fixed ball by moving farther back. For real \(a\) the iterates starting at zero give \(h\ge0\) on the tail. The same construction works for complex \(a\) near any fixed real value with the norm weight fixed at that value and the power branches continued from positive arguments. Indeed on a sufficiently early tail even disks of radius a small fixed fraction of the distance to the tail endpoint from \(a\) work, by the same strict estimates with slightly changed constants. Uniform convergence gives analyticity. At a large negative observation time \(t\), taking that time as the tail endpoint and using Cauchy's estimate gives \(h_a=O(w^{-5/2})\). In particular \(y_a>0\) there. Analytic flow in \(\psi\) now transports the dependence to every regular finite observation phase.

On any monotone leg with \(Y=|z|\) and \(H_z=v^2/2-2/Y\),
\[
 \frac{dH_z}{dY}=\frac{2}{Y^2}\left[1-(1+r^2/(4Y^2))^{-3/2}\right]
 \in[0,3/(4Y^4)].
 \tag{6}
\]
A leg escaping with speed tending to zero has \(-1/(4Y^3)\le H_z\le0\). Integration of its inverse speed gives \(t=Y^{3/2}/3+\text{constant}+O(Y^{-1/2})\). Time reversal, sign choice and (4) therefore parametrize **all** such legs. At a fixed sufficiently late time on one such leg the parabolic states locally form an analytic graph in position and velocity by the nonzero parameter derivative just proved. Any nearby parabolic leg already moving out there and never turning has nearby intercept, by the inverse-speed estimate (or by taking a farther section and using the uniform tail contraction). More explicitly, all possible intercepts at that fixed observation time and large radius lie within \(O(Y^{-1/2})\) of the monopole value, and the derivative has one strict sign throughout this range. The incoming estimate also gives
\[
 t(Y)=a-Y^{3/2}/3+O(Y^{-1/2}).
\]
For \(Y\ge20\) the absolute constant here can be taken as one by (6).

All ordinary zeros of \(z\) are simple by uniqueness. On a fixed side of the origin acceleration points strictly inward. A final outward leg must go to infinity, since otherwise acceleration is bounded away from zero after some time. A final inward leg must hit the centre in finite time. Outward \(H_z>0\) suffices for hyperbolic escape, and every hyperbolic escape attains it. These facts also prove openness of this test. The only finite-time obstruction left to examine is at \(c_j\).

## 3. Magnifying a triple collision

### 3.1. The limiting saddle

Just before a binary collision \(c\), set \(u=\sqrt r,\ \tau=-\log u,\ x=z/u^2,\ y=dx/d\tau\) (local notation). Then \(dt/du=-u^2/\sqrt{1-u^2}\), and
\[
 z'=\sqrt{1-u^2}(y-2x)/u,\qquad
 \dot u=-u,\quad \dot x=y,\quad
 (1-u^2)\dot y=(1-2u^2)y+G'(x),
 \quad G(x)=x^2+\frac2{\sqrt{x^2+1/4}}.
 \tag{7}
\]
Dots are \(\tau\)-derivatives. These follow by substitution in (3). The bound \(|z''|\le 8/u^4\) gives \(z'=O(1/u)\), hence \(z\) has a limit and differs from it by \(O(u^2)\). For a nonzero limit the equation is regular. For zero limit, \(x,y\) stay bounded. The derivative of
\((1-u^2)y^2/2-G(x)\) is \((1-u^2)y^2\). On a bounded forward orbit the limit set is compact, connected, invariant, lies in \(u=0\), and has constant energy. It therefore consists of one equilibrium, \(x=0\) or \(x=\pm l\), \(l=\sqrt3/2\). Here and below these limit-set facts follow by intersecting nested closures of orbit tails and applying continuous dependence to time translates. At zero the transverse eigenvalues solve \(\lambda^2-\lambda+14=0\). The local stable manifold is exactly the invariant \(u\)-axis by hyperbolicity. The trivial solution cannot arrive from infinity. At each \(\pm l\), \(G''=9/2\), giving one unstable and two stable directions. Thus a triple collision has finitely many preceding zeros locally and is described near the equilibrium by an analytic stable manifold of codimension one. I use the standard analytic stable manifold theorem for a hyperbolic equilibrium.

On \(u=0\), the unstable branches from \(+l\) have
\[
 x=l+\sigma d,\qquad y=\sigma\sqrt{2(G(x)-11/4+J)},\qquad
 J(0)=0,\quad dJ/dd=|y|,\qquad \sigma=\pm1.
 \tag{8}
\]
Indeed \(G\ge G(l)=11/4\), energy increases by \(\int y^2\,d\tau\), and after departure \(y\) cannot vanish. Each branch reaches \(d=10\) since \(J\) is strictly positive and increasing away from its origin and the vector field has at most linear growth. Negative Lagrange branches are obtained by reflection.

Equation (8) describes the **incoming half** of a motion with parabolic binary \(r=(3|t|)^{2/3}\), with collision now at \(t=0\). To see this, take \(u=(-3t)^{1/3}\) on \(t<0\), and \(z=u^2x(-\log u)\). Equation (7) with the coefficients at \(u=0\) is exactly the transformed light equation, \(z'=(y-2x)/u\). Translation of log time fixes \(d=10\) at \(u=1\). This freedom is positive scaling of space and time.

### 3.2. A scalar integer certificate

At \(u=1\) the positive branch has \(10<z<11\), the negative branch \(-10<z<-9\). The bounds proved by `branches.py` are
\[
 -.544<z'_+<-.541,\qquad -.032<z'_-<-.029.
 \tag{9}
\]
Here are the complete rules for the certificate. Use \(10^5\) steps in \(d\) of width \(h=10^{-4}\), fixed-point unit \(10^{-18}\), integer square root rounded down. Bound \(G-11/4\) at nodes by squaring the truncated argument, enclosing the square root by adjacent grid points and dividing outwards. The program floors the two summands separately and adds two units for the upper bound. The error from truncating \(l\) is at most 40 units by \(|G'|<40\) on the range. Between nodes take endpoint extrema, adding 0 at a possible minimum and \(5/4\) at a possible maximum at zero. The first node is exactly a minimum. For lower and upper bounds \(m,M_*\) on this potential difference on a step and current \(J\in[L,U]\), the new bounds before directed rounding are
\[
 L+h\sqrt{2(L+\max(m,0))},\qquad
 U+h\left(h+\sqrt{h^2+2(U+M_*)}\right).
\]
For the upper bound the maximum derivative \(D_*\) obeys \(D_*^2\le2(U+hD_*+M_*)\). This proves the recursion even at the non-Lipschitz starting point. The final square root in (8) and \(y-2x\) give (9). The comparisons in the script are integer comparisons. Decimal printing plays no role.

For the remaining time \(1/3\) the acceleration has magnitude at most \(2/8^2\) while \(|z|\ge8\), which preserves that lower bound by (9). On the minus branch the acceleration is positive, on the plus branch negative. Both have strictly negative vertical velocity at zero. The signed quantity
\[
 B_*=\operatorname{sgn}(z(0))\,z'(0)\sqrt{|z(0)|}
\]
is invariant under scaling and reflection. It lies below \(-1\) for the plus branch and in \((0,1/5)\) for the minus branch. Time reversal negates it. **No incoming branch continues to either outgoing Lagrange saddle.** Indeed reversing an outgoing solution tending to such a saddle in similarity variables gives one of the incoming unstable branches, up to scaling and reflection, or the equilibrium itself. The equilibrium would have \(z(0)=0\). The two sets of possible signed values are disjoint.

### 3.3. What nearby trajectories must do

On the outgoing parabolic model use \(u=(3t)^{1/3},\ \tau=\log u,\ x=z/u^2\). Then \(\ddot x+\dot x=G'(x)\), with energy derivative \(-\dot x^2\). Consider the future starting at any fixed positive model time. If \(x\) is bounded on this future so is \(\dot x\) by energy. The same limit-set argument gives an equilibrium. Section 3.2 leaves only zero. The eigenvalues there are nonreal with negative real part. In real linear coordinates making the linear part a rotation plus scalar contraction, the angular speed stays bounded away from zero near zero, so there are arbitrarily many simple zeros. If \(x\) is unbounded as \(t\to+\infty\), at an outward crossing of a sufficiently large \(|x|\) we have
\[
 z'=(2x+\dot x)/u,\qquad z z'>0,\qquad (2x+\dot x)^2/2>2/|x|.
\]
This is already the strict escape test. It is unnecessary to decide which branch takes which alternative.

For clarity, the following is the precise compactness consequence used below. Suppose a sequence of arriving restricted solutions converges in parameter to one with first triple collision at \(c\). Assume they are regular before \(c\) and are not themselves colliding at \(c\). After passage to a subsequence they **either pass the strict escape test arbitrarily soon after \(c\), or have arbitrarily many zeros arbitrarily near \(c\)**. Also in a neighborhood of the given parameter, triple collision at \(c\) itself is exactly one local analytic condition.

To prove both assertions, enter a small closed saddle neighborhood in (7) sufficiently late that the limiting solution remains in its interior. For any sequence off the local stable manifold the first exit times tend to infinity. A convergent subsequence of exit points has its whole backward orbit in the neighborhood, by continuous dependence on each fixed backward interval. Taking a sufficiently small local isolating neighborhood for the hyperbolic saddle, this is a point of the local unstable manifold distinct from the saddle, in \(u=0\). Follow it to \(d=10\), choosing the neighborhood small enough. This hit is transverse by (8). At the corresponding hits on the sequence let \(u=\epsilon\to0\). Divide \(z,r\) by \(\epsilon^2\) and \(t-c\) by \(\epsilon^3\). On either side of zero the rescaled time as a function of \(U=u/\epsilon\) is
\[
 \pm\int_0^U s^2(1-\epsilon^2s^2)^{-1/2}\,ds .
\]
After reflection if needed, the initial rescaled position and velocity converge to the branch data enclosed in (9). Using signed \(U\) across the collision gives ordinary smooth dependence on every fixed compact segment of the model where the light distance stays positive, including \(U=0\) by Section 3.2. Thus off-manifold nearby solutions cannot collide at \(c\), and any fixed number of model zeros or the strict escape inequality persists. On the manifold there is collision by (7). Pulling its defining equation back to the initial parameter at a fixed early entry section gives the asserted analytic condition. Earlier regularity up to entry is open by compactness and (4).


## 4. Removing intervals of exceptional phases

Work on the **line** of intercept times \(a\), with the binary schedule fixed. This removes a potential problem with analytic continuation around the phase circle.

First fix \(c_j\) and consider the parameters with first collision there. At each such point the set is locally analytic by Section 3.3. If it contains an interval, take a maximal open interval of membership. The number of earlier zeros is locally constant there. Indeed (4) controls the far past locally uniformly, ordinary zeros are simple, and stable orbits near the saddle have fixed sign for the rest of the approach. This gives one finite count on the interval. At any finite endpoint the limiting trajectory cannot have an earlier collision. Otherwise Section 3.3 would force escape before \(c_j\) or unbounded counts along a subsequence. Regularity at \(c_j\) would be open, so there must be collision at \(c_j\). The local analytic condition now extends the interval across the endpoint by the identity theorem. Thus an interval would have to be the whole line, impossible for \(a\) very large by (4). Consequently this set consists of isolated points, hence is countable for each \(j\).

Now prescribe the number \(k\ge1\) of centre crossings and the **specific gap** \((c_j,c_{j+1})\) containing the last one. Consider globally regular arrivals escaping parabolically with this prescription. Locally at any such point the property is analytic. Follow through the last zero to a sufficiently far fixed outgoing time and apply the analytic graph test of Section 2. The finite itinerary persists to that time, and membership in the graph then guarantees the required future. Conversely a member nearby must still be on its final outward leg there.

An interval of membership again has no finite endpoint. To see this, first consider a possible limiting triple collision at or before \(c_{j+1}\). Section 3.3 rules it out since all members have exactly \(k\) zeros and none passes the strict escape test. With regularity through \(c_{j+1}\), the \(k\) zeros persist in the limit, including the last one strictly in its gap. This follows by compactness, simplicity, uniform control of the far past and nonvanishing at regular binary collisions. From the last zero onward each member moves out monotonically. The limit cannot turn at a finite time, since a turn at nonzero height is transverse. It cannot have a later collision either, being bounded away from zero after an initial outward segment. It escapes and is parabolic, as strict hyperbolic escape is open. Thus the endpoint belongs to the same local analytic set and extension is forced. The whole line is impossible as before. This proves countability after taking the union over \(j,k\). Fixing the gap matters. Without it, the final leg could disappear to infinite time in an endpoint argument.

At a regular simultaneous brake the binary is at apocentre and \(z'=0\). Reflection in that time gives an outgoing copy of the parabolic past. This proves Theorem B, including the brake assertion. Infinitely many crossings cannot accumulate at finite time by Section 3.1 and regular uniqueness.

## 5. An explicit comparison for positive mass

I give the transfer estimates because the numerical windows by themselves are restricted results. The proof uses the energy cancellation and oscillator ideas of `SQUARE_FAMILY_EXPLICIT.md`. The estimates below also give the convergence needed for arbitrary fixed itineraries.

### 5.1. Equations and the long fall

In the units of Section 1 put \(R=q_3-q_1\), \(Z=q_2-(Aq_1+q_3)/M\), \(Y=|Z|\), \(\Phi(X)=X/|X|^3\). In complex planar notation rotate and reflect to start at \(R=1,\ Z=A/M-iA/b\) with zero velocities. In this section primes are physical scaled derivatives, in \(\theta\) or a translate of it. Subtraction of Newton's equations gives
\[
 R''=-M\Phi(R)+P,\quad P=b[\Phi(Z-AR/M)-\Phi(Z+R/M)],
 \quad Z''=-\frac NM[A\Phi(Z+R/M)+\Phi(Z-AR/M)].
 \tag{10}
\]
Set \(R=U^2,\ d\theta=|U|^2 ds,\ e=|R'|^2/2-M/|R|\). Substitution gives, with subscript \(s\) denoting differentiation,
\[
 U_{ss}=(e/2)U+(|U|^2/2)\overline U P,\qquad
 e_s=2\Re(U_s U\overline P),\qquad 2|U_s|^2=M+e|U|^2 .
 \tag{11}
\]
These equations together with (10) for position and velocity of \(Z\) multiplied by \(|U|^2\) are smooth through a heavy collision if the outer distances are positive. We may stop at any classical collision. Let \(\omega=\sqrt{M/2}\), \(C=\cos(\omega s)\), \(D_0(s)=s/2+\sin(2\omega s)/(4\omega)\). Initially \(U=1,U_s=0,e=-M\). The reference binary has \(U=C,\theta=D_0\). Its mean frequency is \(4\omega\), and \(4\omega t_m=2\pi F\) by the radial Kepler fall integral.

For the rest of Section 5 suppose \(b\le10^{-400}\). All estimates are uniform as \(b\downarrow0\). We first work down to \(Y=20\). Bootstrap \(|U-C|, |U_s-C_s|\le .01,\ |\theta-D_0|\le1,\ v_b=-Y'\ge g=\sqrt{1/Y-1/Y_0}\). The last inequality starts immediately by the radial acceleration estimate below or by Taylor expansion at release. We have \(|R|\le1.1\), heavy offsets at most .56 and
\[
 |Z''+N\Phi(Z)|\le10 Y^{-4},\qquad |P|\le 4bY^{-3}.
 \tag{12}
\]
Indeed the linear terms in the heavy offsets cancel. Use \(\|D\Phi\|\le2/|X|^3,\ \|D^2\Phi\|\le24/|X|^4\) by differentiation, on segments of distance at least \(.96Y\). For the angular momentum \(L=Z\times Z'\),
\[
 \int_Y^{Y_0}\frac{dS}{S^3 g(S)}
 =2g/Y_0+2g^3/3\le 2g/Y,\qquad
 |L|\le 20g/Y .
\]
Here and in tail integrals \(g(S)^2=1/S-1/Y_0\). Thus \(Y''=-N/Y^2+O(13/Y^4)\) with the displayed absolute bound, including \(L^2/Y^3\). Integration in radius gives
\[
 |v_b^2-2Ng^2|\le 26g^2/Y^2,\qquad 1.9g\le v_b\le3g .
 \tag{13}
\]
These estimates preclude any turn.

For the inner energy use the *exact* identity
\[
 e+M=-\frac{M^2 b}{AN}\Delta\left(\frac{|Z'|^2}2-\frac NY-NW\right),
 \quad
 W=\frac1M\left(\frac A{|Z+R/M|}+\frac1{|Z-AR/M|}\right)-\frac1Y ,
\]
where \(\Delta\) subtracts the release value. It follows from total energy using reduced masses \(A/M,Mb/N\). Taylor expansion gives \(|W|\le Y^{-3}\). Integrating the acceleration error as \(26\int_Y^{Y_0}S^{-4}dS\) and adding \(L^2/Y^2\) gives \(|\Delta(|Z'|^2/2-N/Y)|\le 6Y^{-3}\). Hence \(|e+M|\le50 bY^{-3}\). The oscillator in (11) differs from \(U_{ss}+\omega^2U=0\) by forcing bounded by \(40bY^{-3}\).

For any nonnegative increasing weight \(h\) along the fall,
\[
 \int_0^s h\,ds\le 2\int_0^\theta h\,d\theta+6h(s).
\]
This follows by integration by parts using \(|s-2\theta|\le3\). The sine and cosine variation-of-constants formulas and (13) now give
\[
 |U-C|,\ |U_s-C_s|\le 800 bY^{-3/2},\qquad
 |\theta-D_0|\le10^5 b\log(10/b).
 \tag{14}
\]
For the second bound integrate \(\big||U|^2-C^2\big|\le 3|U-C|\) and apply the weight estimate to \(Y^{-3/2}\). The physical integral is at most
\(\int_{20}^{Y_0}dY/(Y\sqrt{1-Y/Y_0})\le 2\log(10/b)\)
by substitution. This closes the bootstraps strictly. The bounds imply arrival in finite time unless a collision intervenes. On any unbounded \(s\)-interval (14) would force unbounded physical time.

We need a better direction estimate than (12) alone gives. Let \(\beta\) be the lifted angle of \(Z\) from the negative vertical and \(D\) the maximum of \(|\beta|\) up to the current point. Then
\[
 |(Z'')_{\rm tangential}|\le 40(D+5000b)Y^{-4}.
 \tag{15}
\]
Here are details of the constants. Rotate \(Z\) back to the vertical. The rotated binary vector differs from the horizontal \(C^2\) by at most \(1.1D+2400b\). Subtract the constant and linear terms from each field \(\Phi(Z+h)\). The remainder on \(|h|\le.56\) is bounded by \(5Y^{-4}\) and has offset derivative at most \(16.8Y^{-4}\) by the bound on \(D^2\Phi\). Each offset differs from its equal-mass reference \(\pm C^2/2\) by at most \(.51(1.1D+2400b)+b\), and the two field weights differ from 1 by at most \(2b\) each. The reference has zero tangential component. This proves (15). Integrate torque and then \(\beta'=L/Y^2\) to get
\[
 |L|\le80(D+5000b)g/Y,\qquad
 D\le b+40(D+5000b)/Y^2.
\]
In particular \(D\le1000b,\ |L|\le10^6 b g/Y\). The initial angle, smaller than \(b\), has been retained.

### 5.2. Matching the clocks with an error bound

Let \(a=T\{F\}\), \(t=\theta-t_m+a\). Compare the full time \(t_b(Y)\) to the incoming restricted time \(t_*(Y)\) in this same convention. Write \(v_*(Y)=-dY/dt\) on that restricted leg. For \(Q=b^{-1/4}\) I claim
\[
 \sup_{20\le Y\le Q}|t_b(Y)-t_*(Y)|\le 10^4 b^{1/8}.
 \tag{16}
\]
The power is only for convenience. The argument does not replace a divergent phase at a moving section by its leading term.

At \(Q\), the flight-time difference from the **finite-mass** radial reference is bounded by
\[
 10\int_Q^{Y_0}\frac{dS}{S^2g(S)}\le20Q^{-1/2}
\]
by (13). The remaining reference time from \(Q\) to zero is the integral of \(1/(\sqrt{2N}g)\) from 0 to \(Q\). Its difference from \(Q^{3/2}/3\) is at most \(10b Q^{5/2}\), by \(1/Y_0\le2b,\ |N-2|\le2b\). Together with Section 2 this gives a time difference at most \(40 b^{1/8}\) at \(Q\). Also \(|v_b^2(Q)-v_*^2(Q)|\le50Q^{-3}\) by (6), (13).

To compare accelerations put \(\psi=\omega s-\pi\lfloor F\rfloor\) on the true trajectory and let \(t_0(\psi)=\psi/2+\sin(2\psi)/4\). Exactly
\[
 t_0(\psi)=\omega D_0(s)-\lfloor F\rfloor T,\qquad
 t=a+\theta-t_m,\qquad \omega t_m=FT.
\]
Thus \(|t_0(\psi)-t|\le100\sqrt b\) on the tail by (14), \(1-\omega\le b^2\), and \(t_m\le10 b^{-3/2}\). Crucially \(r^2\) is 2-Lipschitz in physical time since its derivative is \(-4\sin\psi\cos\psi\), even though \(r\) has a cusp. The reference radial force
\[
 f(t,Y)=-2Y/(Y^2+r(t)^2/4)^{3/2}
\]
has derivative with respect to \(r^2\) at most \(3/(4Y^4)\). With \(E\) the supremum on the left of (16), (10), (14), (15) and the centrifugal term give
\[
 |Y''-f(t_*(Y),Y)|\le 10^8 b/Y^2+ (200\sqrt b+2E)/Y^4 .
 \tag{17}
\]
For example the rotated offsets differ from \(\pm C^2/2\) by less than \(3000b\), so the direct field difference is bounded by \(4b/(.96Y)^2+2.01\cdot6000b/(.96Y)^3\), and \(L^2/Y^3\le10^{12}b^2/Y^6\).

Using \(d(v_b^2)/dY=2Y''\) and its restricted counterpart, integrate (17) in radius to bound the squared-speed difference by
\[
 50Q^{-3}+2\cdot10^8 b/Y+(400\sqrt b+4E)/(3Y^3).
\]
Both speeds exceed \(1.8/\sqrt Y\) on this interval. The reciprocal speed difference is therefore bounded by \(Y^{3/2}/10\) times this expression. Integrating from 20 to \(Q\) gives \(E\le100 b^{1/8}+E/4\) (use \(10^8 bQ^{3/2}=10^8 b^{5/8}\)). This proves (16). In particular at \(Y=20\) the errors in time and speed are less than \(10^{-44}\), tending to zero with \(b\).

### 5.3. A fixed incoming section and the numerical starting apocentre

At \(Y=20\), in the common \(\psi\) clock, the full light state tends uniformly to the restricted one at that phase with the same \(a\). In fact the error is below \(10^{-42}\), by (14)–(17), the angular bounds and the bounded derivatives in physical time near this section. Replace \(U\) by \((-1)^{\lfloor F\rfloor}U\) for comparison. Equations (10)–(11) are smooth in \(\psi\) and parameters, including at binary collision in the limit, provided the two outer distances are positive. Ordinary continuous dependence therefore gives convergence over **any fixed regular restricted continuation**, also along sequences with convergent phase. If fractions tend to 1 one can use the lift \(a=T\). An earlier classical collision always suffices.

Here are explicit details for the two windows. For \(a/T\in[.300,.920]\), the restricted incoming \(y=-z\) satisfies \(y\ge w\) up to \(t=0\). Indeed this holds with \(y'-w'\ge0\) far back by the integral equation, and \(f(t,y)\ge -2/w^2\) for \(y\ge w\). Hence \(y\ge1.25\) for \(t\le0\). At the \(Y=20\) hit, \(-31<t_0(\psi)<0\), so the remaining \(\psi\)-length to zero is less than 65.

From this hit through at most 10 more units of \(\psi\) after zero, as long as the outer separations exceed .009, we have
\[
 |U-\cos\psi|,\quad |U_s+\omega\sin\psi|,\quad |e+M| <10^{14} b .
 \tag{18}
\]
Indeed under the bootstrap \(|U|,|U_s|\le2\) we have \(|P|\le 3\cdot10^4 b\), \(|e_s|\le 2.4\cdot10^5 b\) over fewer than 80 units of \(s\). Apply the oscillator formula as in (14) with these bounds and the initial errors. This closes the bootstrap.

For precision about the small transverse coordinate, put \(\mathcal R=\cos^2\psi\), and use the maximum of the Euclidean position and velocity errors. Under (18), the outer equation in \(\psi\) is
\[
 (Z,V)_\psi=\mathcal R\left(V,-\Phi(Z+(1/2)\mathcal R)-\Phi(Z-(1/2)\mathcal R)\right)
       +\text{error},\qquad V=Z',
 \tag{19}
\]
with error at most \(10^{26}b\) when \(|V|\le130\) and all comparison segments to the reference offsets stay at distance \(>.009\). This follows from \(\|D\Phi\|\le2/.009^3\), (18), and \(\big||U|^2/\omega-\mathcal R\big|\le 10^{15} b\). Up to \(\psi=0\), bootstrap an outer state error of .01. For \(t_0\le-1\) the light height \(w\ge(3(1+.300T))^{2/3}>2.6\), so the Lipschitz bound for the main term is \(\mathcal R\). For the final unit of physical time it is at most \(4\mathcal R\) using \(y\ge1.25\). The restricted speed is at most \(2/\sqrt y\) by (6). Gronwall gives error below \(10^{-42}e^{35}+65\cdot10^{26}be^{35}<10^{-25}\) at all these phases, closing the bootstrap. In the horizontal component alone, the main force vanishes at zero horizontal position for **any** vertical height. The same estimate from initial horizontal position and velocity bounded by \(10^7 b\) gives horizontal error below \(10^{45} b\). Thus at \(\psi=0\) we may use vertical boxes enlarged by \(10^{-8}\) and still have extremely small horizontal data.


## 6. A certificate for the two closed windows

### 6.1. Interpolation and the start from infinity

Write \(\alpha=a/T\). For \(t\le0\) and \(.299\le\alpha\le.920\) both \(z(t)\) and \(v(t)\) are **convex** in \(\alpha\). To prove this start at \(-S\) with \(y=w,\ y'=w'\). The resulting \(y\) stays above \(w\) by the comparison in Section 5.3. As \(S\to\infty\) these solutions converge to the arrival, by the tail contraction and finite continuation. More explicitly, use the truncated integral with \(h=0\) before \(-S\). Picard iteration has the same uniform geometric error and each fixed iterate converges pointwise by dominated convergence, also for the differentiated time integral. On this range \(f_y\ge0,\ f_{yy}\le0\), since \(y>1\) and the latter derivative has sign \(3r^2/4-2y^2\). Both initial values are concave in \(a\). For \(q=y_{aa}\) on the finite solution, \(q''=f_yq+f_{yy}y_a^2\) preserves \(q,q'\le0\) by the cooperative linear system (or Picard iteration of the integral equation). Take limits and negate. This is why a finite grid works even though the last part of the motion is highly sensitive.

The grid is initialized at \(\psi=-m\pi\), \(m=32\) or 64. There \(t=-mT,\ w=(3T(m+\alpha))^{2/3}\). The following bounds justify the boxes. Let \(c=5/64,\ e_1=y-w-c/w\). For \(w\ge28\),
\[
 |e_1|\le .014 w^{-3},\qquad |e_1'|\le .08 w^{-9/2}\quad\text{at a binary apocentre}.
 \tag{20}
\]
The first inequality holds throughout the tail. For the proof, with \(g_1=r^2-5/8\),
\[
 e_1''=A_1 e_1+\tfrac34g_1 w^{-4}+R_1,\qquad
 |A_1|\le4w^{-3},\quad |R_1|\le .51w^{-6}.
\]
Indeed \(A_1\) is the divided difference of \(f\). Expand at \(w+c/w\) using \((1+x)^{-3/2}=1-3x/2+R,\ 0\le R\le15x^2/8\) for \(x\ge0\). The remainder constant is bounded by \(6c^2+3c+15/64<.51\), and \((c/w)''=10c/w^4\). A primitive of \(g_1\) in physical time, with \(s_1=2\psi\), is
\[
 G_1=\sin s_1(1+\cos s_1)\left[3/32-(1-\cos s_1)/48\right].
\]
It vanishes at apocentre. Its own primitive \(G_2\) can be centred with \(|G_2|\le1/36\), because the rise on a positive half-cycle is \(\int_0^2 x^2(2.5+x)\,dx/192=1/18\) and the fall is equal.

Integrate \(D(g_1 w^{-4})\) twice by parts. With \(p=w^{-4}\) one gets the bound \((p+2\int p'+\int(t-s)p'')/36=4p/36\) with integrals over the past. For the time derivative at apocentre the bound is \(2p'/36\) since \(G_1=0\) there. Thus (5) in the norm \(\sup w^3|e_1|\) gives
\[
 \frac{.51/54+1/(12\cdot28)}{1-4/54}<.014 .
\]
There is no prior stronger decay assumption here. The linear equation with the actual bounded \(A_1\) is contractive in both the \(w\) and \(w^3\) norms, so its solutions agree. At apocentre \((.51+4\cdot.014)/9+1/(3\cdot28)<.08\) gives the derivative claim using \(p'=8w^{-11/2}\).

For \(m=32,\ w>28\) the two error radii used are \(9\cdot10^{-7},5\cdot10^{-8}\). For \(m=64,\ w>44\) they are \(1.7\cdot10^{-7},4\cdot10^{-9}\). They exceed (20). At \(\psi=0\) let \(A_*,B_*,C_*\) enclose one coordinate at three consecutive grid points \(k-1,k,k+1\) divided by the grid denominator. Throughout fraction \(s\in[0,1]\) of the cell starting at \(k\), the lower bound is the lower endpoint of \(B_*+s(B_*-A_*)\), the upper bound the upper endpoint of \(B_*+s(C_*-B_*)\), by convexity. Interval evaluation on any closed subcell followed by enlargement by \(10^{-8}\) gives the initial boxes used in the final integrations.

### 6.2. Reproducing and checking the integration

The complete source `window.cpp` uses only the standard library. The files `branches.py` and `window.cpp` are parts of the proofs. My commands in this directory were

```sh
python3 -B branches.py
c++ -O3 -ffp-contract=off -std=c++17 window.cpp -o window
./window > window.log
```

The numerical hypotheses are ordinary correctly rounded IEEE binary64 operations and square root, nearest rounding, no reassociation, no contraction, and assertions enabled. No assumption on cube-root accuracy is needed because the proposed brackets are checked by cubing. The two literals for \(\pi\) enclose it (also obtainable from the alternating arctangent series for \(16\arctan(1/5)-4\arctan(1/239)\)). The functions `up` and `dn` enlarge each rounded endpoint by \(2^{-51}\) times its magnitude plus \(10^{-200}\) before a final rounding. This exceeds both the original rounding error and the loss in the enlargement, including near subnormal results. Unrounded choices of axes, centres and radii are either arbitrary floating-point representatives subsequently enclosed by interval operations, or tested by inequalities. Bounds in this text have slack for the rounding of decimal literals.

Here is the verification argument for the finite algorithm.

1. The mesh unit in \(\psi\) is \(\pi/2048\). The array of normalized derivatives (Taylor coefficients) of \(r\) uses the degree 40 and 41 Taylor series of cosine and sine at arguments of magnitude at most \(\pi\), with radius \(10^{-26}\) larger than either remainder. Then \(r''=2-4r\) in this variable. A step of length \(h\) encloses \(r,r_\psi\) throughout by enlargements \(h,2h\), with \(0\le r\le1\).
2. Write \(q=z^2+r^2/4\). Given a proposed position radius, `advance` computes a lower bound on \(q\) throughout that position tube and an enclosure of the velocity using \(|dv/d\psi|\le 2r/q\). It requires \(h\sup r\sup|v|\) strictly below the proposed radius, so first exit is impossible. All accepted steps have \(q>.00010,\ |z|\le101,\ |v|\le120\) in the tube. A failed trial is discarded.
3. The coefficient recursions are products for \(z_\psi=rv,\ v_\psi=-2rzg,\ g=q^{-3/2}\). The division in `jet` solves \(2qg_\psi+3q_\psi g=0\). For the first velocity coefficient a mean-value form uses the exact derivative \(-2r(r^2/4-2z^2)g/q\). The degree 11 Taylor polynomial at the start plus the degree 12 term evaluated over the whole tube encloses the true endpoint by Taylor's theorem. The remainder test for choosing step length is only for efficiency. All step sizes count integer mesh units. The start-to-zero loop must end at index zero, checked in the code.
4. The second window uses a rotated box in its last integration. If the state is in \(c+B X\), with \(B\) having columns \((a,b),(-b,a)\), let \(P_h\) be the degree 11 step polynomial including its constant term. The next state belongs to \(P_h(c)+[DP_h]B X+\text{remainder}\), enclosing the derivative on the axis-aligned hull. The two columns \([DP_h]B\) are computed by `varjet`, the variational Taylor recursion \(\delta z_\psi=r\delta v,\ \delta v_\psi=-2r(1-3z^2/q)g\,\delta z\) truncated to degree 11. This differentiates the polynomial, so no derivative remainder is required. The remainder for the state is still taken on the entire tube. The new axes are chosen from the first transported column. Both the columns and the recentring error are transformed by the interval inverse, dividing by \(a^2+b^2\) for the new axes. The code never assumes exact orthonormality.
5. The final loop accepts only at \(z>.59,\ v>0,\ v^2/2-2/z> .000099\). It checks also that the sum
\[
 \mathcal G=\sum h\,\sup r\,\max\left(1,\frac{2}{(\inf q-10^{-6})^{3/2}}\right)
 \tag{21}
\]
is at most 240, with interval bounds step by step. Subdivision of cells is by exact dyadic bisection, including the endpoints. Every requested cell must pass both halves whenever subdivided.

The successful run gave the following results. The printed maximum of (21) is rounded and is only diagnostic.

| Closed fractions | grid denominator | \(m\) | cells passed | accepted subcells | maximum printed \(\mathcal G\) |
|---|---:|---:|---:|---:|---:|
| .470 to .920 | 200 | 32 | 90/90 | 215 | 201.001 |
| .300 to .365 | 1000 | 64 | 65/65 | 2029 | 182.393 |

This proves restricted escape throughout both intervals, with slack at the starting section. It does not rely on a surveyed crossing count.

### 6.3. Transfer through the window and for all later time

For the full orbit compare from \(\psi=0\) to a scalar orbit with the **actual vertical data** there, which are included by Section 5.3. Only the horizontal error remains initially. Under a bootstrap outer state error of \(10^{-10}\) in the maximum norm of Section 5.3, all interpolated separations in (19) have squared length at least the step lower bound of \(q\) minus \(10^{-6}\) by \(|z|\le101\) and (18). In particular they exceed .009 in length. These bootstraps can be started and closed together since (18) needs only this separation bound. The Lipschitz integral for (19) is at most \(2\mathcal G\) by the field derivative bound and the two heavy terms. The interval from zero has length less than 10 in \(\psi\). Gronwall now gives a state error at most
\[
 (10^{45} b+10^{27}b)e^{480}<10^{-100}.
\]
The bootstrap holds throughout. At the accepted endpoint, writing \(Z_y\) for the vertical component,
\[
 Z_y>.58,\qquad Z_y'>0,\qquad (Z_y')^2/2-2/Z_y>9\cdot10^{-5}.
 \tag{22}
\]

Here is an all-time check that avoids needing to integrate to a very distant outgoing section. Bootstrap \( -3<e<-1\) and \(|\Im R|<d=10^{-6}\), true at (22) by (18). Both heavy vertical offsets are bounded by \(d\), hence \(Z_y''\ge-N/(Z_y-d)^2\). Thus
\[
 (Z_y')^2/2-N/(Z_y-d)
\]
starts above \(5\cdot10^{-5}\) and is nondecreasing while \(Z_y'>0\). In particular \(Z_y'>.009\). The forcing obeys \(|P|\le 2b/(Z_y-d)^2\). The energy bootstrap implies \(|U|,|U_s|\le2\). On each complete interval of \(s\)-length \(2\pi\), physical duration is at least .1. To verify this last bound integrate
\[
 (\Re(\overline U U_s))_s=M/2+e|U|^2+
 \Re\left(\overline U\, |U|^2\overline U P/2\right).
\]
Indeed \(|U||U_s|\le M/\sqrt8<1\) by the constraint and \(e<-1\). The last term has magnitude at most \(8|P|\), so \(3\int|U|^2ds\ge\pi M-2- 2\pi\cdot8\sup|P|>.3\). Consequently, including a last partial interval,
\[
 \int |P|\,ds\le4\pi b\sum_{j\ge0}(.57+.0009j)^{-2}<10^5 b .
\]
Equation (11) keeps \(|\Delta e|\le8\cdot10^5 b\). For \(W=\Im U\), let \(D_W^2=W_s^2-eW^2/2\). By differentiating, \(D_W\) has upper derivative bounded by \(4|P|+|e_s|D_W\), also at zero by continuity or a norm estimate. From (18) and Gronwall \(D_W<10^{16} b\), hence \(|\Im R|\le 4\sqrt2 D_W<d\). Both bootstraps close. The regularized equations continue with unbounded physical time unless stopped at a classical collision. Vertical escape follows. This proves (1).

For later use, any *fixed* regular restricted hyperbolic escape transfers qualitatively as well. Choose a late phase off heavy collision with \(Z_y\) (after reflection if necessary) arbitrarily large and vertical speed bounded below. Section 5.3 gives convergence to it, \(e\to-2\), and imaginary inner data tending to zero. The preceding bootstrap applies with a fixed smaller positive speed lower bound if needed. The integrable force estimate is then \(O(b)\), with constant depending on that orbit. The conclusion persists for phases and small masses in a neighborhood by the same strict inequalities.


## 7. Arithmetic and exclusion of periods

### 7.1. Sampling the clock

Write \(u=q/p\) in lowest terms, \(b=2u/(1+u^2)\), \(A=(1-u^2)/(1+u^2)\), and \(x=p/(2q)\). The inverse \(u=b/(1+A)\) is rational for every integer triple. Substitution in Section 1 gives
\[
 F=\mathcal F(x)=\frac{x^{3/2}}2
 (1-1/(4x^2))^{3/2}(1+1/(4x^2))^{3/4}(1+1/(2x))^{-1/2}
 =x^{3/2}/2-x^{1/2}/8+O(x^{-1/2}).
 \tag{23}
\]
All fractional powers here are positive real. In particular \(\mathcal F''(x)\sim(3/8)x^{-1/2}\) by analyticity after removing the leading factor. For \(x=n\) the van der Corput second derivative estimate on \(D\le n\le2D\) bounds the exponential sum at each fixed nonzero integer frequency by \(O_h(D^{3/4})\). Dyadic summation and Weyl's criterion give equidistribution, also on large dyadic blocks.

For the individual example put \(m=9k^2,\ \ell=4k+1\). Then \(p=2m^2+\ell,\ x=m^2+\ell/2\). For \(m\ge100,\ |\ell|\le2\sqrt m\), (23) gives
\[
 \left|F-\frac{4m^3+(3\ell-1)m}{8}-\frac{3\ell^2}{64m}\right|\le\frac{10}{\sqrt m}.
\]
Indeed the remainder after the first two terms of (23) is at most \(2/\sqrt{x}\) for \(x\ge2\) by the mean-value bound on the first two factors and the second derivative bound on \((1+t/2)^{-1/2}\) for \(0\le t\le1/2\). Expand \((1+\ell/(2m^2))^{3/2}\) through degree two with cubic remainder at most \(|\ell/(2m^2)|^3\), and use \(|\sqrt{1+s}-1|\le |s|\) in the second term. For odd \(k\), \(m\equiv1,\ell\equiv5\bmod 8\), so the first fraction has residue \(1/4\) modulo one. The next term differs from \(1/12\) by less than \(1/k\). At the indicated cutoff the sum is inside the smaller interval of (1) and \(b<1/m^2<10^{-400}\). Since \(p\) is odd the halved triple is primitive. This finishes Theorem A.

For sampling convention 2 put \(R_0=\sqrt H,\ \eta=\delta/(1+\sqrt{1-\delta^2})\), so \(\eta\to0,\ \eta R_0\ge1\). Use all coprime \(p,q>0\) with \(q\le\eta p\), and
\[
 p^2+q^2\le H \ \text{for opposite parity},\qquad
 p^2+q^2\le2H \ \text{for both odd}.
\]
Indeed the Euclid entries \(p^2-q^2,2pq,p^2+q^2\) have common divisor 1 or 2 respectively by coprimality, and the inverse above gives uniqueness with the short leg chosen. For large \(H\) there are \(\gg\eta R_0^2\) such pairs. When \(\eta R_0\) is bounded use \(q=1\) and odd \(1.1R_0\le p\le1.3R_0\). When \(\eta R_0\to\infty\), already the triangle \(p\le .9R_0,\ q\le\eta p\) has area \(\eta(.9R_0)^2/2\) and count equal to that area plus \(O(R_0)\). Excluding common divisors \(2\le d\le D\) costs at most the area times \(\sum_{d\ge2}d^{-2}<1\) plus \(O_D(R_0)\). The remaining tail costs \(O(\eta R_0^2/D)\) by counting multiples in the bounding rectangle, since \(\lfloor X/d\rfloor\le X/d\). This also proves the needed lower bound by subsequences for arbitrary variation of \(\eta R_0\).

For exponential sums remove coprimality by Möbius inversion, cutting at fixed \(D\) with the same rectangle tail bound. Discard \(p<\epsilon R_0\) from the original sample first at a cost \(O(\epsilon^2\eta R_0^2)\). In each fixed \(q\)-row and divisibility term the allowed \(p\)'s are a bounded number of progression intervals of step at most \(2D\), by parity and the radial cutoff. On them the absolute second derivative of \(h\mathcal F(p/(2q))\) in \(p\) is comparable to \(R_0^{-1/2}q^{-3/2}\) for fixed \(\epsilon,h\ne0\). The second derivative bound is therefore
\[
 O_{\epsilon,h,D}(R_0^{3/4}q^{-3/4}+R_0^{1/4}q^{3/4})=o(R_0)
\]
uniformly for \(1\le q\le\sqrt2\eta R_0\). Summing the rows, then letting \(D\) increase and \(\epsilon\) decrease, proves Weyl's criterion. No uniform distribution of a fixed real shape parameter was assumed.

### 7.2. From an infinite-crossing limit to a finite obstruction

The length of (1) is .515. Its boundary is null, so the frequency conclusion follows under convention 3. More generally let \(E\) be the open set of restricted strict escapes. By Section 5.3 and the all-time argument of Section 6.3, each compact subset of \(E\) transfers for all sufficiently small \(b\). Finite unions of closed subarcs give lower limiting collision-or-escape proportion at least \(|E|\), in fractions of the circle. Theorem B proves the conditional conclusion.

For a classical period \(P\), reflection at the release and periodicity give reflection at \(P/2\), hence a rest there. Conversely a second regular rest gives a periodic extension by reflection. We only use the necessary direction. On the initial fall \(Y\) strictly decreases after release, so there is no such brake through \(Y=20\). For \(U\ne0\), a brake in the common chart requires \(U_s=0,\ V=0\). The limiting pair has \(U_s=-\sin\psi\). In particular a limiting **binary collision cannot masquerade as a brake**.

Fix \(J,L\) and a phase giving infinitely many restricted crossings. There is no simultaneous restricted brake by reflection, and all its crossings are simple. Follow it from \(Y=20\) through at least \(J+1\) crossings and until \(t-a>L+1\), taking the endpoint strictly beyond the chosen crossings. This is a compact regularized interval with positive minimum outer separations. The continuous function \(|U_s|+|V|\) has positive minimum there. Around each selected crossing choose disjoint subintervals on whose ends \(z^2\) exceeds its middle value strictly. By the convergence in Section 5.3 the no-brake test, endpoint time bound and all these dips persist for nearby phases and sufficiently small \(b\), unless a classical collision already intervenes. Each dip gives an interior local minimum of \(Y^2\), strict for a classical solution because it is analytic and \(Y^2\) is nonconstant. Thus there can be no period satisfying either part of (2). This proof does not assume that a late excursion has a bounded duration.

The union of these open neighborhoods and the strict escape neighborhoods has full length by Theorem B. Take finite closed subarcs in it with total length arbitrarily close to one, and use a common sufficiently small mass bound by compactness. Weak convergence and \(b\to0\) in probability prove Theorem C. A diagonal choice of successively increasing fixed bounds yields a common divergent bound depending on the sample index.

Here is a more precise computability argument for convention 1. It is included to distinguish an unbounded time theorem from a proposed explicit rate.

* For each integer \(j\ge2\) search for a finite list of closed rational phase intervals of union length \(>1-1/j\) and a rational \(b_0>0\) certifying the preceding alternatives with \(J=L=j\) for \(0<b\le b_0\). Dovetail searches over intervals, smaller upper bounds, rational time partitions and accuracies. The Section 5 start at \(Y=20\) is effectively enclosable. For the restricted state, iterate the tail contraction of Section 2 at an early fixed time (for example with \(w\ge100\), unit ball and contraction bound \(1/2\)), then integrate forward to the transverse hit. Finite iterates are computable by quadrature with (5) bounding omitted infinite tails, and the derivative integral has the same effective convergence by its Lipschitz estimate. The inverse of the strictly increasing binary clock is computable by monotone bracketing. For the true hit use (13)–(17), (14) and (15), with the squared-speed difference bound following (17), and \(t_0(\psi)\) at the hit. These are shrinking boxes as \(b_0\downarrow0\) and the phase interval shrinks. The elapsed time offset is \(t_b-a\). No integration over the many initial cycles is needed.
* From there one can verify strict tests in (10)–(11) by ordinary rational interval enclosures in regularized time, including time as a variable. For example use a trial compact tube, first-exit bounds by the interval field and interval Euler steps with a second derivative remainder. On compact regular segments the field and its first derivatives are bounded. Widths satisfy \(d_{i+1}\le(1+Ch)d_i+Ch\,d_{\rm param}+Ch^2\) for step \(h\), with outward precision chosen to add at most \(h^2\). This follows directly by bounded derivatives of the finite interval expressions away from their singular denominators. Hence strict finite tests are found by refinement. For escape one may use (22) with arbitrary rational positive speed margin, choosing the vertical sign, smaller \(d\), and smaller \(b_0\) and imaginary data to close the explicit series estimate of Section 6.3. Every limiting strict escape admits these tests at some finite phase. For the other alternative use only strict inequalities on a finite interval as above. Each good phase therefore lies in the interior of some certifiable interval, which proves termination of the finite-list search.
* On \(2^d\le n<2^{d+1}\) take the largest \(j\le d\) for which the list has been found in the first \(d\) steps of a fixed dovetailing, all masses are small enough and the actual clock hits its union on a fraction at least \(1-2/j\) of that block. All these comparisons are finite and algebraic. Use 0 by default. Every fixed \(j\) eventually qualifies by dyadic equidistribution. Thus this block function tends to infinity and the relative exception counts tend to zero on the blocks, hence on initial segments as well. Taking the function on the block containing \(n\) proves the asserted computable version.


### 7.3. A power saving when **both** budgets are fixed

**Theorem D.** For fixed \(J,L\) there is a finite set \(S\) of phase fractions and constants \(C,\gamma>0\) such that every sufficiently thin real triangle having a period satisfying **both** inequalities in (2) has
\[
 \operatorname{dist}(\{F\},S)\le C b^\gamma.
 \tag{24}
\]
Thus the count for \(n\le X\) under convention 1 with both bounds is \(O_{J,L}(X^{1-\epsilon})\) for some \(\epsilon>0\). The exponent is existential. The argument handles phases approaching triple collision, where a regular analytic zero estimate alone would be insufficient.

**Proof.** On a compact interval of lifts, the collision set of Section 4 for fixed \(j\) and fixed number of preceding zeros is **finite**. It is discrete and closed. Indeed, for an accumulating sequence the argument at the interval endpoint in Section 4 works unchanged. An earlier triple collision would imply escape or arbitrarily many zeros, and at \(c_j\) regularity is open. Local stable membership preserves the count. Likewise the parabolic departure set for fixed last gap and fixed count is finite by that section's endpoint argument for sequences.

Use lifts \(0\le a\le T\). Include in \(S\) all first triple collisions by \(t=T+L\) with at most \(J\) earlier centre crossings, and all simultaneous regular brakes by that time with at most \(J\) earlier crossings, recording fractions modulo one. This is finite. The past is uniformly free of zeros and triples before some fixed time by (4). At a brake, the centre is nonzero, and reflection gives at most \(2J\) total crossings, the last one bounded above in time by twice the brake time minus the uniform past bound. Only finitely many last gaps enter.

If (24) fails take a sequence with \(b\to0\) and distances greater than \(b^{o(1)}\), meaning greater than \(b^{\gamma_i}\) with positive \(\gamma_i\to0\). Pass to subsequences so \(a\to a_0\) and the absolute brake times \(a+P/2-t_m\) tend to \(t_*\le T+L\). There is a uniform lower bound from the \(Y=20\) section. If \(a_0\) is regular through \(t_*\), the limiting brake is simultaneous. This follows from Section 5.3, because the time functions converge in \(\psi\) and the limiting clock is strictly increasing, even at its isolated critical points. If there is a first triple at \(c\le t_*\), use that instead. All crossings strictly before the event give persisting dips before the brake, so \(a_0/T\) is in \(S\) modulo one. In particular
\[
 \lambda=|a-a_0|\longrightarrow0,\qquad \log(1/\lambda)=o(\log(1/b)).
 \tag{25}
\]

On compact regular segments up to a fixed \(\psi\), comparison to the restricted orbit of the **current** \(a\) costs \(O(b^{1/8})\) by (14)–(17) and Gronwall from the actual section phase. The inner oscillator errors are \(O(b)\) there by (11), (14) and bounded outer forcing divided by \(b\). In the regular case the brake therefore has \(\psi\) within \(O(b)\) of the limiting apocentre \(k\pi\), and \(|v(k\pi;a)|=O(b^{1/8})\), writing \(v\) in the \(\psi\) clock. This analytic function of \(a\) is not identically zero by Theorem B. Its finite vanishing order contradicts (25).

It remains to justify comparison at a degenerating triple. There is no earlier simultaneous restricted brake for \(a_0\), since reflection would preclude its collision. Use the fixed small saddle neighborhood in Section 3.3. The signed local defining function of its stable manifold at entry is analytic in \(a\), vanishes at \(a_0\) and is not identically zero by Theorem B. Its absolute value is bounded below by \(c_0\lambda^m\) for some positive integer \(m\). In straightened coordinates the normal component \(\xi\) satisfies \(\dot\xi=A\xi\) with bounded \(A\), since the vector field is smooth and tangent at \(\xi=0\). The exit takes at most \(C_1+C_2\log(1/\lambda)\) units of log time. Indeed one can take \(A\) positive and bounded away from zero by the positive unstable eigenvalue and a sufficiently small chart. The additional log time to \(d=10\) stays bounded along the exit subsequence of Section 3.3. Therefore the corresponding incoming \(u=\epsilon\) satisfies
\[
 \epsilon\to0,\qquad \log(1/\epsilon)=o(\log(1/b)).
 \tag{26}
\]
Here the exit is for the **restricted** trajectory at parameter \(a\). We next show why the true trajectory must follow it on this scale.

On the approach from fixed small \(u\) to \(\epsilon\), use identical \(\psi\) for the two motions, \(u=|\cos\psi|\) decreasing, and log time \(-\log u\). The restricted \(|z|/u^2,\ u|v|\) are bounded by (7) and the compact branch segment to the hit. The distances to the two primaries are at least \(u^2/2\). Bootstrap full outer state differences
\[
 D=u^{-2}|Z-iz|+u|V-iv|\le 1/10
\]
and \(|U-\cos\psi|\le u^2/100\) with \(|U_s|\le2\), using the sign convention of Section 5.3. On this tube \(|P|\le Cb u^{-4}\), and (11) on a bounded interval of \(s\) gives
\[
 |e+M|+|U-\cos\psi|+|U_s+\omega\sin\psi|\le C b\epsilon^{-4}.
 \tag{27}
\]
For this estimate one can use the forced oscillator with reference frequency \(\omega\) since \(U,U_s\) are bounded. In particular (26) makes the inner bootstrap strict.

The upper derivative of \(D\) in log time is at most \(C D+C b\epsilon^{-10}\). To see the orders explicitly, \(d\psi/d\tau=u/\sqrt{1-u^2}\), the reference clock factor is \(u^2\), the actual one differs by \(O(b\epsilon^{-4})\) by (27), and the physical field and its position derivative are \(O(u^{-4})\) and \(O(u^{-6})\) along the comparison segments. In the position equation the coefficient of \(|V-iv|\) after weighting is \(O(u)\), and in the velocity equation that of \(|Z-iz|\) is \(O(u^{-2})\). The omitted mass and offset errors, clock errors and weight derivatives are bounded by the stated right hand side using \(|V|\le C/u\). Gronwall over \(O(1+\log(1/\epsilon))\) therefore gives \(D\le b^{1/8-o(1)}\) by (26), closing the outer bootstrap.

Across the binary collision use \(\nu=(\psi-\psi_c)/\epsilon\), with \(\psi_c\) the forcing collision phase. The incoming hit has \(\nu=-\arcsin(\epsilon)/\epsilon\to-1\). On any fixed \(\nu\)-interval from this hit to a finite outgoing model test, the scaled states \(Z/\epsilon^2,\epsilon V\) converge to the model of Section 3.3. In detail, in these variables the clock multiplier of the scaled velocity and the scaled gravitational field is \(|U|^2/(\omega\epsilon^2)\to\nu^2\), the offsets use \(R/\epsilon^2\to\nu^2\), and the weights tend to one. The model has a strictly positive minimum scaled outer distance on that interval. Bootstrap half this separation. Then (27) continues with a different constant since \(|P|\le Cb\epsilon^{-4}\), and the two coefficient limits follow uniformly from (26) and \(\sin(\epsilon\nu)/\epsilon\to\nu\). Smooth continuous dependence closes the separation bootstrap. This argument never divides by the actual binary separation.

There is no true brake before the test. On the compact prefix this follows from the absence of earlier limiting brakes. From small incoming \(u\) through the scaled test, \(|\sin\psi|\) is bounded away from zero and (27) applies. If the model has arbitrarily many zeros select \(J+1\) of them, giving disjoint persisting dips before any possible brake. Otherwise select a strict outward escape test. To check the latter at positive mass, reflect vertically if needed and take \(d=d_0\epsilon^2\) in Section 6.3 with \(d_0>0\) small enough for the strict scaled energy inequality. At the hit \(Z_y-d\ge c_1\epsilon^2\), the lower speed bound from that inequality is \(c_2/\epsilon\), and the initial imaginary inner data are \(O(b\epsilon^{-4})\). The same complete-block calculation applies since \(\sup|P|=O(b\epsilon^{-4})\). Its series is now bounded by
\[
 C b\sum_{j\ge0}(c_1\epsilon^2+.1c_2 j/\epsilon)^{-2}
 =O(b\epsilon^{-4}).
\]
Thus the energy and imaginary oscillator changes remain small enough to keep \(|\Im R|<d\) by (26), and the true orbit escapes or collides. Either model alternative contradicts the chosen sequence, proving (24).

Finally the second derivative estimate from (23) on \(D<n\le2D\) gives
\[
 |S_h|\ll h^{1/2}D^{3/4}+h^{-1/2}D^{1/4},\qquad h\ge1.
\]
The Erdős–Turán inequality with cutoff \(\lfloor D^{1/6}\rfloor\) gives normalized discrepancy \(O(D^{-1/6})\). Since \(b\asymp1/D\) and \(S\) is finite, (24) bounds the count there by \(O(D^{1-\min(\gamma,1/6)})\). Dyadic summation proves Theorem D.


## 8. What the area argument does and does not control

Here is an additional necessary condition on any positive-length counterexample to almost-sure escape. It also gives a conditional route to density one distinct from directly estimating lengths of survivor intervals.

**Proposition.** Choose one sufficiently early fixed observation time \(t_f\), before the first crossing for all \(0\le a\le T\). At that instant vary the inward speed from its parabolic value \(v(a)\) to \(v(a)+s\), keeping the same position, \(0<s<1\). Let \(w_j(a)\) be the length in \(s\) giving at least \(j\) regular centre crossings. Then
\[
 \int_0^T \sum_{j\ge2} w_j(a)\,da<\infty .
\]
In particular for almost every intercept \(j w_j(a)\to0\), even on any putative positive-length set of infinite returns at \(s=0\).

**Proof.** Write \(Y_f(a)=-z(t_f;a)>0\), with \(Y_f'>0\) uniformly on this compact interval by Section 2. Choose \(t_f\) early enough for this monotonicity throughout \([0,2T]\). The initial area element on this fixed-time slice is \(Y_f'(a)\,da\,ds\). Every such perturbed state has an unbroken past from infinity. In backward time its positive distance starts with greater speed than the parabolic comparison, and the acceleration \(f(t,y)\) is increasing in \(y\) throughout this distant region. Thus its distance excess is at least \(s\) times the elapsed backward time. The slice with \(0\le a<T\) hits each of these orbits at most once modulo binary time translation. One period earlier its distance is already at least \(Y_f(a+T)\ge Y_f(T)\) by periodicity and comparison. Earlier still it is farther away.

At \(z=0\) use phase \(t\bmod T\), signed velocity \(v\), and area \(|v|\,dv\,dt\). The map from the initial slice to each specified regular crossing preserves these areas. Indeed the extended field \((1,v,f(t,z))\) preserves volume and contraction of that volume form with the field gives the two section forms up to orientation. Equivalently use the smooth \(\psi\) equation, which has divergence zero in \((z,v)\) and flux \(r|v|d\psi\,dv\) at the crossing. A section at \(t_f\) can be chosen off binary collision. The images for different crossing numbers are disjoint and each map is injective by backward uniqueness, the unique incoming slice hit and the absence of earlier crossings.

The set of crossing states which cross again has finite area. Put \(r_0=r(t)>0\) at the crossing. For a time \(c r_0^{3/2}\) with small absolute \(c>0\) one has \(r\ge r_0/2\), since \(|(r^{3/2})'|\le3\). Thus \(|z''|\le32/r_0^2\) then. If \(|v|\ge C r_0^{-1/2}\), for large fixed \(C\) it keeps at least half its speed, attaining \(|z|\ge c C r_0/2\) with positive outward \(H_z\). The remaining area is bounded by \(C^2\int_0^T dt/r=\pi C^2\). The disjoint images of the \(j\)-th crossing on data with at least \(j+1\) crossings fit inside this area. Summation proves the integral bound. The nonnegative widths decrease with \(j\), so summability implies \(j w_j\to0\) by considering the last half of each partial sum. \(\square\)

Thus it would suffice to show that almost every infinitely returning parabolic arrival has nonsummable one-sided survival widths, for example \(w_j\ge c(a)/j\) on infinitely many \(j\). I have **no** such lower bound. In unstable scattering the widths could be exponentially small. The argument proves neither escape at a prescribed speed nor any rate on that curve.

## 9. Referee checks, failures and next step

### Checks and corrections

* **An isolated zero argument needs a global obstruction.** Local analyticity by itself permits whole intervals. I checked the endpoint argument on the lifted line and fixed both the crossing count and the gap of the final crossing for the parabolic case. A count alone does not bound the elapsed time. The first earlier singularity, rather than a presumed final singularity, is the one magnified in Section 3.
* **A limiting binary collision is delicate in two different ways.** Raw physical time is a bad coordinate for the heavy state there. I used (11) for that state and the Lipschitz observable \(r^2\) for the radial-force comparison. Near a triple collision I checked separately that an off-manifold approach cannot be another triple at the same prescribed time. A merely formal use of codimension one could miss returning sheets. For Theorem D the binary binding energy in the magnified units tends to zero, so a terminal criterion needing a uniformly tightly bound binary in those units would fail. The estimate with \(d=d_0\epsilon^2\) is in the original short-side units.
* **Tail uncertainty is not a point initial condition.** I rederived the arrival bounds using (5), checked the derivative cancellation at apocentre, and used convexity only on the incoming side up to absolute time zero. The first direct interval attempts lost the enclosure on later passes. Rotating the two error directions in the last integration and using the derivative of the finite Taylor polynomial removed most of the wrapping. I checked that the whole-tube remainder is added even in this version.
* **Roundoff and margins.** I reran the two-window test with `-O2`, the relative enlargement in `up` and `dn` increased from \(2^{-51}\) to \(2^{-48}\), the secant-box enlargement doubled to \(2\cdot10^{-8}\), and the cap on (21) reduced from 240 to 230. Both windows still passed, in 215 and 2030 accepted subcells (`audit.log`). This stress test shares its code with the main run. There has been no independent implementation or human review of these results. The proof uses the original run (`window.log`). Ordinary floating-point reconnaissance was used only to choose intervals.
* **Scope of the power saving.** The simultaneous bounds in Theorem D are essential to the proof. Its constants can deteriorate with the budgets. The diagonal theorem supplies no specified logarithmic or power-law time scale. The lower-density result in shrinking regions gives no positive fraction of all triples in a fixed full angular sector by itself.

### Where the argument stops

Exact rest gives a finite analytic test only along a controlled regular continuation. Infinitely many restricted crossings can produce a sequence of distinct such tests, with sensitivity increasing faster than the accuracy of the perturbed clock. No argument here bounds the itinerary of a true periodic orbit in terms of the integer height. Even a zero-length set of infinite returns would only prove density one. It would not exclude every arithmetic hit, and there is no small parameter for general thick triangles.

### Most promising next step

I would study the **loss of length on return along the actual arriving curve**, keeping track of which binary gaps contain the crossings. Let \(U_j\) be the open set of phases attaining \(j\) regular crossings. Each \(|U_j|\) is in principle computable to any prescribed absolute accuracy. Enumerate rational intervals certifying \(j\) crossings and, separately, intervals certifying strict escape with fewer than \(j\). The two disjoint open sets have total length one by Theorem B. On compact regular pieces simple crossings can be counted using opposite endpoint signs, a velocity bound away from zero around each crossing, and separation from zero elsewhere. The finite enclosures of Section 7.2 therefore make this enumeration terminate at any fixed accuracy. Continuity of measure from above gives \(\lim_j|U_j|\) exactly equal to the unresolved length.

A useful target is a block estimate \(|U_{j+m}|\le(1-\eta)|U_j|+e_j\) for some fixed \(m,\eta>0\) and \(e_j\to0\). It would force the limit to vanish. The first task would be to bound distortion of the crossing phase as a function of arrival on monotonic subintervals, separating long near-parabolic excursions and the small-amplitude oscillations created near the collision saddle. The saddle calculation controls **finite** crossing budgets but provides no uniform loss for these oscillations. A finite list of decreasing survival fractions cannot substitute for the block estimate. This is the main obstacle I would attack before seeking finer integer discrepancy bounds.

