# Referee report on Arithmetic Shadows

## Verdict

**Both propositions and the corollary pass. Two sentences fail. The shadow counts neither exclude nor establish a second rest.** Line numbers below refer to the supplied note.

| Severity | Location | Finding and repair |
|---|---|---|
| FATAL to the example | §4, lines 64–66 | At 19 the 3–4–5 triangle has rank **3**, with determinant **1** in the order below. Replace it by 8–15–17. The count 472/496 stands. |
| FATAL to the inference | §5, lines 78–80 | Endpoint equations need not hold along the orbit. Delete the universal assertion. Proposition 2 tests identities on an arc and cannot be applied to an isolated endpoint equation. |
| GAP | §6, lines 87–88 | Infinitely many successful primes for each fixed rational parameter would suffice for the stated argument. Necessity does not follow. Item 6 below gives a different, computer-assisted proof without a degree bound. |
| GAP in exposition | §1, lines 9–14 and §4, lines 49–51, 67–68 | Fix a frame, give the scaling law, and exhibit the nonzero angular functional. The missing checks work, including over the residue field. |
| COSMETIC | §§2, 4, lines 28–34, 57–62, 70–71 | Specify the truncated divided-power algebra, center the distances, and take the Jacobian in the polynomial ring before truncation. State the degree in the **squared** distances. All three include scale. |
| COSMETIC in the reported runs | Source comments and command lines | Correct the stale bounds and control descriptions. Guard arguments as detailed below. There are actual out-of-bounds reads for some unsupported choices of parameters. |

## What I verified

### §1. Coordinates, integrality and normalization

Use units with gravitational constant 1. Take positions $(0,b),(a,0),(0,0)$ in mass order $a,b,c$, at rest. An arbitrary real rotation or translation need not preserve the claimed coefficient ring. With $h_{ij}=1/r_{ij}$ the extra equations are

$$
\dot x_i=v_i,\quad
\dot v_i=\sum_{j\ne i}m_j(x_j-x_i)h_{ij}^3,\quad
\dot h_{ij}=-h_{ij}^3(x_i-x_j)\cdot(v_i-v_j).
$$

The resulting derivation preserves the integer polynomial ring with masses as constants. Evaluation after any number of iterations lands in $\mathbb Z[1/(abc)]$. This concerns derivatives. Ordinary Taylor coefficients can have other primes in their denominators. Time reversal and uniqueness make positions and inverse lengths even.

Since $(c+b)(c-b)=a^2$, both factors are units at a good prime. Put

$$
u=a/(c+b),\qquad \lambda=(c+b)/2,\qquad
(a,b,c)=\lambda(2u,1-u^2,1+u^2).
$$

Thus $\lambda$ is a unit and the omitted residues are exactly $0,\pm1$ and the roots of $u^2=-1$. Conversely any allowed residue has a rational lift in $(0,1)$, for instance by taking a large denominator congruent to 1 and a positive representative as numerator, then clearing denominators in the triple.

Scaling masses and lengths together by $\lambda$ sends $x(t)$ to $\lambda x(t/\lambda)$ and $h(t)$ to $\lambda^{-1}h(t/\lambda)$. Thus $D_n$ scales by $\lambda^{1-n}$ and a squared-length derivative by $\lambda^{2-n}$. At $n=p^j+1$ these factors reduce to $\lambda^{-1}$ and 1 respectively. Ranks, vanishing minors and rational relation degrees are unchanged. The sign of a reduced length matters in the inverse cube. The programs use the reduction of the supplied length, as required. At any one prime the enumeration covers all triples **good at that prime**.

### §§2 and 4. Proof audit

1. **Translation and primitivity (lines 25–27, 57–62).** For the selected pair translate the relation by the actual release values, so it is evaluated on increments. Do the same for the three squared lengths. Translation is invertible, preserves total degree, and the new constant term is zero. Multiply the rational polynomial by $p^{-\min v_p(c_\alpha)}$ over its nonzero coefficients. Its coefficients now belong to $\mathbb Z_{(p)}$ and at least one is a unit. Reduction can drop the degree or increase the order at the origin. The first surviving homogeneous part $F_e$ still satisfies $1\le e\le d$.
2. **Series and ideal (lines 27–29, 57–58).** Write $E_n=t^{[n]}$ and multiply by $E_mE_n=\binom{m+n}{m}E_{m+n}$. This is the algebra of derivative sequences with the Leibniz product. In characteristic zero it embeds by $E_n\mapsto t^n/n!$. A true analytic identity gives a coefficientwise identity here, which reduces modulo $p$ without dividing by factorials in the field. The sequences supported on $n\ge p^s$ form an ideal since indices add. For infinite series take the entire tail, or truncate first. The single generator $E_{p^s}$ would miss $E_{p^{s+1}}$ because the necessary product would have a base-$p$ carry.
3. **Digits (same lines).** With $T_j=E_{p^j}$, $T_0=t$, and $n=\sum_{j<s}n_jp^j$, $0\le n_j<p$,

   $$
   \prod_j T_j^{n_j}=\frac{n!}{\prod_j((p^j)!)^{n_j}}E_n.
   $$

   The integer multiplier has valuation zero by $v_p(n!)=(n-\sum n_j)/(p-1)$. $T_j^p=0$ modulo $p$ by the same calculation with a carry. The digit monomials give a basis, proving the presentation by the separate relations $T_j^p=0$ for $s=2,3$. In particular $t^2=2E_2$ and $tT_j=(p^j+1)E_{p^j+1}=E_{p^j+1}$ modulo $p$ for $j>0$.
