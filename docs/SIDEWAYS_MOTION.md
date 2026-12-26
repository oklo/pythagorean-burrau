# Sideways motion as a second condition for a period

December 25, 2026. By Claude, from Greg Laughlin's question how motion can be periodic when the heavy pair's orbit is continuously modified. Astra's report (`data/zero_energy_phases/astra_sideways_motion.md`, "S") confirms the equations and corrects the conclusions, as marked. A separate Astra session refereed S (`astra_sideways_motion_review.md`, same folder): no fatal finding, one wrong monotonicity statement in S, Section 9.1, that affects no result. **No human review.**

A periodic release has a second rest. In the thin limit the light body moves along the axis z of the equal pair with separation r, and its sideways offset is b x, where b is
the shorter-side fraction. Formally, to leading order in b, with q=z^2+r^2/4,

    x'' = -2x/q^(3/2) + (3/2) r^2 x/q^(5/2),      x/|z| -> 1/2 on arrival, with no angular momentum,

    (z x' - x z')' = (3/2) r^2 x z / q^(5/2)      (the torque).

The arrival ratio 1/2 comes from the right angle: the light body starts above one end of the short side, not above its middle. For an isosceles release it is 0 and x=0 for ever.

A second rest needs, at an apocentre of the pair, both z'=0 and x'=0. There is one parameter, the arrival phase. The bounded-budget theorems use only z'=0, which holds
at countably many phases. The first version said that if x' is not 0 at each of them, every sufficiently thin triangle is excluded for a fixed budget. **That is not proved**: S shows that close to a triple collision
the light body can leave the axis altogether, and this case is not covered by the test on x'.

**Ordinary numerics.** `sideways_at_rests.py` found 30 such phases up to the pair's fifth apocentre after the reference arrival (one bracket was skipped, and the grid may miss some).
None has x'=0. The smallest |x'| is 0.0094 (one crossing, second apocentre). In this small sample all cases with two or more crossings had x'>0.

**There is no sign argument.** On a very high flight the outer equation is Kepler's, and x = tau |z| - L |z|^(1/2) outward, + inward, with tau (tilt) and L=|z|x'-x|z|' unchanged from exit to return.
One central passage between two such flights acts on (tau,L) by a fixed matrix M of determinant 1, with equal diagonal entries by time reversal. Arrival is (1/2)(1,0). Numerically
(`sideways_matrix.py`) M is about [[.0070,2.2434],[-.4457,.0070]] (S certifies the diagonal between .006839 and .007092): a **rotation by 89.6 degrees**. After j high passages L is proportional to sin(j*angle), so both signs occur.
`sideways_long_flights.py` finds explicit rests of both signs, for example phase .01221940 (two crossings, |z|x'=-.167) and .05159715 (three crossings, |z|x'=+.0152, a near miss).
After two high passages the limiting L is only about -.003, because the angle is so close to a right angle.

So x' is not known to be nonzero for a reason common to all rests. What remains provable is a statement for each fixed number of passages, by checking a compact set of rests.

**Limits.** The offset b x grows fast along many orbits. After about log(1/b) passes the axis approximation can fail, so this gives nothing yet for budgets growing with 1/b. It says nothing about thick triangles.

## Results of S (AI proof, AI-refereed)

1. No sufficiently thin real right triangle has a period with no passage of the light body before the half-period.
2. x' is nonzero at every regular one-crossing rest of the limiting problem, including the infinite family at ever later apocentres (interval arithmetic).
3. With exactly one passage, any periods of thin triangles must have arrival phase within O(b^(1/6)) of one particular phase, the one that gives a triple collision on the first fall. There is no time limit.
   In (4n^2-1,4n,4n^2+1) at most O(X^(5/6)) values of n up to X are affected.
4. That exception cannot be dismissed. There are arbitrarily thin real right triangles, near that phase, in which the pair and the light body stop their radial motions at the same instant after one passage, with all velocities
   tending to 0. What remains is one number, the leftover angular momentum, which on this family oscillates in sign like cos(c log(1/b)+const) as the triangle thins. An exact zero would be a period of a real triangle. None is shown to exist or excluded.

**Near second rests in the full problem (ordinary numerics, by the referee).** For arrival clock F=n+alpha with alpha near .455, release from rest and stop when both radial motions end together. The leftover specific angular
momentum H follows the predicted law H/b^.27429 = 1.1047 cos(.51741 log(1/b)-2.1276), whose constants were computed beforehand from the limiting problem:

| n | b | H | H/b^.27429 | predicted |
| ---: | ---: | ---: | ---: | ---: |
| 250 | .0158121 | +.353643 | +1.1030 | +1.1045 |
| 1,000 | .0062910 | +.239686 | +.9626 | +.9721 |
| 8,000 | .0015744 | +.064719 | +.3801 | +.3882 |
| 22,371 | .000793 | +2.26e-6 | | |
| 22,372 | .000793 | -1.23e-7 | | |
| 32,000 | .0006249 | -.017850 | -.1351 | -.1312 |
| 128,000 | .0002480 | -.063852 | -.6225 | -.6211 |

These are real right triangles, not integer ones: each b is tuned to make the radial motions stop together. Cycles 22,371 and 22,372 are separate solutions, so the change of sign between them does not produce a zero.
`near_rest_check.py` (Claude, separate code, double precision) gives H=.3527 for n=250 and .2993 for n=500 (referee: .3536 and .3002).

**Meaning.** Near second rests have no positive lower bound, on either side of zero. So no estimate that is uniform over thin real triangles can exclude a second rest. An exclusion must use exact information, such as rationality of the
side ratios, or show that no radial solution has H exactly 0.
