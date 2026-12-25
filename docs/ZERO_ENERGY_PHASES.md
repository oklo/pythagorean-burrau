# Measure zero and the Keplerian clock

December 25, 2026. By Claude, from Greg Laughlin's suggestion that the measure-zero idea be revisited
through perturbed Kepler clocks. Reviewed by GPT-6.3 Astra in separate sessions; **no human review.** The first draft's proof of
Theorem 3 was rejected in that review. The proofs below are the repaired ones, condensed; full details are in the reports:

* `data/zero_energy_phases/astra_referee_report.md` (R1): review of the first draft, with the repairs used here.
* `data/zero_energy_phases/astra_escape_intervals.md` (P): stronger theorems, summarized in Section 5.
* `data/zero_energy_phases/astra_second_referee.md` (R2): separate review of P. No fatal finding; small corrections.

Theorems 3 and 4 are computer-assisted. Section 6 is ORDINARY NUMERICAL EVIDENCE.

`FAILED_ROUTES.md` rejects "the rationals have measure zero, so none is periodic". That remains right. What
follows is different: equidistribution turns measure zero in a *phase* into density zero among *integers*.

## 1. Setting

For (4n^2-1, 4n, 4n^2+1), `EXPLICIT_SKINNY_FAMILY.md` gives the clock F(n)=n^(3/2)/2-n^(1/2)/8+..., equidistributed
mod 1, and `INCOMING_TAIL.md` gives convergence, as n grows, to the restricted orbit with intercept chi=2 pi F(n).
The limit is the Sitnikov problem with eccentricity 1,

    z'' = -2z/(z^2+r^2/4)^(3/2),   r=(1+cos s)/2,   s+sin s = chi+4 theta,

