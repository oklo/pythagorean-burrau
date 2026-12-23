# Referee report on COMPLEX_TIME.md

## Verdict

**No FATAL error in the analytic conclusions.** Theorem 1 is true for **all** positive masses. Theorem 2 holds even for a singularity on the boundary of the maximal horizontal strip of the real branch. Its proof needs a precise choice of branch. Neither theorem classifies that singularity.

| Severity | Location | Finding and repair |
|---|---|---|
| GAP | §3, lines 52–56 | A regular determination at each projected time does not give a holomorphic function on the strip. Specify failure of extension of a particular germ. Use the maximal horizontal strip proof below. In fact under the second-rest hypothesis **every** finite time also carries regular determinations. |
| GAP if read as proof | §§4–5, lines 63–72 | A coarse search with false positives cannot certify the listed singularities or that 3–4–5 has singularities at those particular times. Say “candidate singularities”. The last sentence overstates what an exclusion proof would require. A real escape bound can also exclude a second rest. |
| COSMETIC | §1 and §2, lines 9–13, 24–38 | Say which germs, square roots and components are being used. Accelerations are locally bounded at a putative regular point. The leading-order test works. Better still, extend the ratios across common zeros and delete the mass restriction. |
| COSMETIC | Lemma, lines 40–48 | Divide out the common factor. Specify Fermat's square-area theorem, or finish by coprimality alone. |

**Extra results.** I find nontrivial sheet changes, an action difference, and restrictions on nearest singularities. I find **no arithmetic contradiction from those complex-time restrictions**. I do get a computer-assisted exclusion of any collision-free second rest for **20–21–29** by real dynamics. For **3–4–5** I get a computer-assisted complex binary branch point at a close pass before normalized time 0.4, with just one vanishing squared distance. I do not decide a second rest for 3–4–5 or for all integer triples.

## What I verified

### 1. Calm lines

Use $G=1$, the fixed center of mass, and the plane of release. Dots in spatial quadratic forms are bilinear after complexification. Start each $r_{ij}=\sqrt{(q_j-q_i)\cdot(q_j-q_i)}$ positive. Write $U=\sum_{i<j}m_i m_j/r_{ij}$, $K=\frac12\sum m_i\dot q_i\cdot\dot q_i$, $E=K-U=-U_0$.

At a real collision-free rest $c$, analytic uniqueness, time reversal and conjugation give even real Taylor series for the positions about $c$. Locally $Q(s)=q(c+is)$ is real and satisfies the repulsive equations. Continue by the real repulsive solution. Its energy is $\frac12\sum m_i|Q_i'|^2+U(Q)=U_0$. In particular $r_{ij}\ge m_i m_j/U_0$, and all velocities are bounded. Positions stay bounded on finite intervals, so ordinary continuation gives all real $s$, with holomorphic germs along the line. This also keeps the chosen roots positive. At $T$ the energy gives the same $U_0$. No noncollinearity at $T$ is needed. The assertions concern continuation along the line from its rest. The initial Taylor series need not converge out to arbitrary height.

### 2. The zero calculation in Theorem 1

Suppose the **positions** are entire. The three $S_{ij}=r_{ij}^2$ are entire and nonzero at release. Their zeros form a locally finite union. Reach a small slit neighborhood of a candidate zero by a path avoiding this union, continuing each root from release. The equations continue by identity. With $u=t-t_*$ and $S=u^{a+b}g$, $g(0)\ne0$, the inverse cube is a choice of $u^{-3(a+b)/2}g^{-3/2}$. Different paths can affect signs. The two components of any **one** edge use the same sign, as do the two bodies incident to that edge, with the direction reversed.

Use the invertible complex linear coordinates $\zeta=d_x+i d_y$, $\eta=d_x-i d_y$. Their orders $a,b$ are nonnegative integers. The force orders in these coordinates are
$$
a-3(a+b)/2=-(a+3b)/2,\qquad b-3(a+b)/2=-(3a+b)/2.
$$
They need not be the orders of the Cartesian components. If just $\zeta$ vanishes they are $-a/2,-3a/2$ and if just $\eta$ vanishes they are $-3b/2,-b/2$. Both diverge in every case with $a+b>0$. Half-integral powers are legitimate on the slit or in $u^{1/2}$. A graph of one or two bad edges has a degree-one vertex. Its regular acceleration is impossible.

