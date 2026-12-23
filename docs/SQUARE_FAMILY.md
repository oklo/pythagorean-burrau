# Explicit families with only finitely many possible exceptions

December 22, 2026. **PROVED BY COMPUTER-ASSISTED ARGUMENT; no human review.** Three AI
reviews found no fatal error; see Section 6.
By Claude, with repairs by GPT-6.3 Astra. It imports the incoming-tail theorem of
`INCOMING_TAIL.md`, with the repairs in Section 2a, and `ESCAPE_CRITERIA.md`.

**Theorem.** Fix an integer l. For every sufficiently large integer m, put a=2m^2+l. The
Pythagorean three-body problem for the triple

    (a^2-1, 2a, a^2+1)

(halved when a is odd) is not periodic in the classical sense: it has a collision or a body
escapes. For l=0 this is the family (4m^4-1, 4m^2, 4m^4+1), with no congruence condition on m.

**Uniform form.** There are delta>0 and m0 such that the conclusion holds for all m>=m0 and all
integers l with l^2<=delta m. These a number at least a constant times X^(3/4) among a<=X.

The thresholds and delta are not computed. Compare `EXPLICIT_SKINNY_FAMILY.md`, which proves
positive lower density in (4n^2-1,4n,4n^2+1) without saying which n.

## 1. Arithmetic

Halving a triple rescales lengths and masses together and does not affect periodicity. With
n=a/2, possibly a half-integer, the short side over the hypotenuse is B=4n/(4n^2+1), and the
exact clock F(n)=Phi_ref(B)/(2 pi) of `EXPLICIT_SKINNY_FAMILY.md`, (3), holds for all large real n
and expands as

    F(n) = n^(3/2)/2 - n^(1/2)/8 + O(n^(-1/2)).

Put n=m^2+l/2. Expanding,

    F = J/8 + (3l^2-2l-3)/(64m) + O((1+|l|^3)/m^3),   J = 4m^3+(3l-1)m,   |l|<=m.

As m^3-m is even, J = 3(l+1)m mod 8. Call this residue j; it depends only on m mod 8. For fixed l,
F-j/8 -> 0 modulo 1. For l=0:

| m mod 8 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| j mod 8 | 0 | 3 | 6 | 1 | 4 | 7 | 2 | 5 |

So along each residue class Phi_ref converges to 2 pi j/8. The same eight orbits of the
restricted problem serve every l, with no equidistribution needed. All eight escape without
light-body collision (Sections 4 and 5), and Section 2 then gives the theorem.

For the uniform form, escape with H>0 at a finite time is an open condition on the intercept,
since the orbit depends continuously on it (Section 2a). So there is eta>0 such that every
intercept within eta of some 2 pi j/8 gives a regular escaping orbit. Choose delta with
2 pi*3 delta/64<eta/2. If the claim failed for arbitrarily large m, a subsequence of the
failures would have intercepts converging on the circle to a point within eta of some 2 pi j/8.
Section 2 uses only a sequence with B->0 and a convergent intercept, wherever the limit lies, so
it applies to that subsequence and gives a contradiction.

## 2. Transfer

Fix a class whose limiting restricted orbit (incoming parabolic, intercept chi=2 pi j/8)
(i) keeps body 2 at positive distance from both heavy bodies and (ii) at a finite time is
moving outward with outer energy H=w^2/2-2/|z|>0.

By Theorem 1 of `INCOMING_TAIL.md`, for large m the true solution has a collision or its
scaled state on a fixed incoming section converges to the state of that orbit. By (i) the
scaled equations, in the Levi-Civita chart of the heavy pair, extend smoothly to B=0 near
the orbit on any finite time interval, through heavy-pair collisions and any number of
passes of body 2. So convergence persists to any later fixed time. On the restricted
orbit dH/d|z| = (2/z^2)[1-(1+r^2/(4z^2))^(-3/2)] >= 0 while moving outward, so H stays
positive and |z| grows without bound at speed bounded below.

**Lemma (terminal transfer for any such orbit).** For large m the true solution then escapes
or its inner pair collides. *Proof.* `RESTRICTED_PHASE_WINDOWS.md` states this for arcs of one
first-pass window, but its argument uses only facts that hold here. Choose a late time at
which the heavy pair is not at collision and |z| is large. The forcing of the pair is O(B)
over the fixed interval, so its energy is e=-(2+o(1))/B, and the outward scaled speed is
w+o(1). In `ESCAPE_CRITERIA.md` take eta=1/B, so R=2B(1+o(1)) and s0=B(|z|-2+o(1)). The scaled
delta tends to w^2/2-2/(|z|-2), positive for |z| large. The tidal term is O(1), while the
margin -eta-e is (1+o(1))/B. All hypotheses hold for small B. QED

