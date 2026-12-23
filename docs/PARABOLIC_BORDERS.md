# Borders of escape in fat triangles: the thin-end clock again

December 22, 2026. By Claude, prompted by Greg Laughlin's remark that energy settles a nearly
parabolic Kepler orbit without waiting for its return. **Sections 1-3 are ORDINARY NUMERICAL
EVIDENCE. Section 4 is a sketch, not a proof. Unreviewed.**

## 1. A border

Near u*=0.39134 body 1 leaves promptly. Its outer energy H passes linearly through zero, at about
140 per unit u: it escapes for u>u* and returns for u<u*. At the border the remaining pair has
semimajor axis 0.169 and angular momentum h*=0.335 per unit reduced mass. A second border is
near u=0.4094, with h about 0.49.

## 2. The 3/2 law

The time to the far turn grows like (u*-u)^(-3/2). Local exponents run from -1.31 at distance
0.003 to -1.47 at 0.0005, tending to -3/2. This is Kepler's third law, and the same power
as the clock at the thin end.

## 3. The story repeats

The pair makes many revolutions during the excursion, and the second meeting depends on its phase.
Sampling one full clock cycle at about 250, 500, 1000 and 2000 revolutions gives the same
sequence of outcomes. On the regular arc, roughly half the cycle, energies and angular momenta
agree closely. On the rest the outcome is sensitive and was not matched point by point. The
alignment of cycles was fitted. Roughly three quarters of phases escape at the second meeting.

An alignment-free check: on the regular arc, take the pair's angular momentum when body 2 leaves
with a given energy H, at depths 250, 500, 1000 and 2000 revolutions.

| H | 250 | 500 | 1000 | 2000 | ratios of successive differences |
| --- | --- | --- | --- | --- | --- |
| 0 | 0.3236 | 0.3321 | 0.3375 | 0.3407 | 0.64, 0.59 |
| 1 | 0.2726 | 0.2799 | 0.2846 | 0.2877 | 0.64, 0.66 |
| 5 | 0.2443 | 0.2466 | 0.2484 | 0.2496 | 0.78, 0.67 |

The curves converge. If the error is linear in u*-u, Kepler's law makes it proportional to
(revolutions)^(-2/3), so differences should shrink by 2^(-2/3)=0.63 per doubling, as they
roughly do.

## 4. No complete rest while a body is far out (sketch)

At a complete rest the pair's angular momentum h is zero. While the third body is beyond rho0 its
torque on the pair is O(a^2 rho^-3), and on a nearly parabolic excursion the integral of
rho^-3 dt is O(rho0^(-3/2)), however long the excursion lasts. At u* a crude bound beyond 20
semimajor axes gives a total change of h below 0.02, against h*=0.335. So near a border with
h* nonzero, no second rest can occur during the excursion. To make this a theorem: enclose the
state at one finite time on a neighbourhood of u*, and write the torque and radial-speed bounds
with proved constants.

## 5. What it could give

If the return map extends continuously to the border, as at the thin end, each border has a circle
of limiting orbits. An interval certificate that an arc of that circle escapes would give
infinitely many intervals of nonperiodic u accumulating at the border. Sensitive arcs, and
further borders inside the returning set, stay uncovered. No arithmetic of u* is known, so
nothing here is special to whole-number triangles.
