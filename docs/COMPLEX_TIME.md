# Complex time: calm lines and a theorem from Picard

December 22, 2026. By Claude, from Greg Laughlin's remark "a clock cannot tell complex time".
**Sections 1-3 are analytic arguments, reviewed by GPT-6.3 Astra (`data/complex_time/astra_review.md`)
and repaired from that review; no human review; novelty not checked. Section 4 is ordinary numerics
except where stated. Nothing here excludes periodic orbits.**

The first version assumed that no 1/sqrt(m_k) is the sum of the other two, and used Fermat's theorem on
t^4-s^4=a^2 to show that whole-number triangles satisfy this. Astra's shorter ending of the proof removes
the assumption, so **Fermat's theorem is no longer needed**. The first proof of Theorem 2 was also
incomplete, because it did not say which branch of the solution was meant.

**Prior work (literature check, December 23, 2026).** Theorem 1 is not new in substance. A. V. Belyaev, "On the entire and
finite valued solutions of the three-body problem", Theoretical and Applied Mechanics 43:2 (2016), 229-253
(https://mathnet.ru/eng/tam15), states in its abstract that all entire and finite-valued solutions are among those of Euler and
Lagrange, which is stronger. See also his 2011 paper in Carpathian Math. Publ. 3:2, 18-35. Only a search summary of the abstracts has been read
so far, not the papers. The proof below was found independently and is short. No source was found for the
statements about a second rest in Section 3, but the search was brief and Theorem 2 follows easily from Theorem 1.

## 1. Calm lines

A solution released from rest is even in t with real Taylor coefficients, so x(i tau) is real, and
d^2x/dtau^2 = -(gravitational acceleration): the same bodies released from rest under repulsion.
Energy conservation bounds the repulsive potential by U0, so no two bodies approach closely and the
solution exists for all real tau. The imaginary axis is a line of regular, real motion.
If the solution rests again at T it is even about T, and Re t=T is a second such line.

## 2. No release is regular at all complex times

**Theorem 1.** Let three positive masses be released from rest at a noncollinear triangle. Then the
solution does not extend to an entire function of t.

*Proof.* Suppose it does. Put d_ij=x_j-x_i, zeta=d_x+i d_y, eta=d_x-i d_y, so r_ij^2=zeta_ij eta_ij,
with zeta_12+zeta_23=zeta_13 and the same for eta. None vanishes identically. The roots r_ij are continued
from release along paths avoiding the zeros of the r_ij^2; the equations of motion persist.

*Zeros are shared.* At a zero t* of some r_ij^2 let a,b be the orders of zeta_ij, eta_ij, so a+b>0.
The two components of d_ij/r_ij^3 have orders -(a+3b)/2 and -(3a+b)/2, both negative, while all accelerations
are bounded near t*. A body with just one vanishing pair is therefore impossible, so all three pairs
vanish. At each body the two leading terms must cancel in each component, so their orders agree. These
orders determine (a,b), so (a,b) is the same for all three pairs.

*Picard.* Hence R=zeta_12/zeta_13 has a finite nonzero limit at every zero of zeta_13, and so has
1-R=zeta_23/zeta_13. So R is entire and omits 0 and 1. By Picard's little theorem it is constant. The same
holds for eta. So the shape is constant for real t. With zero angular momentum the triangle does not
rotate, so the release is a noncollinear central configuration, which is Lagrange's equilateral triangle.
That collapses to a collision at a finite real time, a contradiction. QED

## 3. What a second rest requires

**Theorem 2.** Suppose the solution is collision-free on [0,T] and rests at T>0. Let h be the largest
height for which the real solution extends to a single holomorphic function on |Im t|<h. Then
0<h<infinity, and there is x with 0<x<T such that this function has no holomorphic extension to
a neighborhood of x+ih.

*Proof.* Reflection about both rests makes the real solution regular with period 2T, so h>0 by
compactness. If h were infinite the solution would be entire, against Theorem 1. If every point of Im t=h had an
extension, those on overlapping disks would agree, and with periodicity and conjugation h could be increased. So
some boundary point has none. The points above 0 and T are regular, because they lie on calm lines.
Periodicity and evenness move the bad point to one with 0<x<T. QED

**Two calm lines never match directly.** Under repulsion the bodies separate as X(s)=As+B log s+C+o(1), with A
not zero. Continue the calm line Re t=0 up to iY and then across to T+iY. This gives X(Y)-iTA+O(1/Y), which is
not real. The calm line Re t=T is real at the same point. So for large Y the two continuations always
differ, and the strip between the lines carries more than one branch. This is a second proof that
something singular lies between two rests. It is a property of every second rest, not a contradiction.

**Action.** Around the rectangle 0, iY, T+iY, T, continued as above, the real part of the action tends to
4 U0 T in absolute value. The solution returns on a different branch, so it need not vanish.

## 4. Numerics

For the periodic orbit at k=1.020257362, B=0.538079307 of `POWER_LAW_CENSUS.md` (masses are sides to the power k),
the line Re t=T=1.342430 is real to about 5e-7 out to tau=10, consistent with the accuracy of the listed
parameters. Candidate singularities were found near t=0.647+0.025i and 0.771+0.002i. For
3-4-5 with hypotenuse 1 they appear near 0.604+0.028i and 0.760+0.001i. The search was coarse, may miss some,
and its reports on the calm lines themselves were spurious and are discarded. These are candidates, not certified.

One singularity of 3-4-5 is certified, by Astra's integer-arithmetic verifier `scripts/complex_time/verify.py` (rerun) and
an analytic argument in the review: a square-root branch point beside the close pass near t=0.376, where only
the squared distance between masses 4 and 5 vanishes. My independent ordinary numerics (`ct_check.py`) place it at
0.375869+0.000060i. One loop changes the motion, and two loops restore it to 3e-13. The same script confirms
the mismatch formula above. The verifier also excludes a second rest for 20-21-29, which was already
known from `ISO_WINDOW_INTERVAL.md`.

## 5. What it does not say

These are necessary conditions, and 3-4-5 has complex singularities too. Neither Astra nor Claude found a
condition of this kind that a whole-number triangle violates. Any such condition must be met by
the periodic orbits proved near 92.12 and 88.80 degrees, so it must use the right angle or the
whole numbers exactly; nothing in this note does.