Neither outcome is periodic. Earlier rests, if any, do not matter, because a periodic
solution never escapes.

## 2a. Repairs to the imported incoming-tail theorem

Supplied by Astra's review; steps 1 and 2 were rechecked by hand by Claude.

1. **The intercept determines the orbit.** `INCOMING_TAIL.md` identifies the limit orbit by
   its phase at infinity, but the cited parabolic graph is stated at a fixed section phase.
   Direct proof: put t=-theta, b=(3t)^(2/3), y=b+h, and let r be prescribed by
   Lambda=chi-4t. With f(t,y)=-2y/(y^2+r^2/4)^(3/2), a normalized incoming parabolic orbit
   satisfies h=O(t^(-2/3)), h'->0, equivalently

       h(t) = integral from t to infinity of (u-t)[f(u,b+h)+2/b^2] du.

   In the norm sup t^(2/3)|h|, the inhomogeneous term is bounded since f(u,b)+2/b^2 is
   O(u^(-8/3)). As |df/dy| is (4/9+o(1))u^-2 and the integral of (u-t)u^(-8/3) is
   (9/10)t^(-2/3), the map contracts by a factor tending to 2/5. So the orbit exists, is
   unique and depends continuously on chi, for every chi.
2. **The incoming axis is tilted.** The transverse bounds (4a) of `INCOMING_TAIL.md` hold
   relative to the actual initial ray, which is tilted by arctan(B/(1+A)), about B/2, from the
   fixed axis. Use |arg Z - axis| <= B/2(1+o(1)) + C Y^-2 and let B->0 at each fixed Y first.
   The limit satisfies the bounds as stated, so the uniqueness lemma there applies.
3. **Compactness at pair collisions.** Physical radial speed does not control the
   Levi-Civita state as a function of radius at a collision of the pair. Take limits in
   regularized time instead. The limiting clock is strictly increasing with isolated critical
   points, so inverse clocks converge uniformly and the comparison at fixed physical time follows.

## 3. Starting data

Let y=|z|, v=-dy/dtheta>0, r=(1+cos s)/2, mean anomaly Lambda=s+sin s=chi+4 theta, with
theta+y^(3/2)/3 -> 0 as y -> infinity. Put g=r^2-5/8 (mean zero in theta), and

    G(s) = (3/32) sin s + (3/64) sin 2s - (1/48) sin^3 s,   dG/dtheta = g.

Integrating dH/dy=(2/y^2)[1-(1+r^2/(4y^2))^(-3/2)] from infinity, where H=0, and integrating
the oscillating part by parts twice, gives

    H = -(5/32) y^-3 - (3/4) G v y^-4 + (3/128)(63/64) y^-5 + e_H,
    |e_H| <= 3 y^-6 + 0.4 y^-6.5,
    theta = -y^(3/2)/3 + (5/128) y^(-1/2) + (75/163840 - 945/819200) y^(-5/2) + e_t,
    |e_t| <= 0.18 y^-3.5 + 0.02 y^-4,           for y >= 40.

*Proof of the bounds.* Primes denote d/dtheta. Since dH/dy lies in [0,(3/4)y^-4] and H
vanishes at infinity, -1/(4y^3)<=H<=0, so v^2=4/y+2H<=4/y.

1. G = sin s (1+cos s)[3/32-(1-cos s)/48] vanishes only at s=0,pi. Its theta-antiderivative
   G2 therefore has max minus min equal to the integral of t^2(2.5+t)/192 over 0<=t<=2,
   which is 1/18.
2. The r^2 term of H is -(5/32)y^-3-(3/4)I, where I is the integral of g v y^-4 dtheta.
   One integration by parts gives I=Gvy^-4 minus the integral of G(vy^-4)', and
   (vy^-4)'=18y^-6-E with 0<=E<=2.75y^-8. As y^-6 is monotone on the incoming leg, the second
   mean value theorem bounds the 18y^-6 part by y^-6, times 3/4: at most 0.75 y^-6.