4. **Parity and quadratic terms (lines 29–31, 58–60).** Only even $n$ occur, and $n\equiv\sum n_j\bmod 2$. Centered series have total digit degree at least two. In the chosen minor both quadratic parts are nonzero and independent by the coefficients of $t^2/2,tT_1$. For a side $R$ the increment of its squared length is $2R(0)\cdot\Delta R+\Delta R\cdot\Delta R$. The latter term starts in degree at least four. Hence the stated coefficients really are $W_j$, and are even the full squared-length derivatives at those indices modulo $p$.
5. **Lowest form, two variables (lines 31–34).** Degree $2e$ can only come from $F_e$ applied to the quadratic parts. In the ordinary polynomial ring over the algebraic closure, every homogeneous binary form factors into linear factors times a scalar. Independence persists after field extension, so none of the substituted factors is zero. Their product is nonzero in that domain.
6. **Three variables (lines 60–62).** Use the ordinary homogeneous quadratic representatives $Q_i$. Evaluation at $(1,0,0)$ is meaningful there. It would not define evaluation on the truncated algebra. The three Jacobian columns there are exactly $W_0,W_1,W_2$. To justify the characteristic-$p$ step, choose a nonzero relation $H(Q)=0$ of minimal total degree if one exists. The chain rule and invertibility over the rational function field give $(\partial_iH)(Q)=0$ for every $i$. Minimality makes every partial identically zero. Then $H$ is a $p$th power over the perfect base field, and its root gives a smaller relation in a domain. This contradiction proves independence and $F_e(Q)\ne0$.
7. **Survival and quantifiers.** In either proof the homogeneous truncation ideal has zero part in degree $2e<p$. Higher terms cannot cancel that degree. For odd $p$ the asserted total degree cutoff is exactly $\lfloor(p-1)/2\rfloor$. The argument actually controls the first surviving degree. It does not automatically control arbitrary degrees, since even an increment raised to the $p$th power vanishes after reduction. Proposition 1 needs just the relation on the pair exhibiting a nonzero minor. Its corollary guarantees at least one pair without a relation of the specified degree. Proposition 2 concerns one relation among three squared lengths. A degree in lengths, angles, or normalized ratios needs a separate conversion.

Here “parallel” can safely mean rank at most one. In fact $D_2\ne0$ here. In the two relative accelerations against body 3 the cross components are $ab(c^{-3}-a^{-3})$ and $ab(c^{-3}-b^{-3})$. If both vanish, the three inverse cubes coincide and the relative acceleration is $-(a+b+c)c^{-3}$ times the relative configuration. The mass sum is a unit by $(a+b+c)(a+b-c)=2ab$.

### §4. The angular equation

Write $R_{ij}=x_i-x_j$, $M=a+b+c$. The conserved expression
$\sum_{i<j}m_i m_j R_{ij}\wedge\dot R_{ij}$ is $M$ times the angular momentum about the center of mass. Differentiate it $p^j$ times. In characteristic $p$ all interior binomial coefficients vanish, including the vacuous case $p^0=1$. The term containing $\dot R_{ij}(0)$ vanishes. Thus every row in question is killed by the same functional

$$
\ell(U)=\sum_{i<j}m_i m_j R_{ij}(0)\wedge U_{ij}.
$$

For the common quarter-turn $J$, $\ell(JR)=abc^2+acb^2+bca^2=abcM\ne0$. This proves the bound three. In fact the differential of the three squared lengths on four relative coordinates has kernel exactly the rotation line. Take two independent sides as columns of $X$. Zero Gram variation means $UX^{-1}$ is skew-symmetric, and $X$ is invertible since $ab\ne0$. Thus the differential is an isomorphism on $\ker\ell$. The distance and position ranks agree for matching orders. This constrains the indicated derivatives at release. Orientation can still change during the motion.

### §§3–4. Code and replication

For each edge let $S=R\cdot R$, $q=r^{-3}$, with subscripts denoting derivatives. The recurrence is

$$
S_0 q_k=-\frac32\sum_{\ell=0}^{k-1}\binom{k-1}{\ell}S_{\ell+1}q_{k-1-\ell}
-\sum_{\ell=1}^{k-1}\binom{k-1}{\ell}S_\ell q_{k-\ell},\quad q_0=r_0^{-3}.
$$

