# One passage: a period needs a computable number to be a whole number

December 27, 2026. Idea by Claude; corrected and proved by GPT-6.3 Astra (`data/zero_energy_phases/astra_one_passage.md`, "T"); refereed in a separate Astra session (`astra_one_passage_review.md`, same folder), which accepts T with two local repairs.
**Computer-assisted; no human review.** Continues `SIDEWAYS_MOTION.md`.

## Setting
Release from rest, right triangle, masses equal to the opposite sides. b is the short side over the hypotenuse. A *passage* is a strict minimum, before the half-period, of the light body's distance from the centre of mass of the other two.
F(b) is the number of heavy-pair cycles in the reference first fall. In a right triangle b fixes both the masses and the arrival phase. Free the phase by starting the pair a fraction s of a cycle before its apocentre; right triangles are s=0.

## Results, for b<b_0 (b_0 exists; no value is known)
1. **Four routes.** Up to scaling and mirror images there are exactly four planar one-passage trajectories through the limiting near-triple encounter. All leave along the line of the heavy pair, outside it, and all are transverse.
2. **Whole-number test.** After route i, ask that the light body and the pair stop their radial motions together at the pair's j-th maximum. This gives one curve b -> phase alpha_ij(b). The leftover angular momentum H on it satisfies, with one logarithmic derivative,
   H/b^q = C_ij cos(w log(1/b)+phi_ij)+o(1), q=.27429, w=.51741. Its zeros b_ijk are simple, with log(1/b) spaced by about 6.0718. A right triangle has this second rest **if and only if** b is some b_ijk and F(b)-alpha_ij(b) is an integer.
3. **Fixed j.** At most (w/pi) log(1/eps)+O_j(1) right triangles per route with b>=eps have a one-passage period with rest at maximum j, so O(log X) primitive triples with hypotenuse at most X.
4. **Any j, no time limit.** At most O(eps^(-3/16-eta)) real right triangles with b>=eps, and at most **O(X^(1/12+eta)) primitive triples** with hypotenuse at most X, for every eta>0. Primitive triples number about X/(2 pi).
   This improves the O(X^(5/6)) of `SIDEWAYS_MOTION.md`, which was for one family only.

## Corrections to the first version of this note
- The free-phase family is not analytic: at s=1/2 the release is a collision of the pair. It is C^1 in the data used later, which is enough.
- The O(log) count was stated without the restriction to a fixed maximum. The zero lists for different j are infinitely many and accumulate, so the unrestricted bound is item 4. Whether O(log) holds is open.
- "First thin zero" is not established for the number below.

## What is not proved
- That any sufficiently thin right triangle passes the test, or that none does. Neither conjecture is settled.
- An arithmetic reason. For a primitive triple F(b)^4 is rational, so a hit would make the shooting value alpha_ij(b) algebraic of degree at most four, but nothing is known about the arithmetic of alpha_ij. Symmetry, conservation laws,
  equidistribution and the asymptotic law all allow exact hits (T, Section 11).
- Two or more passages, and triangles that are not thin.

## Numerics (`scripts/zero_energy_phases/`; not proof)
`free_phase/`: on one list, H=+2.26e-6, +1.07e-6, -7.1e-12, -1.23e-7 at cycle numbers 22371, 22371.5, 22371.948490563, 22372. The third was predicted from neighbours before it was run; it misses a whole number by .0515.
`planar_connections_check.py`: a separate double-precision search finds the four routes at c=-4.5585505, -2.1863961, -.1629524, .2589872, matching T's proved brackets to within 4e-7.