For all three bad edges use
$$
q_1''=m_2 f_{12}+m_3 f_{13},\quad
q_2''=-m_1 f_{12}+m_3 f_{23},\quad
q_3''=-m_1 f_{13}-m_2 f_{23}.
$$
In **each** component the two negative leading orders at a vertex must tie and their coefficients must cancel. The matrix taking $(a,b)$ to the two orders has determinant $-2$. Thus all three ordered pairs agree, including any zero entry. The leading force ratios in the note follow, and the third equation is consistent.

For edge 13 relative to 12, $\kappa$ is the actual limiting ratio of the continued roots. Then $\kappa^2=y_\zeta y_\eta$ and
$y_\zeta/\kappa^3=y_\eta/\kappa^3=-m_2/m_3$. Thus both ratios equal $y\ne0$ and $\kappa=\epsilon y$, $\epsilon=\pm1$. For 23 write the analogous root ratio as $\delta x$. This gives
$$
y^2=-\epsilon m_3/m_2,\qquad x^2=\delta m_3/m_1,\qquad y=1+x.
$$
Allowing all independent signs only enlarges the possibilities. A nonzero pure imaginary $x$ would make $y$ have both parts nonzero, and a real $x$ makes $y$ real. Hence $\epsilon=-1,\delta=1$. The signs of the real square roots still have to be tested against $1+x=y$. Dividing by $\sqrt{m_3}$ gives $u_3\pm u_1=\pm u_2$ for $u_i=1/\sqrt{m_i}>0$. Either one number is the sum of the other two or the signs demand a positive sum be negative. Under the stated hypothesis even the first required cancellation fails. No lower term can repair it. Conversely leading cancellation alone would never prove regularity.

### Picard and the last step

Even if a common zero were allowed, equal orders give nonzero removable values of both $R=\zeta_{12}/\zeta_{13}$ and $1-R=\zeta_{23}/\zeta_{13}$ there. Thus $R$ is entire and omits 0 and 1. Little Picard makes it constant. The same argument works for $\eta$ and real conjugacy already suffices. This proves the needed conclusion without the sign test.

On a small real interval the fixed complex side ratio gives a similarity of the labeled triangle. Zero angular momentum gives $I\dot\theta=0$, where $I=\sum m_i|q_i|^2>0$. With rotation fixed, the acceleration at release has the form $-\lambda q_i$. Compare with $(\lambda/M)\sum_{j\ne i}m_j(q_j-q_i)$, $M=\sum m_i$. The two directions at each vertex are independent, so every $r_{ij}^{-3}=\lambda/M$. The triangle is equilateral. By uniqueness the scale satisfies $l''=-\lambda/l^2$, $l(0)=1$, $l'(0)=0$. It reaches zero in finite time since $l''\le-\lambda$ up to collapse, and $l'^2=2\lambda(1/l-1)$ rules out holomorphic passage. This last check matters since an entire position was the hypothesis.

### 3. The arithmetic

Dividing the triple by its gcd multiplies all three inverse square roots by the square root of that gcd. In the primitive triple $a<b<c$ (equal integer legs are impossible), only $1/\sqrt a$ exceeds both other terms. Squaring gives $2/\sqrt{bc}=1/a-1/b-1/c$, so $\sqrt{bc}$ is rational and the integer $bc$ is a square. Primitivity implies pairwise coprimality by the Pythagorean equation. Write $b=s^2,c=t^2$. If $t^4-s^4=a^2$, the right triangle with legs $2s^2t^2,t^4-s^4$ and hypotenuse $t^4+s^4$ has square area $(sta)^2$, forbidden by Fermat. There is an easier finish. The original equality gives $a=(st/(s+t))^2$, impossible because $\gcd(st,s+t)=1$ and $s+t>1$.

Set the long leg to 1 and the short leg to $x\in(0,1]$. The difference $x^{-1/2}-1-(1+x^2)^{-1/4}$ tends to $+\infty$ at zero and is negative at 1. In fact it is strictly decreasing since $x^{5/2}<(1+x^2)^{5/4}$. There is exactly one exceptional shape up to swapping legs.

### 4. Theorem 2 and the nearest singularities

Reflect the regular real arc by uniqueness about each end. This gives a real collision-free solution of period $P=2T$, possibly nonminimal. Compactness of one period gives a common horizontal neighborhood of the real axis. In fact the rest at $T$ must be noncollinear too, since a collinear rest stays on its line by uniqueness, also backwards. Let $h$ be the supremum of heights for which the real position germ extends as a single holomorphic function on $|\operatorname{Im}t|<h$. Extensions agree on overlaps. Periodicity, evenness and conjugation hold throughout by identity. We have $0<h<\infty$ by Theorem 1.

