# Near-rests of thin right triangles

December 22, 2026. Notation as in `EXPLICIT_SKINNY_FAMILY.md`: masses and sides
`(A,B,1)`, `A^2+B^2=1`, `B` small. K is kinetic energy, U0 the launch value of the
potential. **Neither conjecture is settled here.** No author other than Claude has
checked Section 1.

## 1. Corollary: no uniform kinetic-energy gap

Status: analytic deduction from two existing repository theorems; not yet independently
reviewed, and not entered in `PROOF_LEDGER.md`.

**Corollary.** For every `delta>0`, all but finitely many members of an infinite sequence
of primitive integer triples `(4n^2-1,4n,4n^2+1)` satisfy one of these:

1. the solution has a classical collision (so it is not periodic); or
2. at some later time, after the light body has crossed between the heavy pair,
   `K < delta U0`.

*Proof.* Theorem 2 of `CAPTURED_TURN_MAP.md` gives a brake state of the restricted flow at
its first outer turn: heavy pair at apocentre `r=1`, light body at height `h>0`, all
velocities zero. Theorem 3 of `EXPLICIT_SKINNY_FAMILY.md` gives infinitely many of these
triples whose incoming phases converge to that resonance, and shows that, unless a
classical collision comes first, the scaled velocities at the turn tend to zero. With
`X=BR`, `Y=BZ`, `t=t_*+B^(3/2) theta`,

    K = (1/B) [ (1/2) (A/(A+1)) |R'|^2 + (1/2) (B(A+1)/(A+B+1)) |Z'|^2 ] = o(1/B),
    U0 = AB + A/B + B/A = (1+o(1))/B.

Hence K/U0 -> 0. QED

The K here is relative to U0; it need not tend to zero in physical units. The near-rest
shape is close to isosceles with height about `hB`, so it is not a return to the launch.

**Consequence.** A proof of the integer conjecture cannot rest only on a bound
`K >= delta U0` at later times with one `delta` for all triples, unless it separately
shows that these sequences collide. Any energy-gap argument must let the gap shrink.

## 2. Where the exact rests lie

Status: ORDINARY NUMERICAL EVIDENCE (double precision, no enclosures).

- Restricted rest heights from an independent integration: 1.169875, 2.289656, 3.132754,
  3.862547, agreeing with `FINITE_B_TURN_RESONANCE.md`. Full three-body turns approach
  them: 1.193 and 2.317 at B=0.0125. (`limit_heights.py`, `thinfit.py`)
- Impose zero radial velocity for both Jacobi vectors. This selects separate values of B.
  The remaining residual is the pair spin l13. On the second branch it changes sign
  between B=0.03682781313 and B=0.03718014821 (interpolated zero near B=0.0371).
  (`cross.py`)
- The limit coefficients C_1>0, C_2<0 tabulated in `FINITE_B_TURN_RESONANCE.md` do not
  exclude this: the sign change is at finite B.
- Vary the angle opposite the side of length 1, keeping masses equal to sides. Spin
  vanishes on the isosceles family, as it must. A second zero is also seen, at angle
  about 92.12 degrees for the timing solution that has B=0.036828 at 90 degrees, and
  about 88.83 degrees for the next one. The second family therefore passes the right
  angle between two consecutive discrete members. (`map_angle.py`)

So the sign change does **not** give a right-triangle solution by continuity: the
quantity that would have to vary continuously is a discrete index.

`solve_angle.py` caps its Newton steps and did not converge; it is kept only because
`map_angle.py` imports its evaluation function.

## 3. Integer examples

First outer turn, ordinary double precision (`integer_near_rest.py`, `cf_near_rest.py`):
(143,24,145) has K/U0=8.97e-4. (43263,416,43265) has K/U0 about 6e-5, where two
tolerances differ by 30 percent. These are near-rests, not candidates for periodicity.

Compile: `cc -O3 -ffast-math -fno-finite-math-only -o thin thin.c -lm`. The scripts also
expect `th_1e-14`, the same source with `tol=1e-14`, compiled with `-O2`.

Convergents of the parameter of the deepest branch-2 near-rest give closer triples:
(8119691,302100,8125309) has K/U0=3.5e-6 and (880775785,32770032,881385193) has about
8e-11. Along further convergents l13/B^2 levels off near 4.6e-5, not at zero, so in this
double-precision computation the underlying real parameter is not an exact brake.

## 4. Is there a spike of exact rests at 90 degrees?

Status: ORDINARY NUMERICAL EVIDENCE; negative result. (`spin_density.py`)

At turns 1-6 with 0.15<B<0.70, solve the two radial timing conditions and record the
remaining residual sqrt(K/U0). An identity peculiar to the right angle should give an
excess at zero.

| angle | candidates | resolved | below 0.1 | below 0.03 | below 0.01 | below 0.003 |
| --- | --- | --- | --- | --- | --- | --- |
| 89 | 2112 | 668 | 136 | 59 | 45 | 35 |
| 90 | 2163 | 664 | 182 | 58 | 43 | 37 |
| 91 | 2155 | 659 | 198 | 66 | 49 | 35 |

There is no excess at 90 degrees; the concentration at small values occurs at all three
angles. A time cap left about two thirds of candidates unresolved, chiefly those with
larger B in each subinterval, so the sample is incomplete and not random.

**Superseded, December 22, 2026.** The fixed launch grid used here also stepped over
solutions. See `POWER_LAW_CENSUS.md` for the adaptive census; its conclusion is the same.