It follows by differentiating $2Sq'=-3S'q$ another $k-1$ times. Only 2 and $S_0$ need inversion in the recurrence, so it also works across multiples of $p$.

* In `shadow.cpp` lines 18–29 the two sums, signs, edge directions and acceleration at order $k+2$ agree. The Pascal table at line 31 works modulo $p$ for every row, with no factorial inversion. The relative frame in the minors uses body 0 instead of body 2, an invertible change. The added $p^2$ prevents underflow. In the reported range $p\le229$ the modular products and additions are tiny compared with the unsigned 64-bit limit, and $K\le230$.
* In both rank programs lines 13–23, Pascal rows are updated from a copy, the shifted pointer starts at $S_1$, and the second sum starts at 1. The stored edges point from the lower to the higher index and the mass signs in line 22 are correct. Row elimination need not normalize the pivot since it includes its inverse in the multiplier. The largest $k$ is $K-2=p^J-1$, filling positions through $K=p^J+1$. The read indices are $2,p+1,p^2+1$ and, for `rank.cpp`, $p^3+1$. `rank3.cpp` uses only order zero of the edge array and reads the high derivatives from positions, avoiding a possible indexing trap.
* The first product **before** the 64-bit cast in line 10 and in the second sum is at most $66^2$. Unreduced sums are bounded by $4489\cdot66^3=1,290,569,544$ or $12167\cdot22^3=129,554,216$ for the respective runs. All other short products, row updates, indices and counters fit. The comment about $p\le31$ and $2^{15}$ does not justify the $p=67$ run. The actual bounds do.
* Guard missing or malformed arguments, require prime moduli in the rank tools and check $K$ before allocating. For example $J=1$ makes both diagnostic printers read past the rank vector for right triangles. Larger $J$ can also make printed prefixes misleading. Restrict to the tested modes or print ranks dynamically. Check nonzero lengths before inversion in the rank routines if reused. The current admissibility filter supplies this check. The comment on `shadow.cpp` line 2 about derivations on a curve is unnecessary and would need a specified invariant state curve, a regular point and a nonvanishing tangent field to justify specialization. Line 35 is stale. The actual two-body test is radial on the axis, so its rank test is weak.

I compiled the three sources and ran them serially. The new outputs match `shadow230.log` and `rank3_7_67.log` byte for byte. I also ran `check_rational.py`. Its ordinary rational Taylor computation multiplies by factorials before reduction and gives just the claimed repeat among the good cases.

My separate `independent.cpp` stores only even derivatives, uses cyclic edges, computes binomials digitwise by Lucas, solves $S h^2=1$ by correcting the residual with divisor $2r_0$, then cubes $h$. It takes full derivatives of squared lengths, checks the angular equation and the linear-part formula, and tests minors by determinant expansion. `compare.py` compares classes, ranks, controls and totals. In `independent.out` the position ranks run forwards and the distance ranks backwards, with $u=0$ reserved for the equilateral control.

| Test | Cases | Result |
|---|---:|---|
| Position pair of orders, 7–229 | 4,924 | Only $(7,3)$ has rank below two |
| Three distance rows, 7–67 | 496 | 472 rank 3, 23 rank 2, 1 rank 1 |
| Four position rows, 7–23 | 68 | 58 rank 3, 9 rank 2, 1 rank 1 |

The 5–12–13 example has $u=5/25=3\bmod 7$. In the distance scan, **all 12** classes with $a=b$ fail full rank, **none** of the 12 with $a=-b$ fail. The remaining exceptions are

| $p$ | $u$ |
|---:|---|
|19|2, 5, 6, 12|
|37|13, 15|
|47|21, 29|
|53|13, 37|
|59|8, 32|

At 19, $u=3/9=13$ for 3–4–5, or 10 with legs swapped. Neither is on the list. The rows $W_0,W_1,W_2$ in side order $a,b,c$ for 3–4–5 and 8–15–17 ($u=8/32=5$) respectively are

$$
\begin{pmatrix}15&12&11\\10&2&10\\9&16&5\end{pmatrix},
\qquad
\begin{pmatrix}6&6&13\\5&14&6\\14&8&4\end{pmatrix}
\pmod {19}.
$$

The determinants are 1 and 0. In fact 3–4–5 has rank 3 throughout the distance scan. The original parallelism controls passed for 44 equilateral instances at 22 primes and 50,850 radial instances. Equilateral controls require a square root of 3 and the rank programs try one root when available.

### §5. What a stop means

For a regular, collision-free second rest, uniqueness and reversibility reflect the path about both rests, giving a period $2T$ (possibly nonminimal). The energy arithmetic is right, $12/5+20/3+15/4=769/60$. Choose rational $(r_{23},r_{13})$ near $(3,4)$ and solve for $r_{12}$. Positivity and strict triangle inequalities persist by continuity. Rational sides suffice for arithmetic in squared distances. A canonical planar realization may need a square root for its altitude, and the actual inertial orientation need not be rational.