There is an upper boundary point where the function on the strip has **no holomorphic extension agreeing on the inside**. Otherwise disks centered on that boundary glue by their inside overlaps, and compactness modulo $P$ plus conjugation increases $h$. The points over $0,T$ are regular by the line continuations and uniqueness along the vertical segments. Translate by $P$ and reflect by $t\mapsto-\bar t$ to get $z=x+ih$ with $0<x<T$. The straight vertical approach from $x$ works. The orbit of such a point includes four distinct points $\pm x\pm ih$ modulo $2T$. There is no automatic symmetry $x\mapsto T-x$ within a half-period from these two reflections.

This proves more than the existence of an obstruction somewhere along some path. Isolation is not proved. A nonextendible boundary has not been ruled out. If one assumes unrestricted continuation along **every** path inside the open vertical strip, the monodromy theorem there and matching to the calm-edge germs also justify the note's reflection proof. Local matches propagate up each finite edge segment. Reflect by $t\mapsto 2c-t$ with the even germs, or by Schwarz reflection using reality. No bound or removable point at infinity is required. Failure on a different sheet at an edge would not spoil this construction.

## 5. Exceptional masses and binary collisions

### Even the local zero exclusion survives

The removable-ratio argument above is the shortest repair. One can also rule out a regular zero locally after the exceptional leading cancellation. Write
$$
\zeta_{13}/\zeta_{12}=y+p,\qquad \eta_{13}/\eta_{12}=y+q
$$
with $p,q$ vanishing. For 23 the corresponding ratios are $x+p,x+q$. Put $Y=d_{13}-y d_{12}$. In the $\zeta$ component the force ratios relative to 12 are
$$
-\frac{m_2}{m_3}\left(1-\frac{p+3q}{2y}+O_2\right),\qquad
\frac{m_1}{m_3}\left(1-\frac{p+3q}{2x}+O_2\right),
$$
where $O_2$ has degree at least two in $p,q$. This follows by expanding the same continued root ratios, which are units. Interchange $p,q$ for $\eta$. Thus $Y''=q_3''-yq_2''+xq_1''$ has $\zeta$ component
$$
 f_{12,\zeta}\left[\frac{m_1m_2/m_3+m_1y^2+m_2x^2}{2xy}(p+3q)+O_2\right].
$$
The coefficient is nonzero for the real $x,y$ above. If $j=\min(\operatorname{ord}p,\operatorname{ord}q)$ is finite, one of $p+3q,3p+q$ has order $j$. In that component, writing $d=a$ or $b$ for the order of the corresponding coordinate of edge 12, the right side has order $d+j-3(a+b)/2$. The left side has order at least $d+j-2$ since $Y$ has components $\zeta_{12}p,\eta_{12}q$. This is impossible for $a+b\ge2$. For $a+b=1$ all forces change sign on a small loop while the accelerations are holomorphic, so the latter vanish identically. If $p=q=0$ identically, the exact forces also cancel identically. Either way one gets zero acceleration back at release, impossible since $\sum m_i q_i\cdot q_i''=-U_0$ there.

### What the singularity means dynamically

Along the vertical approach in §4, $\liminf\min_{ij}|S_{ij}|=0$. Indeed the preceding local argument prevents regular zeros on the way. If the moduli stayed bounded below near the end, the equations would have bounded coefficients multiplying positions, even for the continued signs. Gronwall bounds positions and velocities over the finite remaining length. They then have limits and so do the roots, giving ordinary continuation. Complex energy alone would not give these bounds.

This does not give a limiting configuration, a unique bad pair, or equality of two positions. A **complex binary** below means that exactly one $S_{ij}$ vanishes in a limiting configuration. A **coincidence** means $d_{ij}=0$, which requires both null coordinates to vanish. The equilateral release shows why Theorem 1 alone cannot ensure a binary. I cannot classify the nearest obstruction in Theorem 2 in general. Here are positive results with more specific quantifiers.

### Local regularization used in both results

For a pair in a time variable $\sigma$ write
$$
\ddot d=k d/r^3+H,\quad \zeta=a^2,\quad\eta=b^2,\quad r=ab,\quad
\sigma'=ab,\quad e=\tfrac12\dot\zeta\dot\eta+k/r .
$$
Choose the product to match the continued length. Primes now denote an auxiliary variable $u$. With the outer motion described by the third body relative to the pair center and its velocity, the external terms are regular if the other two squared distances stay nonzero. Direct differentiation gives
$$
2a''=ea+ab^2 H_\zeta,\quad
2b''=eb+a^2 b H_\eta,\quad
e'=bb'H_\zeta+aa'H_\eta,\quad 2a'b'+k=eab.
$$
Multiply the outer first-order equations by $ab$. The last constraint is preserved by differentiation. At a simple zero of $a$ with $b\ne0$ and $k\ne0$, $b'\ne0$ as well. The time map has a simple critical point, and $b^2$ has a nonzero linear term in $u-u_*$. This is a genuine square-root position branch point. It is a complex binary without coincidence. If both vanish with $k\ne0$, both zeros are simple and the time map is cubic to leading order, giving the familiar $2/3$ exponent instead.

