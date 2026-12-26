# Trapped arrivals, stable curves and a stable island

December 25, 2026. By Claude. Section 1 was checked by GPT-6.3 Astra (`data/zero_energy_phases/astra_parabolic_arrivals.md`, "A" below), which also proved Section 4. A separate Astra session refereed A (`astra_parabolic_arrivals_review.md`, same folder): no fatal finding. **No human review.** Follows `ZERO_ENERGY_PHASES.md`; notation as there. Item 1 and item 5 of Section 4 are in the proof ledger.

Let K be the set of intercepts a for which the arrival with energy exactly h=0 crosses z=0 infinitely often. By Theorem 5 there, K is
the only obstacle to density one, and the zero-energy question is whether |K|=0.

## 1. A reduction

Use coordinates (a,s) on an early time slice: a is the intercept, s the excess of inward speed over the zero-energy value. Points with s>0
arrive from infinity with positive energy. The slice area is Y'(a) da ds, with Y' bounded above and below.

**Proposition.** Suppose |K|>0. Then there do **not** exist a subset K' of K of positive length, a number d>0, and curves a=g(s;k), 0<=s<=d, k in K',
such that (i) g(0;k)=k; (ii) each point (g(s;k),s) also crosses infinitely often; (iii) for almost every s in (0,d), g(s;.) carries K' to a set of positive length.

*Proof.* By (ii), (iii) and Fubini, the infinitely crossing points with 0<s<d have positive area. Theorem 2 says this area is zero. QED

(Measurability: the set of infinitely crossing points is a countable intersection of open sets, so (iii) may be read with outer length of the image.)

The natural candidates for the curves are the local stable curves of the trapped orbits. For systems with enough
instability these exist, are transverse to the arrival curve, and satisfy (iii). (The property needed is that the map *from* the arrival curve does not collapse positive length, which is not
automatic from absolute continuity in the other direction: A, Section 6.) So:

> If the zero-energy question has a negative answer, then trapped arrivals of positive total length lack an absolutely continuous family of stable
> curves transverse to the arrival curve.

This does not prove |K|=0. It says that a counterexample would need trapped arrivals without the usual nonuniform hyperbolicity.

## 2. Instability is not uniform (ORDINARY NUMERICAL EVIDENCE)

`scripts/zero_energy_phases/tangent_growth.c` follows the tangent to the arrival curve. Of 40,000 phases, 725 made at least 15 crossings. The mean logarithmic growth
per crossing was positive for all of them: median 1.5, first percentile 0.37, minimum 0.08. Growth comes from long excursions: about 5.7 per crossing after heights between 3 and 10, 9.9 beyond 10.
Short hops usually contract the tangent.

The minimum belongs to a=.0214625 (in cycles), which made 400 crossings without escaping. `return_map.py`, started from points of that orbit, finds a periodic orbit crossing z=0 once per
pair period, at the pair's apocentre with speed 2.1062, whose return map has determinant 1 and trace -1.820. Since |trace|<2 it is linearly **stable**.
A, Section 9, proves this orbit exists, with trace between -1.821 and -1.819 and nonzero twist, by integer interval arithmetic (`elliptic.py`). So KAM theory surrounds it with invariant curves, and orbits passing nearby can linger for very long times.

* An arrival cannot enter a region bounded by such invariant curves. The island is therefore not itself a set of trapped arrivals.
* It rules out uniform expansion on the full set of nonescaping orbits. Whether arrivals can accumulate on the island's edge is not known, so this does not by itself
  settle what is true for trapped arrivals.
* It makes slow, power-law decay of the surviving fraction plausible at very large crossing numbers. The sampled decay cannot be extrapolated to zero.

## 3. What is left

Trapped arrivals that return infinitely often to low heights (whether or not they also make ever higher excursions), without the instability needed in Section 1 or 4.
The missing ingredient is control of distortion through arbitrarily many low passages.

## 4. Results of A (AI proof, AI-refereed)

Let H_j be the successive excursion heights of a trapped arrival.

1. There is a finite height H* such that arrivals whose excursions are eventually all higher than H* have length zero (their dimension is between 3/5 and 1, both excluded). Those with H_j -> infinity form a set of Hausdorff dimension exactly 3/5.
2. Trapped arrivals exist: bounded ones, and unbounded ones with lim inf H_j finite, each contain sets of dimension greater than 3/5. No positive length is claimed.
3. Arrivals with a suitable rate of tangent growth, and those whose limit set is compact, regular and uniformly hyperbolic, have length zero.
4. The fraction of arrivals still on their first return excursion after time t is comparable to t^(-2/3).
5. For the integer family: for fixed J, density one has no period with at most J *short, low* excursions before the half-period, however many long ones occur.

**Correction found in review.** A's extra check `saddles.py` missed an interior minimum on one step. Only the corrected program, `saddles_corrected.py`, is kept here; it certifies the
same inequalities. The original check `branches.py` already handled that minimum. The review also certifies the island again with an independent program, `check_island.py`.