3. The next term is (15/64) times the integral of r^4 y^-6 dy. Its mean gives the y^-5 term.
   Its oscillating part is at most (15/32)(pi/8)y^-6.5, by the same mean value theorem.
   The E part and the cubic Taylor remainder add at most 0.021 y^-6.5 for y>=40.
   Hence |e_H| <= 0.75 y^-6 + 0.21 y^-6.5.
4. Integrating 1/v-sqrt(y)/2, with 1/v expanded in yH/2, gives the displayed theta. The
   explicit oscillating term contributes at most 0.375/18 y^-3.5, e_H contributes
   (0.75/28)y^-3.5+(0.21/32)y^-4, and cross terms at most 0.0008 y^-4.
   Hence |e_t| <= 0.048 y^-3.5 + 0.0074 y^-4.

The program uses the larger constants displayed above, so it is conservative.

## 4. Certificates

`scripts/square_family/eight_phases_mp.cpp` encloses the starting data with these bounds,
integrates with multiprecision CAPD, and accepts only if the enclosure is moving outward
with H>0.01 and |z|>2, after at least one pass, and the squared distance to the heavy bodies was positive on every step.

| j | m mod 8 | passes | turns first | certified H at |z| near 2 | least squared distance |
| --- | --- | --- | --- | --- | --- |
| 1 | 3 | 5 | 4 | [2.018, 2.029] | 0.0568 |
| 2 | 6 | 4 | 3 | [0.15178, 0.15180] | 0.0634 |
| 3 | 1 | 3 | 2 | [73.854, 73.856] | 0.000172 |
| 4 | 4 | 1 | 0 | [6.09040, 6.09041] | 0.0227 |
| 5 | 7 | 1 | 0 | [1.886426, 1.886427] | 0.1188 |
| 6 | 2 | 1 | 0 | [0.860397, 0.860398] | 0.2000 |
| 7 | 5 | 1 | 0 | [0.216023, 0.216024] | 0.2443 |

Independent plausibility check, `full_three_body.c` (ordinary double precision, true masses):

| m | 20 | 21 | 23 | 26 | 44 | 45 | 47 | 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| escape energy | 6.033 | 0.222 | 1.889 | 0.863 | 6.082 | 0.231 | 1.898 | 0.869 |
| restricted limit (at larger z) | 6.114 | 0.234 | 1.902 | 0.871 | 6.114 | 0.234 | 1.902 | 0.871 |

All of these escape on the first pass, as predicted. This does not locate m0. Classes
j=1,2,3 pass several times and are far more sensitive: at m=46 (j=2) the double-precision run
makes an extra turn before escaping, so that class has not reached its limit there.

## 5. The intercept 0

This orbit needs a far more accurate start: it makes 38 turns before escaping. Write
eps=y^(-1/2), v=-dy/dtheta=eps V, Lambda=s+sin s, rho=r^2/4 and Phi=(1+rho eps^4)^(-3/2).
On the incoming orbit d eps/dtheta=(1/2)eps^3 v, so with

    D = 4 d/dLambda + (1/2) eps^4 V d/deps,
    D(eps V) = 2 eps^4 Phi,   D(Theta) = 1,   Theta = -eps^(-3)/3 + T.

Expand V=2+sum V_k eps^k and T=sum_{k>=1} T_k eps^k. At each order this gives
4 dV_k/dLambda=[2Phi-(1/2)V(V+eps V_eps)]_(k-3), and a similar equation for T_k. The zero-mean
condition three orders later fixes the mean of V_k through a factor k+2, and of T_k through a
factor k. As dLambda=(1+cos s)ds, every coefficient is a trigonometric polynomial in s with
rational coefficients. T_0=0 is the statement that the intercept is exact.
`phase0_series.py` computes them in exact arithmetic. T_1=5/128 and the mean of T_5 is
-57/81920, agreeing with Section 3.

**Error bound.** Truncate V at order N and T at N-3. Let delta=v-v_app along the true orbit.
Because eps' uses the true v,

    delta' = -R - (1/2)eps^3 (dv_app/deps) delta,

where R is the residual of v_app. The program checks dv_app/deps>0, so the last term is
damping. Both v and v_app tend to 0 at -infinity, hence |delta| is at most the integral of
|R| over the past. Likewise tau=theta-Theta_app tends to 0 and

    tau' = -R_T - (1/2)eps^3 delta (eps^(-4)+dT_app/deps).

