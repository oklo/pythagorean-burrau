# Power-law test and completed 90-degree census

December 22, 2026.

## Plan (written before the runs)

- **Obligation.** Look for structure at (90 degrees, mass=side) that could supply the
  missing condition for a second rest. Nothing here can prove either conjecture.
- **Scope.** Launch triangle with sides (A,B,1), largest angle g, masses (A^k,B^k,1).
  0.15<B<0.70, turns 1-6 of body 2 about pair {1,3}, scaled time at most 12, as in
  `THIN_NEAR_REST.md` Section 4. Double precision, not enclosures.
- **Test A (census).** Solve every bracketed candidate of the two radial timing
  conditions, with no time cap, and record the pair spin left over.
- **Test B (power law).** From each solution at k0, solve radial timing and spin
  together for (B,k*) at fixed g. Each solution is a numerical periodic candidate for
  masses side^k*. Compare counts of |k*-k0|<w at k0=1 with the same counts at other k0.
- **Decision rule.** Evidence for hidden structure: solutions at k*=1 to rounding error,
  or a count near k0=1 above every control by more than 3 Poisson standard deviations
  of the difference. Otherwise report a negative and recommend the integer conjecture.
- **Validation.** Repeat with a finer launch grid and with a different integration
  tolerance; recover the known thin-pair zeros by the same code path.
- **Stopping.** One pass over the listed controls plus the two validation repeats.

## Results

Status: **ORDINARY NUMERICAL EVIDENCE; negative for hidden structure at k=1.** Build with
`cc -O3 -ffast-math -fno-finite-math-only -o census census.c -lm`; run `drive.py`, then
`tab.py`, beside the binary in a scratch directory.

Change from the plan: a uniform launch grid missed both proved thin-pair triangles, so
the grid was made adaptive before the counts below were taken. With that change the code
recovers both, returning k*=1 to within 4e-8 when k is left free. The uniform-grid
census in `THIN_NEAR_REST.md` Section 4 had the same defect as well as its time cap.

Each row counts solutions of the radial timing conditions; s is the signed square root
of K/U0. Seven bisection levels, tolerance 1e-13.

| angle, k0 | resolved | s<0.1 | s<0.01 | s<0.001 | dk<0.1 | dk<0.03 | dk<0.01 | dk<0.003 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **90, 1** | 1869 | 464 | 94 | 23 | 135 | 54 | 15 | 6 |
| 89, 1 | 1860 | 446 | 96 | 30 | 115 | 39 | 12 | 3 |
| 91, 1 | 1908 | 482 | 95 | 23 | 155 | 61 | 22 | 6 |
| 90, 0.92 | 1890 | 439 | 98 | 16 | 121 | 45 | 23 | 8 |
| 90, 0.96 | 1841 | 454 | 99 | 25 | 127 | 45 | 23 | 7 |
| 90, 0.98 | 1864 | 452 | 95 | 26 | 136 | 51 | 19 | 8 |
| 90, 1.02 | 1857 | 478 | 105 | 27 | 140 | 59 | 29 | 13 |
| 90, 1.04 | 1854 | 478 | 96 | 24 | 145 | 60 | 15 | 3 |
| 90, 1.08 | 1872 | 492 | 99 | 34 | 161 | 68 | 27 | 10 |

(s means |s|; dk means |k*-k0|.) No exact rest was found at k=1, and no count there
exceeds the controls by the planned margin.

- **Tighter tolerance (1e-14), k0=1:** identical counts of s; dk counts 136, 54, 15, 6.
- **Nine levels, dk<0.01:** 36 at k0=1, against 44 at 0.98 and 58 at 1.02. The closest
  solution to k=1 is k*=0.99972645.
- **Coverage.** At nine levels the unresolved share of the B range is 0.3% at turn 1,
  rising to 13.5% at turn 6. More solutions keep appearing with depth, so the list is
  complete only to this resolution, not absolutely. The joint solve for (B,k*) converged
  for about 45% of solutions with s<0.1; failures are not evidence of absence.

## Periodic candidates with other exponents

For exact right triangles with masses side^k the search finds many numerical second
rests at isolated k. The shortest one found has k=1.020257362, B=0.538079307, and a
second rest at physical time 1.342430. `independent_check.py` (unregularized Newton,
different integrator) reproduces it with largest speed 2e-11 and closest approach
3.8e-4. Launch sides are (0.84289,0.53808,1); rest sides are (0.46046,0.79449,1.04635).
None of these has been validated with interval arithmetic.

## Reading

Solutions scatter through k with nothing distinguished at k=1. By the rule above, this
points away from a hidden identity. It does not disprove the general conjecture.

## Follow-up: does the mass-to-shape map preserve the Pythagorean cone?

Status: **ORDINARY NUMERICAL EVIDENCE.** For fixed masses a nondegenerate periodic orbit
released from rest is isolated, so a family defines a local map S: masses -> launch shape.
The general conjecture says some S has a fixed point with m1^2+m2^2=m3^2. If S mapped
Pythagorean masses to right triangles, the missing condition would be supplied.

`smap.c` follows the k=1.0202574 family onto Pythagorean masses (m1,m2,1). Launch angle:

| m2 | 0.35 | 0.40 | 0.45 | 0.50 | 0.538 | 0.60 | 0.65 | 0.69 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| angle | 89.331 | 89.997 | 90.465 | 90.709 | 90.780 | 91.062 | 92.210 | 94.347 |

So S does not preserve the cone for this family, and no such rule holds for all families.
The crossing of 90 degrees near m2=0.40 is transversal and has sides (0.848,0.530,1), not
equal to the masses. Sides vary little as masses vary: S contracts strongly here, giving
one isolated mass=side triangle, at angle about 90.388 (interpolated by `trace.c`; not
separately refined or validated). The closeness to 90 reflects how the family was chosen.
The full curve trace planned with `trace.c` was not run.
