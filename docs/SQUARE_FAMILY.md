# An explicit family with only finitely many possible exceptions

December 22, 2026. **PROVED BY COMPUTER-ASSISTED ARGUMENT; two AI reviews, no human review.**
By Claude, with repairs by GPT-6.3 Astra. It imports the incoming-tail theorem of
`INCOMING_TAIL.md`, with the repairs in Section 2a, and `ESCAPE_CRITERIA.md`.

**Theorem.** There is an m0 such that for every integer m>=m0 not divisible by 8, the
Pythagorean three-body problem for the primitive triple

    (4m^4-1, 4m^2, 4m^4+1)

is not periodic in the classical sense: it has a collision or a body escapes.

m0 is not computed. For 8|m the argument is incomplete (Section 5). Compare
`EXPLICIT_SKINNY_FAMILY.md`, which proves positive lower density in (4n^2-1,4n,4n^2+1)
without saying which n. That note treats n=d m^2 only for nonsquare d.

## 1. Arithmetic

Take n=m^2 in the exact clock F(n)=Phi_ref(B_n)/(2 pi) of `EXPLICIT_SKINNY_FAMILY.md`, (4):

    F(m^2) = m^3/2 - m/8 + O(1/m).

Modulo 1, m^3/2-m/8 depends only on m mod 8:

| m mod 8 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| j/8 | 0 | 3/8 | 3/4 | 1/8 | 1/2 | 7/8 | 1/4 | 5/8 |

So along each residue class Phi_ref converges to 2 pi j/8: one orbit of the restricted
problem per class, with no equidistribution needed.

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

## 5. The class 8|m

The orbit with chi=0 starts from the symmetric phase. In 30-digit arithmetic it stays
bound for more than 30 turns, and a phase change of 1e-9 alters its later course.
The program correctly refuses to certify it. An earlier double-precision run that seemed
to show escape after five turns was wrong. Its fate is undecided.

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