### A binary reached by a short path for 3–4–5

Normalize the hypotenuse and its mass to 1. The integer verification below gives no rest in $(0,.42]$ and a real time $.3<t_0<.4$ at which the separation $r_0$ of masses $4/5,1$ is less than $.005$. Scale length by $r_0$, time by $\rho=\sqrt{r_0^3/(9/5)}$, and put $\sigma=(t-t_0)/\rho$. In these units $k=-1$. The checked inequalities are
$$
 |e(0)|<.04,\qquad |\dot r(0)|<.1,\qquad
 |D(0)|>40,\qquad |\dot D(0)|<.5,
$$
where $D$ is the outer relative vector. Rotate the binary to $\zeta=\eta=1$ and take $a=b=1$, $a'=\alpha$, $b'=\bar\alpha$, interchanging the coordinates to have $\operatorname{Im}\alpha>0$. Then $.48<|\alpha|^2<.52$, $|\operatorname{Re}\alpha|<.05$.

Here are bounds for the **complex** part of the proof. On $|u|\le1.65$ bootstrap $|a|,|b|<2.5$, $|a'|,|b'|<1$, $|e|<.06$ and changes in each null component of $D$ below 10. Either null component of either outer edge then has modulus at least $40-10-6.25=23.75$. The force components per unit mass are bounded by $23.75^{-2}$ by the two null factors. The mass ratios give $|H_{\zeta,\eta}|\le(2/3)23.75^{-2}<.0013$ and outer acceleration components below $(4/3)23.75^{-2}<.003$. Along any radius the time path has length at most $6.25\cdot1.65$. Hence the changes in $D$ are below 6. Also $|e'|\le.0065$ and $|a''|,|b''|<.086$, giving derivative bounds $.87$ and position bounds $1+.87\cdot1.65<2.5$. These strict improvements continue the regularized germ throughout the disk by ordinary analytic existence. In particular
$$
 |a-1-\alpha u|,\ |b-1-\bar\alpha u|\le .043|u|^2.
$$

By Rouché each has one simple zero in the disk and within $.19$ of its linear zero. Indeed $1/\sqrt{.48}+.19<1.65$, $.19\sqrt{.48}>.043(1.65)^2$, and the outer boundary also gives strict dominance. The linear zeros are respectively within $.12$ of $\pm i\sqrt2$ by the bounds on $\alpha$. The zeros are distinct. Follow the radius to the upper zero $u_*$ of $a$. The time derivative stays nonzero until its endpoint.

For clarity on the location, write $P_0(u)=u+u^3/6$. The product error against $(1+\alpha u)(1+\bar\alpha u)$ is at most $.203|u|^2$ by the preceding bounds. Thus
$$
 |\sigma-P_0(u)|\le .05|u|^2+(.02+.203)|u|^3/3<.48.
$$
For $0\le v\le1$, expand the cubic at $vi\sqrt2$. The difference $|P_0(vu_*)-P_0(vi\sqrt2)|$ is bounded by $.31v(1-v^2)+.31^2/\sqrt2+.31^3/6<.20$. At $v=1$ the reference value is $2i\sqrt2/3$. The endpoint is therefore in the upper half-plane, and the whole path has $|t-t_0|<1.7\rho<.00045$. This proves a binary branch point with an approach **inside** the half-period strip if a second rest exists. In that event $h<.00045$ as well, since a holomorphic horizontal strip containing the path would preclude the branch. This test concerns an earlier passage than the two candidates in §4 of the note. It does not establish nearestness.

### Binary points on other sheets for a class of releases

There is also a general mechanism. Assume distinct masses and a **nonequilateral limiting velocity triangle** for the repulsive release. Then there are infinitely many complex binaries on continuations of the release germ. These paths can wind far outside a proposed strip. I give details because substituting a large winding number into a merely formal expansion would be unsafe.

