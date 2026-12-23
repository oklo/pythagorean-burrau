# Which angles can carry a periodic mass=side triangle?

December 22, 2026. Prompted by Doron-Arad and Mossel, "The Three-Body Problem is
Computationally Hard", arXiv:2612.22767 (a preprint; its introduction, overview and
discussion were read here, not its supplementary proofs). The theorem below is a short
analytic argument by Claude and has not been independently reviewed. It does not settle
the integer or the general conjecture.

## Theorem

Take triangles whose masses equal the opposite sides, up to scale, released from rest. Let
C be the set of angles `theta` for which some such triangle, with angle theta at
body 3, has a collision-free periodic solution. Then either

1. C is countable; or
2. C contains an interval: some connected real-analytic family of periodic triangles has
   varying angle, and at each of its points the brake equations are degenerate.

*Proof.* Up to scale the triangles form a two-dimensional real-analytic manifold T, on
which theta is analytic. Let D be the set of (triangle, t) with t>0 less than the first
collision time, if any. D is open in T x R, and the velocities are analytic on it. Let Z be
the subset of D where all velocities vanish. A collision-free free fall is periodic exactly
when it has a later rest, so C = theta(Z). Z is an analytic subset of D, hence a countable
union of connected analytic submanifolds. On each one, theta is constant, contributing one
angle, or nonconstant, and then its image contains an interval. If no stratum has
nonconstant theta, C is countable. Otherwise that stratum has dimension at least one. At a
point where the reduced three-equation system in (p,B,S) has invertible Jacobian, zeros
are isolated, so every point of the stratum is degenerate. QED

The same proof applies with any other nonconstant analytic function in place of theta. It
extends the "open union countable" statement in
[the IFT investigation](IFT_EXCLUSION_2026-09-16.md) from the right-angle curve to angles.

## Consequences for the right angle

- The general conjecture says that 90 degrees belongs to C. In case 1, 90 degrees would
  have to be one of countably many exceptional angles.
- An existence proof that survives small changes of the angle (intermediate value, degree,
  implicit function, interval Newton, or a robust intersection such as a blender) would
  prove existence on an interval of angles. It can work only in case 2.
- A proof in case 1 must use something exact about 90 degrees. None is known here.
- The two certified solutions ([record](THIN_PAIR_PROOF.md)) are nondegenerate, so each is
  isolated and contributes one angle. They give no evidence for case 2. Case 2 is not
  excluded.

## Why the PSPACE construction does not transfer

| | PSPACE reduction | Right triangle at rest |
| --- | --- | --- |
| Inputs | masses, positions, velocities and time, with polynomially many chosen bits | one real number u |
| Start | chosen velocities, two light bodies orbiting a heavy one | zero velocity, masses tied to sides |
| Target | a distance above or below a threshold: an open condition | exact rest: three equations in two unknowns |
| Errors | bounded, with a margin left at the end | must vanish exactly |

The paper itself leaves open whether hardness holds with masses, velocities and positions
fixed and only the time as input. Its method can inspire
constructions of approximate rests, which `THIN_NEAR_REST.md` already obtains for integer
triples, but by itself it does not produce an exact one.
