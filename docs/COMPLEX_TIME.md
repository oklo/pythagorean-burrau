# Complex time: calm lines, and a theorem from Picard and Fermat

December 22, 2026. By Claude, from Greg Laughlin's remark "a clock cannot tell complex time".
**Sections 1-3 are analytic arguments, unreviewed; novelty not checked. Section 4 is ordinary
numerics. Nothing here excludes periodic orbits.**

## 1. Calm lines

A solution released from rest is even in t with real Taylor coefficients, so x(i tau) is real, and
d^2x/dtau^2 = -(gravitational acceleration): the same bodies released from rest under repulsion.
Energy conservation bounds the repulsive potential by U0, so no two bodies approach closely and the
solution exists for all real tau. The imaginary axis is a line of regular, real motion.
If the solution rests again at T it is even about T, and Re t=T is a second such line.

## 2. No release is regular at all complex times

**Theorem 1.** Let three positive masses be released from rest at a noncollinear triangle. Assume no
1/sqrt(m_k) equals the sum of the other two. Then the solution does not extend to an entire
function of t.

*Proof.* Suppose it does. Put d_ij=x_j-x_i, zeta=d_x+i d_y, eta=d_x-i d_y, so r_ij^2=zeta_ij eta_ij,
with zeta_12+zeta_23=zeta_13 and the same for eta. None vanishes identically.

*No r_ij^2 has a zero.* At a zero t* let a,b be the orders of zeta_ij, eta_ij, a+b>0. The components
of f_ij=d_ij/r_ij^3 have orders -(a+3b)/2 and -(3a+b)/2, both negative. All accelerations
are bounded, so if some pair vanishes then a body with just one vanishing pair gives a
contradiction. Such a body exists unless all three pairs vanish. In that case the leading parts satisfy
f_13=-(m_2/m_3)f_12 and f_23=(m_1/m_3)f_12. Hence (a,b) is the same for all pairs. If y_zeta, y_eta are
the leading ratios of zeta_13/zeta_12, eta_13/eta_12, and kappa^2=y_zeta y_eta, then
y_zeta/kappa^3=y_eta/kappa^3=-m_2/m_3, so y_zeta=y_eta=y and y^2=+-m_3/m_2. Likewise the ratio
for the pair 23 is x with x^2=+-m_3/m_1, and 1+x=y. If x or y is imaginary this is
impossible for positive masses. If both are real, division by sqrt(m_3) gives
1/sqrt(m_3)+-1/sqrt(m_1)=+-1/sqrt(m_2), which is excluded.

*Picard.* So all zeta_ij are entire without zeros. Then R=zeta_12/zeta_13 is entire and omits 0, and
omits 1 because 1-R=zeta_23/zeta_13. By Picard's little theorem R is constant. The same holds for eta.
So the shape is constant for real t. A noncollinear release of constant shape is Lagrange's
equilateral collapse, which collides at a finite real time, a contradiction. QED

**Lemma (Fermat).** Whole-number right triangles, with masses equal to the opposite sides, satisfy the
assumption.

*Proof.* Let a<b<c be primitive. Only 1/sqrt(a) could be the sum. Squaring,
1/a=1/b+1/c+2/sqrt(bc), so sqrt(bc) is rational and bc is a square. As b,c are coprime, b=s^2, c=t^2, and
a^2=t^4-s^4, which Fermat proved impossible in positive integers. QED

Among real right triangles the assumption does fail somewhere, since the difference of the two sides
of the equation changes sign between the thin and isosceles ends.

## 3. What a second rest requires

**Theorem 2.** Under the same assumption, suppose the solution is collision-free on [0,T] and rests at T>0. Then its
continuation from the real segment [0,T] has a singularity at a complex time with 0<Re t<T.

*Proof.* Otherwise it is analytic in the closed strip, since both edges are calm lines. Being even about 0 and about
T, it extends by reflection to an entire function, contradicting Theorem 1. QED

So the time T is not featureless: between two stops the orbit passes over at least one singularity in
complex time.

## 4. Numerics

For the periodic orbit at k=1.020257362, B=0.538079307 of `POWER_LAW_CENSUS.md` (masses are sides to the power k),
the line Re t=T=1.342430 is real to about 5e-7 out to tau=10, consistent with the accuracy of the listed
parameters. Singularities were found near t=0.647+0.025i and 0.771+0.002i. For
3-4-5 with hypotenuse 1 they appear near 0.604+0.028i and 0.760+0.001i. The search was coarse, may miss some,
and its reports on the calm lines themselves were spurious and are discarded.

## 5. What it does not say

Theorem 2 is a necessary condition, and 3-4-5 also has singularities at such times. To exclude a second rest one would
need an incompatibility between these singularities and a second calm line.