The endpoint inference fails even for reversible polynomial systems. Take $x=\cos t$, $y=\exp(x^2-1)$. These solve $x''=-x$, $y''=[2((x')^2-x^2)+4x^2(x')^2]y$. At 0 and $\pi$ both velocities vanish and $y(\pi)=y(0)=1$. Yet the positions have no polynomial relation. An identity in $x$ would extend to all real $x$, where the highest exponential power dominates as $x\to+\infty$. Even the Newtonian energy equation specialized to zero velocity is an endpoint equation in positions that generally fails between rests.

**There is no test here that decides the existence of a second rest.** The modular results constrain algebraic descriptions of an entire arc. Rationality of a stopping triangle has not been established.

## Item 6. Removing the degree bound and reducing a rest

### A degree-free result

**Claim, with a computer-assisted proof below.** For every positive whole-number right triangle with the specified masses, the three squared distances are algebraically independent as functions, even over $\mathbb C$. Also, any two independent linear coordinate functionals on the four-dimensional space of relative configurations give algebraically independent functions. This answers both degree questions for a fixed triple and uniformly for all such triples. The one computer-assisted lemma concerns a real repulsive problem. No distribution hypothesis on primes is used.

The idea is to continue the germ into imaginary time. At infinity in that direction, the leading terms in the position are linear in time and logarithmic in time. Keeping the highest powers of the logarithm at **all** orders gives a curve of leading shapes and an explicitly computable first correction. That correction has logarithmic branching transverse to the cone of leading shapes. An algebraic surface containing the motion would force the transverse correction to be algebraic.

#### 1. Repulsion and escape

Write the attractive solution at time $is$ for small real $s$. Its even germ is real and solves the repulsive equations with the same release data. Any polynomial identity on the original arc holds on this germ and then along the whole real repulsive solution by real analyticity. Squared lengths continue by the bilinear dot product. The repulsive energy is kinetic energy **plus** $\sum_{i<j}m_i m_j/r_{ij}$, so velocities are bounded, collisions are impossible and this solution is global.

Work in the center-of-mass frame. Let $H=(\sqrt{m_1},\sqrt{m_2},\sqrt{m_3})^\perp\subset\mathbb R^3$. Restrict the matrix with columns $\sqrt{m_i}x_i$ to $H$ in an orthonormal basis and call this $2\times2$ matrix $X$. For each edge $e=ij$ set $w_e=e_i/\sqrt{m_i}-e_j/\sqrt{m_j}$, $\mu_e=m_i m_j$. Then $Xw_e=x_i-x_j$ and direct multiplication gives

$$
X''=F(X)=X L(X),\qquad
L(X)=\sum_e\frac{\mu_e w_e w_e^t}{|Xw_e|^3},\qquad
\sum_e\mu_e w_e w_e^t=M I_H .
$$

Here $t$ as a superscript denotes transpose. The three edge directions are distinct, with no two orthogonal. The three matrices $w_e w_e^t$ form a basis of symmetric matrices, as is seen by using two of the $w_e$ as a basis and the third as their signed sum. In particular the three entries of $X^tX$ are invertible linear combinations of the squared lengths.

For every spatial unit vector $v$, $y=X^t v$ satisfies $y''=L(X)y$. It starts nonzero with zero derivative. While $y\ne0$,

$$
(|y|)''=\frac{|y'|^2-((|y|)')^2+y^tL(X)y}{|y|}>0.
$$

Thus it never vanishes. By compactness the positive derivative of $|y|$ at $s=1$ has a positive lower bound uniform in $v$. Both singular values of $X$ grow at least linearly for large $s$. Hence $X''=O(s^{-2})$, $X'\to A$, $X=sA+O(\log s)$ and $A$ is invertible. The velocity triangle has edge lengths $|Aw_e|$. **Lemma 5 below proves that they are not all equal.** It follows that $L(A)$ has distinct positive eigenvalues $\lambda_1,\lambda_2$ by the basis and sum identities above. From now on use its orthonormal eigenbasis in $H$.

#### 2. Two formal variables from one asymptotic expansion

Put $B=-F(A)$, $w=1/s$, $z=(\log s)/s$ and $Y=X/s$. Homogeneity and the preceding estimate give $X''=s^{-2}F(A)+O(s^{-3}\log s)$. Integrating twice yields
$X=sA+B\log s+C+O(s^{-1}\log s)$ for a constant matrix $C$.