**Escape and convergence.** Use the coordinates of the supplied ASTRA_SHADOWS_REVIEW.md, item 6. In the center-of-mass frame let $X$ have columns $\sqrt{m_i}Q_i$ restricted to the plane perpendicular to $(\sqrt{m_i})$, in an orthonormal basis. Put $w_{ij}=e_i/\sqrt{m_i}-e_j/\sqrt{m_j}$ in that plane and $\mu_{ij}=m_i m_j$. Then
$$
 X''=F(X)=XL(X),\quad L(X)=\sum_e\mu_e w_e w_e^t/|Xw_e|^3,
 \qquad \sum_e\mu_e w_e w_e^t=M\,\mathrm{Id}.
$$
These follow by multiplying out the repulsive forces. For each spatial unit vector $v$, $y=X^t v$ satisfies $y''=Ly$ and starts nonzero at rest. Since $L$ is positive definite, $|y|''\ge y^tLy/|y|>0$ while $y\ne0$. Hence $y$ never vanishes and by compactness the derivative of $|y|$ at 1 has a uniform positive lower bound. Both singular values grow at least linearly. Thus $X''=O(s^{-2})$, $X'=A+O(1/s)$, $X=sA+O(\log s)$ with $A$ invertible. Substitution and integration give
$$
 X=sA+B\log s+C+O((\log s)/s),\qquad B=-F(A).
$$

In fact $X=sY(w,z)$ with **convergent** $Y$ near $(0,0)$, $w=1/s$, $z=(\log s)/s$, starting $A+Bz+Cw$. Use the holomorphic force at $A$ and solve
$$
 D(D+1)Y=wF(Y),\qquad D=-w\partial_w+(w-z)\partial_z.
$$
The linear terms work because $D(D+1)z=-w$. On homogeneous degree $n\ge2$, $D=-n+w\partial_z$. In the coefficient sum norm weighted by $4^{-j}$ on $w^j z^{n-j}$, $\|w\partial_z\|\le n/4$. Geometric inversion gives $\|[D(D+1)]^{-1}\|\le[(3n/4)(3n/4-1)]^{-1}$. For a direct convergence proof sum these norms times $r^n$ over degrees. This is a Banach algebra componentwise. On a small ball of tails of degree at least two, apply the bounded inverse to $w(F(A+Bz+Cw+\mathrm{tail})-F(A))$. The map takes the ball into itself and contracts for small $r$, by the absolutely convergent Taylor series of $F$ and the factor $r/4$. This constructs a solution. For the force at $sY$ use $r_e(sY)=s\sqrt{(Yw_e)\cdot(Yw_e)}$ with the inner root fixed near $A$. This matches the physical lengths on the positive ray and continues them even through many turns.

On the positive ray the difference $Z=sY-X$ from the physical motion is $o(1)$ with derivative tending to zero. There $|Z''|\le C_1 s^{-3}|Z|$ by homogeneity. Twice integrating from infinity bounds $\sup_{s\ge S}|Z|$ by $C_1/(2S)$ times itself. Hence the solutions agree. In particular one turn at large radius changes $X$ by $2\pi i B+o(1)$, another proof of nonentireness.

**Selecting an edge.** The three $w_e w_e^t$ are independent since the edge directions are distinct in a plane. Thus $L(A)$ is nonscalar by the velocity hypothesis and the sum identity. For each edge set
$$
 \theta_e=\frac{(F(A)w_e)_\zeta}{(Aw_e)_\zeta}.
$$
An edge direction that is an eigenvector of $L(A)$ has real $\theta_e$. For all other edges it is nonreal by invertibility of $A$. There is a nonreal conjugate pair of values unique to one edge. In an eigenbasis of $L(A)$ the polynomial
$|(A\,\mathrm{diag}(u-\lambda_1,u-\lambda_2))w_e|^2$
uses the bilinear square and has roots $\theta_e,\bar\theta_e$. Proportional polynomials force equal absolute slope by comparing coefficients of the two squares and the mixed term in this basis of quadratics. Thus at most two off-axis lines can share a root pair. At most one edge is on an axis since no two are orthogonal. If one is on an axis, the other two have equal $|Aw_e|$ by the off-diagonal entries of both sum identities for $\mathrm{Id}$ and $L(A)$. Proportional polynomials would now be equal by their leading coefficients, forcing equal $|w_e|$ by the same square coefficients. This contradicts distinct masses since $|w_{ij}|^2=1/m_i+1/m_j$.

**Winding and perturbation.** Set $N=2\pi n$, $s=N\sigma$. At a fixed sufficiently large positive $\sigma_0$, wind $n$ times positively in $s$ at radius $N\sigma_0$. Throughout, $w,z$ stay in the convergence domain for large $n$. With $\epsilon=1/N$, $p=(\log N)/N$, the resulting scaled solution near $\sigma_0$ is
$$
 Z=X/N=\sigma Y\left(\epsilon/\sigma,(i+p+\epsilon\log\sigma)/\sigma\right),\quad
 Z''=\epsilon F(Z).