By construction the orders up to N-3 cancel identically, so R and R_T are explicit finite
polynomials plus one Taylor remainder of Phi, bounded by sums of absolute coefficients.
For y>=40, v>=1.99 eps gives dtheta<=(200/199)eps^(-4) d eps, and the integrals are elementary.
`phase0_enclose.py` evaluates them with rationals and directed integer arithmetic. It then
encloses y at a pair apocentre, where s=0 exactly and Theta=pi k/2, by sign tests of the
strictly decreasing function Theta_app(.,0) plus or minus the bound on tau. This needs the true
apocentre to lie in the domain y>=r^2, r=floor(sqrt(YAPPROX-1)), of the bounds. It does: v<=2 eps
gives theta(r^2)>=-r^3/3, and the program checks -r^3/3>pi k/2.

With N=72 near y=160 the box is 9e-56 wide in y and 3e-58 in v. As an unproved check,
the N=72 box near y=400 was integrated to y=159.88. It landed inside the box computed there,
within 1e-5 of its half-width.

**Certificates.** From these boxes the orbit has positive distance from the heavy bodies and
escapes, after 39 crossings and 38 turns:

| Program | start y | N | outward H | min distance squared |
| --- | --- | --- | --- | --- |
| CAPD, `phase0_mp.cpp` | see logs | see logs | 1.2831 at z=-2.068 | at least 0.0142 |
| Python, `independent_verify_phase0.py` | 159.88 | 72 | 1.28256 at z=-2.051 | at least 0.01490 |
| Python, `independent_verify_phase0.py` | 199.95 | 56 | 1.28105 at z=-2.010 | at least 0.01490 |

The energies are rounded and vary with the endpoint. The two programs share the starting boxes
but no integration code. The crossing and turn counts are proved by the Python program; the C++
program only indicates them, and escape does not need them. Settings:

| Log | `phase0_enclose.py` arguments (N, trial y) | integrator settings after the box |
| --- | --- | --- |
| `phase0_capd_1.log` | 72 160 | 260 1e-50 40 5000 |
| `phase0_capd_2.log` | 56 200 | 200 1e-40 32 6000 |
| `phase0_capd_3.log` | 40 160 | 160 1e-32 28 5000 |
| `phase0_python_1.log` | 72 160 | 34 |
| `phase0_python_2.log` | 56 200 | 40 |

Astra wrote `phase0_start_independent.py`, which rederives the series in another basis at order 96.
Its boxes lie strictly inside those above. An earlier statement that
this orbit was undecided came from runs stopped after about 30 turns.

**Finite m.** With `full_three_body_a.c` (ordinary numerics), ten triples with 20<=m<=23 and
l=-3,-2,1,2,3 in the single-pass classes j=4,6,5 all escape on the first pass, with energies
approaching the limits. Intercept 0 has no finite-m check; its threshold is probably enormous.

## 6. Record

- Logs: `data/square_family/`, with checksums. `*_corrected.log` are the runs of record and
  list their settings. The older `phaseN.log` and `*_replay.log` came from a version whose
  energy iteration started from a point; a reviewer caught this and the results did not change.
  `phase1_y100_inconclusive.log` is a run started too close in, whose enclosure grew too wide.
- Review 1 (separate Claude agent, December 22, 2026): no fatal issue. It found the point
  start, the unproved constants of Section 3 and the terminal-transfer wording, all repaired
  above, and reproduced all seven orbits with its own 160-bit integrator. It did not
  re-derive `PREPLUNGE_MATCHING.md` or Theorem 1 of `INCOMING_TAIL.md`.
- Review 2 (GPT-6.3 Astra, xhigh, same day, isolated copy): no fatal error; repairs required.
  It supplied Section 2a, independently proved the bounds of Section 3 with room to spare,
  derived the phase convention from scratch, and wrote its own interval integrator in
  standard-library Python, `scripts/square_family/independent_verify.py`. That program certifies
  all seven escapes without CAPD, including the pass and turn counts, which the C++ program
  only indicates. Claude reran it with the same outcome. Astra did not rebuild the CAPD program.
- Review 3 (GPT-6.3 Astra, xhigh, same day, isolated copy): Section 5, general l and the uniform
  form. No fatal error. One gap in the new argument, the domain check in Section 5, now made by
  the program. It replayed both Python certificates and built its own starting boxes. It did not
  rebuild CAPD, and no threshold was computed.
