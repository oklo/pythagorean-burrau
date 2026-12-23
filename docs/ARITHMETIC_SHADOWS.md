# Arithmetic shadows of the Pythagorean release

December 22, 2026. By Claude, prompted by Greg Laughlin's request for an exact symmetry special to
whole numbers. **Sections 2 and 4 give elementary proofs and exact finite computations.
Sections 1-5 reviewed by GPT-6.3 Astra (`data/arithmetic_shadows/astra_review.md`), whose corrections
are included; no human review; novelty not checked. Nothing here excludes periodic orbits.**

## 1. Integrality

For masses a,b,c equal to the opposite sides of a whole-number right triangle, the coordinates,
masses and inverse distances at release lie in Z[1/(abc)]. The equations are polynomial in
positions, velocities and inverse distances, so every time derivative at release lies there too.
For a prime p not dividing 2abc the derivatives reduce mod p, and depend only on the shape
parameter u mod p (up to scaling, a=2u, b=1-u^2, c=1+u^2). A finite check at one p therefore
concerns every triple with p not dividing abc.

## 2. A criterion

Odd derivatives of position vanish at release. Let D_n be the vector of nth derivatives of the
relative coordinates at release.

**Proposition.** Let p be prime, not dividing 2abc. Suppose every two relative coordinates f,g
satisfy, along the orbit, a nonzero polynomial relation over Q of degree at most d, with 2d<p.
Then D_(p+1) is parallel to D_2 mod p.

*Proof.* Suppose for some f,g the pairs (f_2,g_2) and (f_(p+1),g_(p+1)) are independent mod p.
Subtract the values at release and take the relation primitive over Z_(p); its reduction F is
nonzero of degree at most d. Write the Taylor series with divided powers t^[n], reduce mod p, and
drop the ideal of t^[n] with n>=p^2. With T=t^[p] the quotient is F_p[t,T]/(t^p,T^p), and
t^[i+pj] is a unit times t^i T^j for 0<=i,j<p. Since n=i+pj is even and p is odd, i+j is even. So
f and g start in total degree 2, with quadratic parts f_2 t^2/2+f_(p+1) tT+(...)T^2, and likewise
for g. By assumption these forms are linearly independent. If e<=d is the lowest degree in F, the
part of F(f,g) in total degree 2e is F_e at the two quadratic parts. Over the algebraic closure
F_e is a product of linear forms, so this is a product of nonzero quadratic forms, hence nonzero
in F_p[t,T]. Its degree 2e is less than p, so it survives in the quotient, a contradiction. QED

## 3. Computation

`scripts/arithmetic_shadows/shadow.cpp`, all primes 7<=p<=229 and all admissible u mod p with
u != 0,1,-1 and u^2 != -1: 4924 shadows. D_(p+1) is parallel to D_2 in exactly one, p=7, u=3, where
the two legs agree mod 7. The triple 5-12-13 is of this kind. Controls that lie on algebraic
curves, the equilateral release and two-body falls, are parallel in every case tried.
`check_rational.py` agrees for five triples and primes up to 37, computing with exact fractions.

**Corollary.** For any Pythagorean triple and any prime 11<=p<=229 not dividing abc, its orbit does
not satisfy polynomial relations of degree at most (p-1)/2 between every two relative coordinates.

## 4. A stronger form

Total angular momentum is zero, so to first order the shape is all that moves. Let W_j be the
linear part of the (p^j+1)st derivative of the three squared distances at release: twice the inner
product of each side vector with the (p^j+1)st derivative of that side vector, mod p.

**Proposition 2.** Let p be prime, not dividing 2abc. If W_0, W_1, W_2 are independent mod p, then the
three squared distances satisfy, along the orbit, no nonzero polynomial relation over Q of degree
d<p/2.

*Proof.* As before, now with T_1=t^[p], T_2=t^[p^2], in the quotient by t^[n], n>=p^3, which is
F_p[t,T_1,T_2] modulo pth powers. The parity argument again gives total degree at least 2. The
coordinates have no linear part, so the coefficients of t^2/2, tT_1, tT_2 in the squared distances
are W_0, W_1, W_2. The Jacobian of the three quadratic parts Q=(Q_1,Q_2,Q_3) at t=1, T_1=T_2=0 has
columns W_0, W_1, W_2, so it is nonzero and Q_1,Q_2,Q_3 are algebraically independent over F_p. If
F_e is the lowest form of a primitive relation, F_e(Q) is nonzero of degree 2e<p and survives. QED

`rank3.cpp`, primes 7<=p<=67, 496 shadows: rank 3 in 472. Of the 24 exceptions, 12 have equal legs
mod p; the other 12 are at p=19,37,47,53,59 and include 8-15-17 at p=19. (An earlier version named
3-4-5 there; it has rank 3 at every tested prime.) The equilateral
control has rank 1. Without passing to distances, the vectors D_(p^j+1) of the four relative
coordinates never exceeded rank 3 (`rank.cpp`, with p^3 included, 7<=p<=23). They cannot:
differentiating the angular momentum makes each of them satisfy one common linear equation.

So for each triple and each good p with rank 3, no low-degree equation confines the triangle's
shape. At every tested p from 11 to 67 this covers all triples in the listed residue classes.

## 5. The second rest

A stop is a release run backward, so a stopping triangle with rational sides would have shadows of
its own. This gives no contradiction by itself. Both ends have equal energy, but that condition has
infinitely many rational solutions: for masses 3,4,5 choose the sides r23,r13 rational and
solve 12/r12+20/r23+15/r13=769/60 for r12, which is then rational. Proposition 2 concerns relations
that hold along the whole orbit. It says nothing about an equation that holds only at the endpoints,
such as the energy equation at zero velocity, so it cannot be used to exclude or to limit those. Nothing
shows that the stopping triangle would be rational.

## 6. What this does and does not say

It rules out low-degree algebraic explanations of the motion, for whole families at once and
whatever the dynamics. It does not rule out periodic orbits, which are not expected to be algebraic.
It also suggests that this method alone cannot: reduction mod p sees polynomial relations, and
a second rest at a real time T is not one. Rank 3 for infinitely many p would remove the degree bound for a
given u; Section 7 removes it by another route.

## 7. Without a degree bound (Astra)

**Claim.** For every whole-number right triangle with masses equal to opposite sides, the three
squared distances are algebraically independent functions of time: no nonzero polynomial relation of
any degree holds along the orbit.

**Status: computer-assisted proof by GPT-6.3 Astra, given in full in `data/arithmetic_shadows/astra_review.md`,
item 6. Claude reran its interval certificate and checked the argument for the squared distances step by step,
including the program's formulas, and found no error. The review's further claim about pairs of coordinates was not
checked. No human review.**

Outline. Continue the release to imaginary time, where gravity is repulsive and the bodies fly
apart (compare `COMPLEX_TIME.md`, found separately). There positions grow like As+B log s+C. Keeping
the highest powers of log s at each order, the first correction to the leading shape has a logarithmic
branch that no polynomial relation can absorb, provided the final velocity triangle is not equilateral.
That last fact is proved by hand when the legs' ratio is at most 1/1024 and by interval arithmetic
in `scripts/arithmetic_shadows/escape.cpp` for ratios from 1/1024 to 1.

The review also gives a necessary condition: a second rest forces, modulo every large prime, a second
rest point on the reduction of the orbit's Zariski closure. No obstruction is known from it.