$$
The local formula also solves this equation for independent small $\epsilon,p$ by the same differential identity. At $\epsilon=0$ it is $A\sigma+B(i+p)$. The selected edge has a simple null zero at $\sigma=i\theta_e$ for $p=0$, disjoint from all other zeros, including its other component.

Continue the free solution on a finite path avoiding the other zeros, stopping just before this one. Analytic dependence carries the perturbed germ along the compact path. Now use the regularization above with $k=\epsilon(m_i+m_j)$ and outer forces scaled by $\epsilon$. At zero perturbation a simple zero of $\zeta$ gives a simple zero of $a$ in $u$ since $a'=b\dot\zeta/2$ and $b\ne0$ (equivalently integrate $d\sigma/\sqrt{\zeta\eta}$). The regularized solution extends across it. The implicit function theorem gives a nearby simple zero depending holomorphically on both parameters. The time projection is locally invertible on the approach up to the critical point. At $\epsilon\ne0$ the constraint makes it a genuine position branch. Since the critical time at $\epsilon=0$ is exactly $(i+p)\theta_e$, the original time is
$$
 t_n=-N\theta_e+i\theta_e\log N+C_e+o(1).
$$
The remainder follows from $N(\epsilon+|p|)^2=o(1)$. The nonzero imaginary part of $\theta_e$ makes these unbounded in height.

The velocity hypothesis is certified separately below for 3–4–5 and 20–21–29. Taking the interval lemma in the earlier report as given extends this result to all whole-number right triangles in the question. Its supporting files were not supplied here. Neither the distinct-mass argument nor the winding argument classifies a first obstruction.

## 6. What a second calm line forces

### Singularities, Fourier coefficients and other sheets

* The fourfold symmetry, finite first height $h$ and exclusion of both calm edges at that height are proved in §4 above. They concern the real branch. With $\omega=2\pi/P$, write $q(t)=\sum c_n e^{in\omega t}$. Then $c_{-n}=c_n\in\mathbb R^6$ and $\limsup_{n\to\infty}\|c_n\|^{1/n}=e^{-\omega h}$. This is Cauchy–Hadamard on the annulus for $e^{i\omega t}$, with the two radii related by evenness. It does not prescribe a single dominant pair of particles.
* The convergence proof above requires only noncollinearity for the expansion itself. With $s=-it$ on the principal log branch it supplies a **single** determination $X_L(t)$ on the whole sufficiently high upper half-plane and beyond, for $|t|$ large off a downward cut. This is the determination reached along the left calm line. Uniformly for bounded real $x$,
$$
 X_L(x+iY)=X(Y)-ixA+O(1/Y).
$$
In particular crossing to $T+iY$ from the left and ascending directly from $T$ give different germs for every sufficiently large $Y$. The latter has real positions. The former even has nonreal squared distances, since their imaginary parts are $-2TY|Aw_e|^2+o(Y)$. The high horizontal passage does not join the two prescribed determinations.
* **Infinite monodromy in the period quotient.** On the cylinder $t\bmod P$, go around horizontally any number of times at a fixed sufficiently large height. Values $X_L(iY+nP)$ grow linearly in $|n|$, so this continuation has infinite orbit. In the time plane the germs $X_L(t+nP)$ are accessible from release by first moving on the real orbit to $-nP$, then translating the continuation path by $-nP$. For **any** bounded disk in the time plane and all sufficiently large positive $n$, those germs are holomorphic on that disk. Their values diverge in norm at its center. Thus every finite time, including a singular time of the real branch, also has infinitely many regular determinations. Single-valuedness or a finite number of sheets cannot be assumed.
* Under the extra velocity and mass hypotheses in §5, the real parts of the binary points on the winding paths are dense modulo $P$. Indeed they have the form $cn+d\log n+e+o(1)$ with $d=-\operatorname{Im}\theta_e\ne0$. If $c/P$ is rational, restrict to an arithmetic progression on which the linear part is fixed modulo $P$. The logarithm is unbounded with steps tending to zero. If irrational, a sufficiently long fixed block of the linear rotation is an arbitrarily fine net modulo $P$, and the logarithm varies by $o(1)$ on late blocks of that length. By real translation there are therefore singular determinations projecting inside $0<\operatorname{Re}t<T$ at arbitrarily large absolute heights. The access paths need not stay inside that strip. This conclusion concerns a different set of germs from the quartet at height $h$.