We can work to all orders formally. More precisely, $Y$ has an expansion in $s^{-n}P_n(\log s)$ with $\deg P_n\le n$, and the sharper bound $\deg P_n\le n-1$ for every $n\ge2$. To see this, expand $F(Y)$ at $A$ in $X''=s^{-2}F(Y)$. A term of order $s^{-k}$ in $F(Y)$ has log degree at most $k$. For $k\ge1$, integrating $s^{-k-2}$ times such a polynomial twice gives $s^{-k}$ times a polynomial of at most that degree in $X$, without resonance. The two integration constants are already fixed by $A,C$. Inductively, a remainder $O(s^{-n-1}(1+\log s)^{n+1})$ in $Y$ gives that order in $F(Y)$ and after the two integrations and division by $s$ an error $O(s^{-n-2}(1+\log s)^{n+1})$. This proves the expansion successively. No convergence of the entire expansion is needed.

Replace $s^{-n}(\log s)^k$ by $w^{n-k}z^k$. This respects multiplication. A zero function has zero formal series by uniqueness of the first nonzero log polynomial at each order. In particular any actual polynomial relation gives a formal identity in independent indeterminates $w,z$ after clearing powers of $w$. Write

$$
Y=Y_0(z)+wG(z)+O(w^2),\qquad
Y_0=A+Bz=A\,\mathrm{diag}(1-\lambda_1z,1-\lambda_2z).
$$

Here $O(w^2)$ means formal divisibility. With $D=s\,d/ds=-w\partial_w+(w-z)\partial_z$ the equation is $D(D+1)Y=wF(Y)$. One can equally compare coefficients in the integrated expansion just constructed. The coefficient of $w$ gives