entered on a parabolic orbit (outer energy H=z'^2/2-2/|z| tending to 0 as theta -> -infinity). While the light body
moves outward H does not decrease, so H>0 outward means escape. Let E be the set of chi on the circle whose orbit has
no triple collision and reaches H>0 outward. E is open.

Lift chi to a real intercept time a=chi/4 with the pair's schedule fixed: absolute time t=a+theta, apocentres at t=k pi/2, collisions
of the pair halfway between. A larger a means a later light body. Working on the line rather than the circle matters in Section 4.

## 2. Conditional density one

**Theorem 1.** If the complement of E has measure zero, the set of n for which the triple is periodic has density zero.

*Proof.* Given eps, take a finite union K of closed arcs in E with measure at least 2 pi(1-eps). The transfer lemma of
`SQUARE_FAMILY.md`, Section 2, is uniform on K by compactness: otherwise a sequence of failures would have intercepts
converging in K. So every large n with chi in K gives collision or escape. By equidistribution these n have density at
least 1-eps. QED

The hypothesis is unproved. See the zero-energy question below.

## 3. What the finite-area argument gives

**Theorem 2.** For almost every (h,chi) with incoming energy h>0, the restricted orbit escapes with positive final speed.

*Proof.* Use the section z=0 with coordinates v=|z'| and time modulo the pair's period, identifying the two directions by reflection. The flow
is divergence free, so the return map f preserves v dv dtheta, and it is one-to-one where defined. The map from (a,h) to the *first* crossing
carries da dh to the same area.

(a) *The set D of points that return has finite area.* At a crossing with separation r0>0 we have |(r^(3/2))'|<=3, so r>=r0/2 for a time
r0^(3/2)/8, and |z''|<=32/r0^2 there. If v=C r0^(-1/2) with C>=8, the speed stays above (C-4)r0^(-1/2), |z| reaches (C-4)r0/8, and H>0 outward: escape.
So v^2<=64/r0 on D, and its area is at most 32 times the integral of dtheta/r over a period, which is finite since dtheta=(r/2)ds.

(b) Let C0 be the points with *no preceding crossing* whose every forward return is defined. If f^i(C0) met f^j(C0) with i>j, cancelling j steps
would give a point of C0 with a predecessor. So the f^n(C0) are disjoint, of equal area, inside D, and the area is zero. First arrivals from
infinity have no preceding crossing.

(c) *Exceptions.* Triple collisions at a given pair collision form an analytic curve in (a,h), by the stable manifold of the Lagrange point, including
those that happen before any crossing. Exactly parabolic futures lie on countably many analytic curves likewise. These have zero area. Any other orbit
that stops crossing moves outward for good and escapes with positive speed. QED

This is the classical capture argument (Chazy, Littlewood, Alekseev). **It does not cover our case**, which is the
single curve h=0. A set of zero area may contain a set of positive length on one curve. The open question is:

> **Zero-energy question.** Does almost every chi escape when h=0 exactly?

## 4. An unconditional result for bounded times

**Theorem 3.** Fix Theta. The set of n for which the triple has a period whose first half ends within scaled time Theta after
the reference arrival has density zero.

So for each fixed K, density one of the family has no half-period shorter than the reference fall plus K cycles of the pair.

*Proof.* A classical periodic release is at rest again after half its period. During the first fall the light body moves inward, so there is no rest then.
With the clocks synchronized without reduction mod 1 (R1, Section 8), rests at bounded theta for infinitely many n
give, in the limit, either an orbit with a triple collision by time Theta, or a rest z'=0 with the pair at apocentre.
A collision of the pair cannot pass for a rest, because the regularized velocity is not zero there.
Let B be the set of chi with either event by time Theta. It suffices that **B is closed and has measure zero**: cover it by finitely many arcs
of small total length and use equidistribution.

*Closed.* The incoming tail has no such event before a common early time, so only finitely many events matter. Regularity up to an event is an open condition,
and a limit that is not regular up to the event has an earlier triple collision, which also puts it in B.

*Measure zero.* Fix one event at absolute time t_j, on the line of intercepts a. Let U_j be the open set of a with no earlier triple collision. In U_j
the event is locally the vanishing of one analytic function of a. So either the event set is discrete in a component J of U_j, or it is all of J. Suppose it is all of J.

* J is not the whole line: for a very large, the light body is still far away and moving inward at time t_j.
* So J has a finite endpoint a*, and the orbit of a* has a first triple collision before t_j.
* The number of zeros of z before t_j is finite and constant on J. Zeros are simple, because z=z'=0 only for the trivial orbit, and orbits ending in a triple collision at t_j
  approach it along the Lagrange ratio, away from z=0.
* As a -> a* in J, the orbit passes close to the triple collision and leaves along one of the two unstable branches of the Lagrange point. After rescaling these are solutions
  with the parabolic pair r^3=9t^2.
  * **Branch +** crosses once, just after the pair collides, and has H>0 outward. The nearby orbits escape before t_j: no later rest or triple collision.
  * **Branch -** tends to z/r=0 and crosses z=0 infinitely often, with z oscillating like t^(1/2 +- i sqrt(55)/6). The nearby orbits cross more than any given number of times before t_j, contradicting constancy.

Both are impossible, so the event set is countable for each j, and B is null. QED

**The two branches are certified, not sampled.** `scripts/zero_energy_phases/astra/validate.py` encloses both in integer interval arithmetic, starting from a bounded series
for the unstable manifold; `branches.py` and `referee-saddles.py` verify the sufficient sign conditions in two other ways. Claude reran all three and all passed.
`triple_collision_branches.py` is the original uncertified look, kept for provenance.

## 5. Stronger results (P, reviewed in R2)

**Theorem 4 (escape windows).** In fractions of a cycle, every arrival phase in [.300,.365] or [.470,.920] gives escape. So the lower density of
nonperiodic triples in the family is at least .065+.450=**103/200**. The same bound holds for all primitive triples of hypotenuse at most H whose shorter-side fraction is at most
delta(H), when delta tends to 0 and delta(H)>=2/sqrt(H).

For an individual triangle it is enough that the shorter-side fraction b is at most 10^-400 and the clock F, computed exactly from the sides, lies in a window. Every odd k>=10^101 with p=162k^4+4k+1 gives such a
triple ((p^2-1)/2, p, (p^2+1)/2). For n=1, (3,4,5), the shorter side is not 4n, so F must be computed from the correct leg.

**Theorem 5.** Except for countably many phases, the restricted orbit either escapes with positive speed or crosses z=0 infinitely often.

**Theorem 6 (bounded passages).** For each fixed J, density one of the family has no period with at most J passages of the light body before the half-period, *with no limit on the time*. With both the
time and the number of passages bounded, the number of exceptions up to X is O(X^(1-eps)) for some eps>0 that is not explicit.
R2 supplies an index clarification for the version in which the budgets grow slowly.

**Checks of the windows.** `window.cpp` (P) covers both. `capd_windows.cpp` (Claude, CAPD) covers both again with separate code: 1,800 cells and 495 cells, none unproved (`capd_windows.txt`). It uses P's bounds for the
starting state at infinity, which R2 rederived. `referee-flow.py` certifies six short intervals, including all four endpoints, by a third method. Ordinary
integrations of 194 real triangles with phases in the windows gave 193 escapes and one run undecided at its cutoff (`real_triangles_check.txt`).

## 6. Does almost every phase escape? A numerical look

`survey.c`, 80,000 equally spaced phases, ordinary double precision, start at |z|=60:

| passes | 1 | 2 | 3 | 5 | 10 | 20 | 40 | 60 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| not yet escaped | 52.9% | 42.2% | 31.1% | 15.1% | 4.2% | 0.79% | 0.074% | 0.028% |

All but 16 escape. Those 16 had made at most 5 passes and were on very long excursions when the time limit was reached; they are unresolved, not captured.
R1's own 80,000-phase survey agrees closely, with 19 unresolved. A run with 8,000 phases and a looser tolerance agrees within sampling error. The first-pass escape window is .45504<chi/2pi<.92608 (sampled; not exact endpoints). At .455001 the orbit certifiably turns back (R1, Section 9.2). The window contains 4/8 to 7/8,
the four classes of `SQUARE_FAMILY_EXPLICIT.md`, and none of 0/8 to 3/8.
A sampled survey cannot detect a small captured set, for example orbits accumulating on small stable islands.

## 7. Limits

* Density results never settle every n, even if the zero-energy question is answered. The full conjecture needs arithmetic information about the exceptional phases.
* This concerns one thin family. For all triples the analogous statement is: if almost every real u ends in an escape that persists under small changes of u, then
  density-one of all primitive triples is nonperiodic, by equidistribution of triples in u.
* The zero-energy question was not found in brief searches (December 25, 2026). For the area measure, capture has measure zero, while the measure of oscillatory
  motions is listed as open in the literature on the usual Sitnikov problem. In Theorem 2 only orbits arriving from infinity are treated, so there is no conflict.