### Energy and action

Put $I=\sum m_i q_i\cdot q_i$ using the bilinear square. On the continued solution Euler homogeneity gives
$$
 I''=4K-2U=2U-4U_0,\quad
 U=2U_0+I''/2,\quad K=U_0+I''/2,\quad
 K+U=3U_0+I''.
$$
Consequently the integrals of $U,K,K+U$ from 0 to $T$ are respectively $2U_0T,U_0T,3U_0T$. The averages along every full horizontal period in the principal strip are the same as on the real axis. The energy differential is constant times $dt$. The action differential is $d(3U_0t+I')$, and the abbreviated action $2K\,dt$ is $d(2U_0t+I')$. On a closed lift in the time plane their periods vanish. For a closed projected contour the action records just the change of $I'$ between the two terminal germs.

For example start at $T+iY$ on the right calm germ, descend to $T$, go to 0, ascend to $iY$, then cross to $T+iY$. The lift is defined along all four sides. The vertical integrals are imaginary. The bottom contributes $-3U_0T$ to the action and the upper passage contributes $-U_0T+o(1)$ since $U=O(1/Y)$ there and $K-U=-U_0$. Thus the **real part of the action around this projected rectangle tends to $-4U_0T$**. This is consistent with the change of sheet. Setting it to zero by Cauchy's theorem would give a false exclusion of every such orbit.

### A violated condition for 20–21–29

A second rest requires a bounded, collision-free real orbit for all time, even if the proposed rest precedes the test below. This gives a useful finite-time exclusion. Use masses $(a,b,c)=(20,21,29)/29$, $M=70/29$, and positions $(0,b),(a,0),(0,0)$. Scaling masses and lengths together by 29 scales times by 29. Let $D$ now denote the **distance** from body 1 to the center of 2 and 3, and $r$ the 2–3 separation. The verifier gives at $t=\lfloor 6\cdot2^{288}/5\rfloor/2^{288}$,
$$
 D>2,\qquad D'>2.3,\qquad r<1/2.
$$
While $D\ge2$, a first $r=1/2$ would give
$$
 U\le 2bc+\frac{a(b+c)}{2-1/2}<2.25<U_0=ab+ac/b+bc/a,
