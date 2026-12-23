# A symmetry-breaking law for the leftover spin

December 22, 2026. **HEURISTIC DERIVATION plus ORDINARY NUMERICAL EVIDENCE.** Not a proof,
not reviewed. Data: the angle table from `scripts/thin_near_rest/map_angle.py`, first
turn on branch 2 (`THIN_NEAR_REST.md`), refitted here; no new integrations.

## Derivation (thin triangles)

The close pair {1,3} moves on a nearly radial Kepler ellipse. Let psi be its deviation
from being perpendicular to the direction of body 2, and l its spin. The leading
(quadrupole) torque from body 2 is proportional to sin(2 theta), which vanishes at
psi=0. The hidden Kepler symmetry (Runge-Lenz vector) means the ellipse turns only at a
rate proportional to l and the perturbation. So (psi,l) obeys a homogeneous linear system
at leading order, and l at the turn is proportional to the initial psi.

Relabelling bodies 1 and 3 is an exact symmetry. It reflects the angle about the isosceles
value and reverses l. Even terms are therefore absent up to a small change of B:

    l = alpha(B) psi + beta psi^3 + ... ,   psi = angle - isosceles angle.

## Test against 17 angles from 86 to 94 degrees (psi in degrees, l as l13/B^2)

| B at 90 deg | alpha | beta | rms misfit | largest l | predicted non-isosceles zeros (deg) |
| --- | --- | --- | --- | --- | --- |
| 0.034576 | -3.127e-3 | 4.27e-5 | 3.6e-6 | 1.0e-2 | 80.45, 97.57 |
| 0.035819 | -1.580e-3 | 4.09e-5 | 2.9e-6 | 3.7e-3 | 82.76, 95.19 |
| 0.036484 | -7.95e-4 | 4.00e-5 | 3.2e-6 | 1.3e-3 | 84.50, 93.41 |
| 0.036828 | -3.97e-4 | 3.95e-5 | 2.7e-6 | 3.1e-3 | 85.77, **92.118** |
| 0.037180 | -1.5e-6 | 3.91e-5 | 2.0e-6 | 5.1e-3 | **88.74**, 89.13 |
| 0.037541 | +3.99e-4 | 3.86e-5 | 2.3e-6 | 7.1e-3 | none |

The proved triangles (`THIN_PAIR_PROOF.md`) have angles 92.1236 and 88.8040. The two
zeros in each row are one triangle with bodies 1 and 3 relabelled. The first two rows'
zeros lie partly or wholly outside the fitted range and are extrapolations.

## Meaning

Exact rests form a pitchfork: the isosceles family psi=0, and a non-isosceles family
psi^2=-alpha/beta that branches from it where alpha=0, near B=0.0372. Interpolating between
the discrete members, the branch crosses 90 degrees near B=0.03714. The members are
discrete because the pair must be at its farthest separation just when body 2 turns:
the number of pair oscillations must be a whole number. The 90-degree crossing falls
about 0.89 of the way from one whole number to the next. That is the missing condition
on this branch.

## The count

Status: heuristic matched asymptotics plus ordinary numerical checks
(`scripts/power_law_census/count_law.py`). Not a proof.

Let N be the number of oscillations of the pair {1,3} from launch to the first turn of
body 2. A rest needs N to be a whole number. In a thin right triangle:

- the pair has semimajor axis B/2 and total mass 1+A, so its period is
  2 pi sqrt(B^3/(8(1+A)));
- body 2 falls from rest at distance rho0 = A sqrt(1+B^2/(1+A)^2) under total mass
  1+A+B, taking pi sqrt(rho0^3/(8(1+A+B)));
- the passage through the pair and the climb to height h_j add a constant c_j fixed by the
  restricted problem alone, up to corrections that vanish with B.

Dividing,

    N = (1/2) sqrt(rho0^3 (1+A)/(1+A+B)) B^(-3/2) + c_j + o(1)
      = 1/(2 B^(3/2)) - 1/(8 B^(1/2)) + c_j + o(1).

The restricted constants, computed from the orbit that falls in parabolically and turns at
h_j (cut off at time 1500, still rising by roughly 0.0015), are 0.803, 1.904, 2.943, 3.965.

**Test.** Sixteen consecutive branch-2 members with 0.0343<B<0.0395 need c = 1.947 to
1.952. Their quadratic extrapolation to B=0 gives 1.9095, against about 1.905 from the
restricted problem. No constant was fitted to make these agree.

With the fitted small-B correction, the 90-degree branch crossing at B=0.037142 has
N = 71.11. It misses a whole number by 0.11.

**A side remark on integers.** For triples (4n^2-1,4n,4n^2+1), B is close to 1/n. If
n=4k^2, the formula gives N = 4k^3 - k/4 + c_j + o(1), whose fractional part tends to a cycle of
four values. None is zero for j=1 to 4, using the constants above. Heuristically these
triples avoid a near-rest at that turn for large k. For other n the leading term is
n^(3/2)/2, whose fractional parts are equidistributed.

**What is not explained.** c_j comes from the restricted problem and the 90-degree crossing
comes from the spin law. No relation between them is known that would make N whole.

**Priority note.** The integer-family clock used here is not new. It is equation (4) of
[EXPLICIT_SKINNY_FAMILY.md](EXPLICIT_SKINNY_FAMILY.md); the count formula above rederives it.