$$
(z^2G')'=F(Y_0(z))-F(A),\qquad
G(z)=C+\int_0^z(1/u-1/z)\,[F(Y_0(u))-F(A)]\,du .
$$

Indeed $D(D+1)(Bz)=-wB$. The integral represents a convergent germ at zero. Only this one correction will require analytic continuation.

#### 3. A branch that cannot cancel

For each edge $e$, put $q_e(z)=(Y_0(z)w_e)^t(Y_0(z)w_e)$ and $F_e(A)=A\mu_e w_e w_e^t/|Aw_e|^3$. Complex continuation uses $q_e^{3/2}$ with its positive initial choice. There exists an edge with both eigencomponents nonzero and with a simple nonreal root of $q_e$ shared by no other edge.

Here is the check. An edge on an eigenaxis has a double real root. Every other edge has a positive quadratic on the real line with two simple nonreal roots, because $A$ is invertible and the two diagonal factors have different zeros. Two such quadratics sharing a root must be proportional. Writing $w_e=(h,k)$, the coefficients of $(1-\lambda_1z)^2$ and $(1-\lambda_2z)^2$ in the basis of the two squares and their mixed product are $|Ae_1|^2 h^2,|Ae_2|^2 k^2$ (now $e_i$ denote eigenbasis vectors). Thus proportionality fixes $|h/k|$, allowing at most two directions. If all three are off-axis, at least one has a unique root pair.

At most one edge can lie on an axis. If it does, the other two have equal $|Aw_e|$ because the off-diagonal entries cancel both in $\sum\mu_e w_e w_e^t$ and in $L(A)$, and their individual off-diagonal entries are nonzero. Proportional quadratics for those two would then be equal by their values at zero. Comparing the two square coefficients forces their $|w_e|$ to be equal too. But $|w_{ij}|^2=1/m_i+1/m_j$, so two masses would coincide. Whole-number right triangles have distinct sides, excluding this case.

Select the edge just proved to exist. Continue around one of its roots and back near zero, avoiding every other root and zero. Just that edge's contribution to $F(Y_0)$ changes sign. On this sheet the integrand numerator $F(Y_0(u))-F(A)$ has constant term $-2F_e(A)$ at zero. Consequently the continued $G$ has the form

$$
G_{\rm cont}(z)=-2F_e(A)\log z+\text{a single-valued meromorphic germ at zero}.
$$

The $1/u$ integral supplies the logarithm. The other primitive is holomorphic near zero up to a constant and then divided by $z$. Repeated loops about zero now give infinitely many values of any projection retaining this logarithm. Algebraic functions over $\mathbb C(z)$ have only finitely many values at an ordinary base point.

#### 4. Contradiction for a polynomial in the squared lengths

Set $S=Y^tY=S_0+wS_1+\cdots$, with $S_0=Y_0^tY_0$ and $S_1=Y_0^tG+G^tY_0$. Write $A^t A=\left(\begin{smallmatrix}\alpha&\beta\\\beta&\gamma\end{smallmatrix}\right)$. The Zariski closure of the scalar multiples of $S_0(z)$ has irreducible equation

$$
R(S)=
\begin{cases}
S_{12},&\beta=0,\\
S_{12}^2-\dfrac{\beta^2}{\alpha\gamma}S_{11}S_{22},&\beta\ne0 .
\end{cases}
$$

Specifically, a homogeneous polynomial vanishes on $S_0(z)$ exactly when divisible by $R$. Indeed the two diagonal factors in $Y_0$ are independent linear forms after homogenizing $z$, so their ratio ranges over a dense set. The resulting projective image is a line or the full conic parametrized by $[\alpha x^2:\beta xy:\gamma y^2]$. Equivalently reduce powers of $S_{12}$ using $R$ and separate the even and odd exponents of $x,y$.

The scalar $N(z)=dR_{S_0(z)}[S_1(z)]$ is transcendental over $\mathbb C(z)$. To see that the logarithm survives, test the variation $\delta Y=F_e(A)=A U$ at $z=0$. The symmetric matrix $U=\mu_e w_e w_e^t/|Aw_e|^3$ has $U_{12}\ne0$. The variation of $R$ is $(\alpha+\gamma)U_{12}$ for $\beta=0$, and
$2\beta(\alpha+\gamma)(1-\beta^2/(\alpha\gamma))U_{12}$ otherwise. Both are nonzero. Thus the log coefficient on the continued sheet is nonzero at zero, which proves the assertion by Step 3.

Suppose a polynomial $P(X^tX)=0$ has nonzero homogeneous parts $P_k$ and degree $d$. Since $X^tX=w^{-2}S$, we have $\sum_k w^{2(d-k)}P_k(S)=0$. Factor $P_k=R^{m_k}H_k$ maximally. Each $H_k(S_0)$ is a nonzero polynomial in $z$. At the least weight $b=\min_k(2(d-k)+m_k)$ the coefficient is

$$
\sum_{2(d-k)+m_k=b} H_k(S_0(z))\,N(z)^{m_k}=0.
$$

Distinct tied indices have distinct exponents $m_k$. This is a nontrivial algebraic equation for $N$, impossible. The multiplicities in this step matter even if the putative surface is singular along the entire leading curve.

**Pairs of coordinates.** For completeness, project $X$ by two independent linear forms. If their restrictions to $\mathrm{span}(A,B)$ have rank two, the top binary form of a relation would vanish on the projected $A+Bz$ with varying projective ratio, impossible. To handle the other ranks put $Z=A^{-1}G$. Forms annihilating $A,B$ see just the two off-diagonal entries of $Z$ at order $w^0$ in $X$. Their sum retains the logarithm of Step 3. Their difference $K=Z_{12}-Z_{21}$ is nonconstant, since

$$
(z^2 K')'=(\lambda_2-\lambda_1)z\,L(Y_0(z))_{12}
$$

and the last entry cannot vanish identically by the unique edge branch. It is also useful that $K$ has **no** logarithm on the sheet of Step 3 near zero, since $A^{-1}F_e(A)$ is symmetric. Thus every nonzero combination of the two off-diagonal entries is nonconstant. At rank one change the two outputs to one with nonzero $w^{-1}$ coefficient and one with nonconstant leading term of order $w^0$. The highest power of the first in a relation would force a nonzero constant-coefficient polynomial in the second leading term to vanish. At rank zero take sum and difference as outputs. Their leading terms cannot satisfy a polynomial relation either. After continuation, loops near zero hold the nonconstant $K$ fixed and give infinitely many values of the sum. Every coefficient polynomial in $K$ would have to vanish identically. This proves the pair claim.

#### 5. Lemma on the final velocities, including the interval certificate

**Lemma.** The repulsive velocity triangle of a right release in this problem is never equilateral.

Normalize the short leg to 1 and the mass opposite the long leg to 1. The masses and positions become

$$
(a,1,c),\quad c=\sqrt{1+a^2},\quad 0<a\le1,\qquad
(0,1/a),\ (1,0),\ (0,0).
$$

Here $a$ is the ratio of short to long leg. Independent positive length and mass scalings $l,m$ just rescale time by $\sqrt{l^3/m}$ and all velocities by the same factor $\sqrt{m/l}$.

**Small ratios, $a\le 1/1024$.** Put $H=1/a$ and call the first body light and the others heavy. Energy is $c+a^2(c+1/c)<1.001$, so each heavy speed is below 1.42. Bootstrap the light speed below 0.1, and from time 1 on bootstrap the heavy horizontal velocities outwards (body 2 right, body 3 left) above 0.4.

Up to time $H/4$ both distances to the light body are at least $H-1.52s\ge H/2$. During the first unit of time the light body's acceleration contribution on either heavy body is at most $4a^3<\epsilon=10^{-8}$. Write $(D,E)=x_2-x_3$. On $[0,1]$, $D\ge1$. Indeed while $D\ge1$ its acceleration is at least $2/(1+2.84)^3-2\epsilon>0$, by the speed bound. Also $D''\le2.01$ and $|E''|\le2.01|E|+2\epsilon$. Thus $D\le1+1.01s^2$ and $|E|<10^{-6}$ by comparison with $2\epsilon(\cosh(\sqrt{2.01}s)-1)/2.01$ from zero data. Each outward horizontal acceleration is at least
$(1-10^{-9})(1+1.01s^2)^{-2}-\epsilon$.
Using the right endpoint of each half of $[0,1]$ gives outward speeds above 0.43 at time 1.

For $s\ge H/4$ each horizontal gap from the light body has magnitude at least $0.4(s-1)-0.1s\ge0.29s$. Here the heavy horizontal displacements up to time 1 were outward as just shown. Thus up to any possible first failure the integral of each inverse squared distance to the light body is bounded by

$$
\frac{H}{4}\frac4{H^2}+\int_{H/4}^\infty\frac{ds}{(0.29s)^2}<49/H .
$$

The light speed stays below $2.01\cdot49/H<0.1$, and after time 1 either outward heavy speed can lose at most $49a/H$ because mutual repulsion pushes outwards. This closes both strict bounds by continuity, including a possible early failure before time 1. In velocity space the heavy endpoints are separated by at least 0.8. Their midpoint has norm below 0.001 by zero total momentum and $c-1\le a^2/2$. The light velocity is within 0.101 of that midpoint, far short of the required equilateral altitude.

**Remaining compact interval, $1/1024\le a\le1$.** The integer-only verifier `verify_escape.py` and the partition `escape.boxes` suffice for this part of the proof. I used `escape.cpp` to find the partition. It covers closed intervals of parameters, with no interpolation between samples. The following details specify what its successful exit certifies.

* Use cyclic edges $R_i=x_{i+1}-x_{i+2}$ and $g_i=R_i/|R_i|^3$. Direct subtraction gives $R_i''=(m_j+m_k)g_i-m_i(g_j+g_k)$ for cyclic $i,j,k$. While all lengths exceed $r$, every edge acceleration has norm at most $5/r^2$ since $M+\max m_i<5$.
* For a positive step $h$, `step` takes $r$ half the current common lower length bound, $D=5/r^2$. Enclose the positions during the step in $R+[0,h]V+[-Dh^2/2,Dh^2/2]^2$ and velocities in $V+[-Dh,Dh]^2$. It demands that the entire position boxes have length above $r$. A first exit would contradict this enclosure, so the boxes hold for the whole step.
* `expand` uses ordinary Taylor coefficients in time scaled by $h$. For $S=R\cdot R$, $q=S^{-3/2}$, the coefficient for $k>0$ is $q_k=-\sum_{i=1}^k(2k+i)S_i q_{k-i}/(2k S_0)$. The edge acceleration coefficient at $k$ is multiplied by $h^2/((k+1)(k+2))$. The step takes terms up to $N-1$ of position at the start, enclosing term $N$ using the entire box. For velocity take coefficients $jR_j/h$ with $j=1,\ldots,N-1$ at the start and $NR_N/h$ from the box. These are the componentwise Taylor remainders for position and velocity. Adaptive subdivision of the parameter interval retries inconclusive enclosures.
* At the final test let $r$ now be the current minimum lower length bound, $b$ the lower bound on the three radial speeds. Require $b-10/r>1/2$. As long as each velocity projected onto its **fixed current** edge direction stays above $1/2$, lengths after a further time $v$ exceed $r+v/2$ (with weak inequality at $v=0$). The total remaining change of each edge velocity is at most $\int_0^\infty 5/(r+v/2)^2\,dv=10/r$. This proves the projection bound forever by first exit. The program requires a pair of current speed intervals separated by more than $20/r$, proving unequal limiting speeds.
* The C++ search assumes IEEE binary64 basic operations and square root rounded to nearest, gradual underflow, no reassociation and no fused contraction. Each interval operation expands the extreme rounded results outward by a representable step. Products use all four endpoints. Lower endpoints of divisors and radicands must be positive. The floating time accumulator only chooses step sizes and when to try the terminal test. Each chosen step is itself treated as exact. Bisection uses the same midpoint for both closed children.

For the ten consecutive dyadic intervals $[2^j,2^{j+1}]$, $j=-10,\ldots,-1$, order 12 succeeded with **1, 1, 1, 1, 1, 1, 2, 4, 16, 139** accepted boxes, 167 total, maximum subdivision depth 9 and maximum 225 steps. See `escape.out`. Order 14 also succeeded, with the same counts and maximum 222 steps.
**Exact verification.** I separately replayed the proof with `verify_escape.py`. It reads only the partition, and checks that its positive-width intervals join exactly from $2^{32}$ to $2^{42}$ in units of $2^{-42}$. It recomputes the enclosures from the initial conditions using Python integers and order 12. With $U=2^{144}$ it represents $[l/U,r/U]$ by the pair $(l,r)$. Addition and subtraction are exact. Products take the minimum and maximum integer endpoint products and divide by $U$ with floor and ceiling respectively. Reciprocals use $U^2/r,U^2/l$ with directed rounding. For a positive radicand use $\lfloor\sqrt{lU}\rfloor$ and $1+\lfloor\sqrt{rU-1}\rfloor$. All step sizes are positive integer multiples of $1/U$. These integer bounds and the first-exit and Taylor arguments above suffice independently of the C++ floating-point search. The verifier passed all 167 boxes in 17,967 steps with maximum 225 per box (see `verify_escape.out`). This completes the lemma and the computer-assisted proof.

### What reduction of an unknown-time rest can mean

**A rigorous necessary condition.** There is a way to reduce a second point without reducing its time. Use the polynomial state from §1 in relative coordinates and velocities, retaining the three inverse distances. Write $P$ for the rational release and $\delta$ for its derivation. Form the characteristic-zero ideal

$$
I=\{f\in\mathbb Q[\text{state}]\mid (\delta^n f)(P)=0\ \text{for every }n\ge0\}.
$$

This is the kernel of the Taylor homomorphism, hence the ideal of the orbit's Zariski closure. Take a finite generating set, clearing denominators. If a second regular rest exists, the equations of $I$ together with zero velocity have a point **distinct from $P$**. Indeed take the first positive rest. Rests are isolated since the solution is nonconstant and analytic. If the state there equaled $P$, periodicity and evenness would give a rest already at half that time. The relative state determines the full state in the fixed center-of-mass frame.

Encode distinctness by $\sum_i z_i(X_i-P_i)=1$ with auxiliary variables and state coordinates $X_i$. This finite rational polynomial system has a real point under the hypothesis. The Nullstellensatz then gives a point over $\overline{\mathbb Q}$, defined over one number field. It can be reduced away from finitely many primes (clear all denominators including those of the witness). Therefore **at every sufficiently large prime** the reduced system has a distinct rest over a finite extension of $\mathbb F_p$ of bounded degree, and **at infinitely many primes** over $\mathbb F_p$ itself. For the latter, express the coordinates as polynomials in one integral primitive element with rational coefficients. Its monic minimal polynomial has a root modulo infinitely many primes. Indeed for a nonconstant integer polynomial $f$ with $f(n)=b\ne0$ and any finite list of primes with product $L$, $f(n+bLk)/b$ is an integer congruent to 1 modulo $L$ and eventually has absolute value greater than 1. The rational point case is immediate.

This condition transfers equations true on the whole orbit and adds the endpoint condition **afterwards**. It does not force a second point to lie on a finite-field trajectory. Computing the Taylor kernel afresh in characteristic $p$ would be wrong here. It already contains $(X_i-P_i)^p$ for every coordinate and hence has only the release as a geometric point. There is no unital reduction map from $\mathbb R$ to a field of characteristic $p$, and substituting a nonzero scalar time in the truncated divided-power algebra cannot work either, since $t^p=0$.

**Practical limitation and speculation.** Energy and angular momentum alone leave many such points. Even $x''=x$ released at $(1,0)$ has the other algebraic rest $(-1,0)$ on its orbit closure $x^2-v^2=1$ and never reaches it in real time. A possible approach would be to seek extra phase-space equations and prove that the rest locus of that closure is just the release. I have no evidence that it is so here. The argument supplies a necessary condition, with no obstruction yet for this problem. It gives no general impossibility theorem for arithmetic methods.

### Reproduction in this directory

Run serially with assertions enabled. Only the optional partition search needs C++20. The interval proof can be checked on its own by running `python3 verify_escape.py` with the supplied `escape.boxes`. The supplied sources and supplied logs are unchanged.

```sh
export TMPDIR="$PWD" CLANG_MODULE_CACHE_PATH="$PWD/.refcache" PYTHONDONTWRITEBYTECODE=1
for name in shadow rank rank3 independent
do
    c++ -O3 -std=c++17 "$name.cpp" -o "ref_$name" || exit 1
done
./ref_shadow 229 > ref_shadow.out
for p in 7 11 13 17 19 23 29 31 37 41 43 47 53 59 61 67
do
    ./ref_rank3 "$p"
done > ref_rank3.out
for p in 7 11 13 17 19 23
do
    ./ref_rank "$p"
done > ref_rank.out
./ref_independent > independent.out
python3 compare.py
python3 check_rational.py
c++ -std=c++20 -O3 -ffp-contract=off escape.cpp -o ref_escape
./ref_escape > escape.out 2> escape.boxes
python3 verify_escape.py > verify_escape.out
cat verify_escape.out
c++ -std=c++20 -O2 -DTAYLOR_ORDER=14 -ffp-contract=off -fno-fast-math escape.cpp -o ref_escape14
./ref_escape14 2> escape14.boxes
diff escape.boxes escape14.boxes
```

## What I did not check

I did not check novelty, prime distributions beyond the reported ranges, or algebraic independence of **all four** relative coordinates jointly. The independent comparison covers ranks and exceptions. I did not compare every internal derivative in the supplied executables. I reran the original radial controls without separately reimplementing that loop. The new proof includes an integer interval computation. Neither the proof nor the verifier has been formally verified or independently refereed. I did not determine the full phase-space ideal, prove that the real motion is collision-free for all time, or decide whether another rest occurs.
