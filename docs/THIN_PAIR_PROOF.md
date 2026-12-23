# Classical periodic brake orbits on both sides of the right angle

December 22, 2026. **PROVED BY COMPUTER-ASSISTED ARGUMENT**, subject to CAPD
and MPFR; reviewed by a separate Claude agent, not yet by a human expert.

## Result

**Theorem.** There are two triangles, with masses equal to opposite sides up to a common
scale, whose planar three-body solutions released from rest are collision-free and
periodic. In the coordinates below their parameters lie in these intervals, and each is
the only solution of the brake equations in its stated box:

| | obtuse | acute |
| --- | --- | --- |
| p | 2.004837276769346073 +- 2e-16 | 0.43877523884027402 +- 1.4e-14 |
| B | 0.0368025376199133002 +- 4e-20 | 0.03719460545640483 +- 4e-19 |
| S | 226.3312185022530153 +- 2e-17 | 223.0695442068607087 +- 1.1e-15 |
| box half-widths (p,B,S) | 1e-12, 1e-16, 3e-13 | same |
| cos(angle at body 3) | -0.0370561663854990 | +0.0208727657006504 |
| angle (rounded) | 92.1236 degrees | 88.8040 degrees |
| A^2+B^2-1 | -0.00272195702488181 | +0.00155284007997668 |
| closest r31, launch units, lower bound | 5.4e-15 | 9.9e-18 |

The angle at body 3 is not right and p is not 1/2, so A is not 1; also B is not 1 or A.
Hence neither triangle is right at body 3 or isosceles. The other two angles are not
right either: sides near 1, 1 and 0.037 make one of them far below 90 degrees, and the
other is `180 - angle3 - small`, about 85.8 and 89.1 degrees.

**Limits.** Neither triangle is right, so this settles neither the integer nor the general
conjecture. Solutions on both sides do not force one at p=1: the two belong to different
members of a discrete sequence, not to a proved continuous family.

Obligation: for one obtuse and one acute triangle near 90 degrees, with masses equal to
opposite sides, prove a collision-free solution from rest that comes to rest again.
Decision served: whether periodic mass=side triangles are rigorously known on both sides
of the right-angle curve. Gate: interval Krawczyk inclusion plus a separation audit of
every integration step. Stop: PASS or a localized obstruction. This does not settle the
integer or the general conjecture, since neither triangle is right.

## Coordinates

Bodies 1,2,3 have masses `(A,B,1)`. Scale lengths so `r31=1`; mass=side ties then mean
`r23=A/B`, `r12=1/B` (common ratio 1/B). Let `p=(q2-q1).(q3-q1)` at launch. The law of
cosines gives `A^2=1-(2p-1)B^2`, so

    A^2+B^2-1 = 2(1-p)B^2,    cos(angle at body 3) = (1-p)B/A.

Thus p=1 is exactly the right angle, p>1 obtuse, p<1 acute, and p=1/2 isosceles.

With `X=q3-q1=w^2`, `dt=|w|^2 ds`, `z=dw/ds`, G the position of body 2 from the centre of
mass of bodies 1 and 3, P its velocity, h the specific energy of the pair, and
`ell=X x dX/dt=2 w x z`, the flow is regular through close passes of bodies 1 and 3. The
unknowns are `(p,B,S)`, S being the regularized duration.

## Why three equations suffice

Solve `w.z=0`, `ell=0`, `G.P=0` at s=S. If w is nonzero the first two give z=0, so
dX/dt=0. Total angular momentum is zero, so G x P=0; with G.P=0 and G nonzero, P=0. All
velocities vanish. Time reversal about each rest gives a periodic orbit of period twice
the elapsed time. It is classical if no pair collides on [0,S].

## Verification

`scripts/thin_near_rest/thin_pair_mp.cpp`, CAPD 6.1.0 at commit
731079217a9254ea2948d742df2b170895effe7f, multiprecision intervals. For a box P around a
centre p0, with F(p0) from a C0 flow and DF(P) from a C1 flow, test
`K = p0 - C F(p0) + (I - C DF(P))(P - p0)` strictly inside P: this gives a unique zero in
P. On every step the solution curve for the whole box is enclosed on subintervals that
cover the step; each must have r12>0, r23>0, and either |w|>0 or ell nonzero (w=0 would
force ell=0).

Independent ordinary checks (`check_newton.py`): the regularized field agrees with plain
Newtonian accelerations at 200 random states to 1.4e-14; launch sides are proportional to
masses; a separate regularized integrator reaches the same rest state.

## Runs

All with the centres in `scripts/thin_near_rest/hicenter1.txt` (obtuse) and
`hicenter2.txt` (acute); logs in `data/thin_pair_proof/`.

| log | bits, tolerance, order | box | outcome |
| --- | --- | --- | --- |
| `*_final.log` (`thin_pair_final.cpp`: end-time check, settings recorded) | 140, 1e-30, 36 | 1e-12, 1e-16, 3e-13 | PASS both |
| `*_r1e-12.log` | 140, 1e-30, 36 | 1e-12, 1e-16, 3e-13 | PASS both |
| `*_r1e-14.log` | 140, 1e-30, 36 | 1e-14, 1e-18, 3e-15 | PASS both |
| `*_replay_170bit.log` | 170, 1e-28, 30 | 1e-12, 1e-16, 3e-13 | PASS both |
| `control_shifted_centre*` | 140, 1e-28, 30 | same, p moved 3.4e-10 | FAIL, as intended |
| `control_right_angle_centre*` | 140, 1e-28, 30 | same, p=1 | FAIL, as intended |

A failed inclusion proves nothing about nonexistence; the p=1 control only shows that the
test does not pass indiscriminately. In these logs `min|w|^2` is r31 itself, not its square.

Each run takes about seven minutes. Build with `build_mp.sh SOURCE OUTPUT` after setting
the CAPD path in it, then `OUTPUT prove P B S BITS TOL ORDER RP RB RS`.

An earlier double-precision version passed the collision audit but not the inclusion test.
A first multiprecision version stopped on an out-of-range step endpoint; the audit now uses
the exact endpoint.

## Review

A separate agent found no gap. By computation it checked the launch derivatives, the
program's actual vector field and Jacobian, and the residual Jacobian. Its own 256-bit
integrators, one of them unregularized Newton in physical time, return both systems to rest
with final speeds below 1e-23. It audited the CAPD routines used, not the whole library.
Its one technical suggestion, an explicit check that the last step ends at time 1, is in
`thin_pair_final.cpp`.