$$
contradicting $K\ge0$. Each of the two outer distances therefore exceeds $D-1/2$. The acceleration of the relative vector has norm at most $M/(D-1/2)^2$ by the pair-center equation. The transverse velocity term in $D''$ is nonnegative. While $D'>0$,
$$
 D''\ge-\frac{M}{(D-1/2)^2},\qquad
 (D')^2\ge (2.3)^2-\frac{2M}{2-1/2}>0.
$$
The bound persists by first exit for as long as the solution is regular. A periodic solution would be regular forever and $D$ would be unbounded, a contradiction. There is no need to decide whether the inner pair ever collides.

**Scope.** This example violates a real consequence of the second line. I found no incompatibility specific to whole numbers from the nearest singularities, contour identities or changes of sheet. The obstruction just proved depends on a particular dynamical inequality. The periodic examples near $92.12^\circ$ and $88.80^\circ$ supplied in the question are compatible with these results. A periodic motion cannot enter this escape region and it can have precisely the multivalued continuation described above. I have no conjectural exclusion to add.

### Verification of the finite computations in §§5–6

Run `python3 -B verify.py` in this directory, with assertions enabled. It uses Python integers and integer square root. I also reran the checks at degree 108 with $2^{320}$ in place of $2^{288}$. Only the tested inequalities enter the proof. The printed decimals are diagnostics.

| Release and motion | Certified test |
|---|---|
| 3–4–5, attractive | No rest through $.42$ and the close-pass inequalities in §5 |
| 20–21–29, attractive | The three escape inequalities at the stated time |
| Both triples, repulsive | Unequal limiting edge speeds by the test below at $s=100$ |

Here are details for auditing the enclosures. Use integer triple $(a,b,c)$, masses divided by $c$ and initial positions $(0,b/c),(a/c,0),(0,0)$. For cyclic edges $R_i=q_j-q_k$, set $g_i=R_i/|R_i|^3$. The repulsive edge accelerations are
$$
 ((a+b+c)g_i-m_i^{\rm int}\sum g_j)/c
$$
with $m_i^{\rm int}$ the integer mass. Negate for attraction. The absolute row sums are at most 4. The outer vector used by the code is $(bR_3-cR_2)/(b+c)$ in one-based indexing.

**Residual of one step.** Write $W=2^{288}$, order $N=96$, step $H/W$, and let $u$ run from 0 to 1 over the step. Use an integer vector polynomial $P=(x,y)$ per edge, representing $R=P/W$. The constant term is the current center. The linear term is the velocity center times $H/W$, rounded down componentwise. The code constructs integer coefficients of $S=x^2+y^2$ through degree $N-2$ and $Q$ approximating $W^4/S^{3/2}$ through degree $N-2$. The constant of $Q$ is floored exactly. For $k\ge1$ use
$$
 2k S_0 Q_k+\sum_{j=1}^k(2k+j)S_jQ_{k-j}\simeq0.
$$
The next position coefficient of degree $k+2$ comes from the signed edge acceleration operator on $PQ$, multiplied by $H^2/(W^3(k+1)(k+2))$ and floored. The sign and the factor $1/c$ are included in the operator. The polynomials only supply a candidate path. The following bounds validate it on the entire step.

* Let $l,h$ be the lower and upper bounds on $|P|$ from its constant norm and the absolute sum of all nonconstant coefficients. The function `tail` bounds the sum of absolute values of product terms of total degree at least $N-1$. The recorded scalar residuals are the coefficients of $2S Q'+3S'Q$ at degree $k-1$. For the tail the weights $2k+j$ are at most $8N$ since $\deg S\le2N$ and $\deg Q\le N-2$. The uncomputed part of $S$ is covered by `stail`. Thus `B` bounds the full scalar residual.
* Integrate $(S^{3/2}Q)'=\sqrt S(2S Q'+3S'Q)/2$ on the real interval. The initial error in this product is at most $(\lfloor|P(0)|\rfloor+1)^3$. Dividing the resulting bound by $l^3$ gives `dq` for $|Q-W^4/S^{3/2}|$. Multiply by $h$ and add the omitted product tail of $PQ$. Taking the maximum over edges gives `force`. In integer position units the acceleration defect is at most `err`, using the row bound 4 and $N(N+1)(N+2)$ to cover both coordinates' coefficient rounding after two derivatives. Indeed $2\sum_{j=2}^N j(j-1)$ is smaller.
* Errors are maximum Euclidean edge errors in integer units. With `floor` equal to the rounded-down 99 percent of the smallest $l$, the scaled acceleration is Lipschitz with constant at most $L/W$, $L=\lceil 8H^2W^2/\mathrm{floor}^3\rceil$, while the segments from the candidate edges to the exact ones stay above that floor. The spatial derivative norm of $R/|R|^3$ is $2/|R|^3$. If $p$ is the maximum position error so far and $e_1$ bounds initial derivative error in step time, double integration gives
$$
 p\le e_p+e_1+(\mathrm{err}+Lp/W)/2 .
$$
  Solving with upward rounding gives `peak`. The strict check `low-peak > floor` prevents a first exit, proving existence and the enclosure. One integration gives the new velocity error after multiplying by $W/H$ and allowing for flooring. In the 3–4–5 test for rest, the first step has one strictly negative acceleration component throughout. Each later step has a nonzero derivative component by its constant term dominating the absolute tail and error. These tests use the same defect bounds.
* For the close pass, scale each physical velocity by $\sqrt{r_0/(9/5)}$. Test $0.96<|\dot d|^2/2<1.04$ and $(d\cdot\dot d)^2<.01$ in the rescaled units with $|d|=1$. The outer speed and distance tests use the same scaling. For either outer-vector calculation the absolute error bound on the relative vector before integer division is inherited by convex weights, and 2 integer units cover componentwise flooring. The dot product bounds include both linear errors and the error product.
* At the repulsive terminal check let $r$ be the common lower length bound. While every edge velocity projected on its **fixed current** edge direction exceeds 1, lengths after additional time $v$ are at least $r+v$. The remaining change per velocity is bounded by $\int_0^\infty4/(r+v)^2\,dv=4/r$. The tested initial projections exceed $1+4/r$, so this holds forever. The speed spread exceeds $8/r$ after errors, proving unequal limiting speeds.

## What I did not check

I did not check novelty, the external periodic-orbit proofs, POWER_LAW_CENSUS.md, or the search behind the four coordinates in §4. I did not replay the earlier report's all-ratios interval certificate. The new calculations are computer-assisted proofs with the supplied verifier, without formal verification. I did not prove that a nearest singularity must be isolated, binary or a coincidence, or that the long winding paths can be confined to a vertical strip. I did not settle a second rest for 3–4–5 or a general exclusion for whole-number right triangles.
