# Can a point symmetry change the masses?

December 22, 2026. **Analytic argument by Claude; not independently reviewed; not in the
proof ledger.** Planar Newtonian three-body problem, positive masses, G=1, centre of mass
at rest.

Motivation: a continuous family of periodic releases with mass=side that crosses 90
degrees could come from a transformation that changes the masses and carries releases
from rest to releases from rest. This note excludes such transformations of point type.

## 1. Masses as angles

Let phi_i be half the angle, seen from the centre of the shape sphere for masses m,
between the two binary-collision directions that involve body i. Then

    tan(phi_i) = m_i sqrt(M/(m1 m2 m3)),    phi_1+phi_2+phi_3 = pi.

So the masses, up to scale, are the tangents of the angles of an acute triangle. The sum
follows from sum(tan)=product(tan). (The formula was also checked numerically on 2,000
random mass triples.) In particular the three collision directions determine m up to scale.
No novelty is claimed.

## 2. Theorem

Fix J=0 and energies h,h' <= 0. On shape-and-size space the Jacobi-Maupertuis metric is,
up to a constant factor,

    G_(m,h) = (h + V_m(w/|w|) |w|^(-1/2)) |dw|^2/|w|,     w in R^3, |w| = inertia,

using the Hopf map, which makes the reduced kinetic metric conformal to flat R^3.

**Theorem.** If a diffeomorphism between connected open sets of the Hill regions, away from
collisions, satisfies Phi^* G_(m',h') = c G_(m,h) with c>0 constant, then m' is
proportional to m up to relabelling the bodies.

*Proof.* Phi is conformal between open sets of flat R^3, so by Liouville's theorem it is a
Mobius map and extends globally. The two conformal factors are real analytic off the
collision rays (and the origin), whose complement is connected, so the metric identity
continues to that complement apart from the pole of Phi. The factor is unbounded along each of the
three collision rays from the origin and at no other point at finite nonzero |w|; the
factor of Phi is finite and nonzero off its pole. Hence Phi carries the three rays of m
to the three rays of m'. Their common endpoints are 0 and infinity, so Phi preserves or
exchanges {0,infinity}.

1. *Preserves.* Phi is a linear similarity of R^3. It preserves the angles between the
   collision rays, so by Section 1 the masses agree up to scale and relabelling.
2. *Exchanges.* Phi is an inversion in a sphere about 0 followed by a linear similarity.
   As |w| -> 0 on a generic ray, G_(m,h) has factor of order |w|^(-3/2). There
   |Phi| is of order 1/|w| and |dPhi|^2 of order |w|^(-4)|dw|^2, so the pulled-back
   factor is of order |w|^(-3) if h'<0 and |w|^(-5/2) if h'=0. Neither matches. QED

**Corollary.** No invertible point transformation, even with a position-dependent change
of time of Jacobi-Maupertuis type, carries the zero-angular-momentum problem at one
energy to that for a different mass ratio. In particular no such map moves along the
Pythagorean cone a^2+b^2=c^2.

## 3. What remains open

- Canonical transformations that mix positions and velocities.
- Maps that carry only periodic releases, not all motions at that energy, to each other.
- Maps matching orbits as unparametrized curves without matching the metrics up to a
  constant factor.
- A coincidence in one special family, with no transformation behind it.

This does not bear on the truth of either conjecture; it removes one route to a proof.
