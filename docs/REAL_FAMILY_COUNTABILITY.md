# Intervals of real periodic parameters: a structural exclusion route

December 22, 2026. **Status: analytic proof, checked by one separate
model review (no fatal gap; repairs below incorporated); no human expert review yet.
The enumeration in Section 6 is ORDINARY NUMERICAL EVIDENCE.** Nothing here
settles the real or the integer conjecture. No ledger entry has been promoted.

Obligation: `IFT_EXCLUSION_2026-09-16.md` proves P = (open) ∪ (countable) for
the real periodic set P. Goal: show the open part is empty, so that all but
countably many real right triangles are nonperiodic. Isolated periodic
parameters, rational ones included, would remain possible.

## 1. Setting

Masses `m=(2u,1-u²,1+u²)`, opposite sides equal to masses, release from rest,
`0<u<1`; `U0(u)` is the initial potential, energy `-U0`, angular momentum 0.
*Regularized* solutions continue through binary collisions (Levi-Civita); they
are analytic in time and parameters and stop only at triple collision. A
*branch* is an analytic `T(u)>0` on an open interval with the regularized
solution free of triple collision on `[0,T(u)]` and at rest at `T(u)`.
Each interval in P carries a branch. Let `J=(α,β)` be a maximal extension of one.

## 2. The period is log-Lipschitz

**Lemma 1.** With `κ=max|m_i'/m_i|`, `|T'/T| ≤ (5κ+3|U0'/U0|)/2` on J.

*Proof.* Binary collisions occur on J only at isolated u, or at every u: near a
collision `w·w'=0` has an analytic solution `σ(u)` (its derivative is `|w'|²>0`),
and `|w(u,σ(u))|²` is analytic. Since J contains a classical interval, they are
isolated; T is analytic, so it is enough to work at classical u. Let
`A=∫₀ᵀ(K+U)dt`. Both ends are at rest, so boundary terms vanish and
`A'=U0 T'+∫(∂_uK+∂_uU)`, derivatives taken at fixed positions and velocities.
`I''=4K-2U` and `I'(0)=I'(T)=0` give `∫K=U0T`, `∫U=2U0T`, `A=3U0T`. Hence
`2U0T'+3U0'T=∫(∂_uK+∂_uU)`, and the right side is at most `κU0T+4κU0T`. ∎

So T has a finite positive limit T* at any end β in (0,1).

**Lemma 2.** If β is in (0,1), the regularized solution at β has a triple collision
in `(0,T*)`.

*Proof.* Otherwise continuity gives a rest point at T*, where `I''=-2U0≠0`; the
analytic root `T(u)` and the brake residual extend past β, and the residual
vanishes on one side, hence on both, contradicting maximality. The collision
is not at T*: rest points have separations at least `m_im_j/U0`, and
`I''≥-2U0` gives `I(t)≥I(T)-U0(T-t)²`. ∎

## 3. The syzygy count is constant

Let `N(u)` count zeros of the oriented area on `[0,T(u)]` in regularized time,
with multiplicity. **Lemma 3.** N is finite and constant on J.

*Proof.* Rest points are noncollinear (a collinear rest point stays collinear).
Noncollision syzygies are simple zeros. At a binary collision with inner
Levi-Civita variable w and outer vector ρ of argument φ, the area is a positive
multiple of `Im(w²e^{-iφ})=2 Re(we^{-iφ/2}) Im(we^{-iφ/2})`. Each factor has
derivative nonzero unless `w'²` is parallel to ρ. Inner angular momentum
vanishes at collision, so zero total angular momentum gives `ρ×ρ'=0`; a parallel
`w'²` would make the whole motion collinear. So every zero is simple or a product
of two persistent simple zeros, and none crosses the ends. ∎

## 4. What a triple collision at the end of J must look like

Use McGehee variables `r=√I`, `v=r^{1/2}r'`, shape s, `Ũ=√I U`, `dt=r^{3/2}dτ`. On the
collision manifold `v'=|s'|²/2 ≥ 0`; rest points are central configurations c
with `v=±√(2Ũ(c))`. Lagrange points minimize Ũ. Put `v_L=√(2Ũ(L))`.

**Lemma 4 (exact rational interval arithmetic).** For every u in [0,0.4143], and
by leg exchange every u in (0,1), all three Euler points spiral transversally:
`(Ũ/2)+4μ<0`, with μ the transverse Hessian eigenvalue of Ũ. Equivalently
`Σ(m_i+m_j)/r_ij³ > (17/8)λ` for each collinear central configuration with
multiplier λ (`euler_spiral_exact.py`).

**Theorem 1.** If β in (0,1) is an end of J (α is identical), then the first triple collision of the
solution at β is asymptotic to a Lagrange point, and the regularized collision manifold
for the masses at β has a heteroclinic orbit from an incoming Lagrange point
(`v=-v_L`) to an outgoing one (`v=+v_L`). Physically: a zero-energy,
zero-angular-momentum solution, parabolic with equilateral limit shape in both
time directions, regularized at binary collisions.

*Proof.* (a) Near an Euler point Montgomery's equation `(f z')'=-qz` becomes
`z''+(v/2+o(1))z'+(-μ+o(1))z=0`, oscillatory by Lemma 4 and Sturm comparison.
A solution converging to an Euler point has infinitely many syzygies before the
collision time; simple zeros persist, so `N(u)→∞` as u→β, contradicting Lemma 3.
The limit is therefore Lagrange. (b) For u in J near β the solution is not on the
stable set of this rest point, so it leaves a neighborhood along the unstable
manifold, which lies in the collision manifold. A subsequence of exit points
converges to a point of a nonconstant orbit γ there. v increases along γ, from
`-v_L`. (c) Suppose v is unbounded on γ. Lift γ to a zero-energy solution
and put `R=√I`. When v is large, `Ũ≥v²/2` makes one pair tight, `r≤CR/v²`. Zero
energy gives inner energy `e≤C/R`, so `|r r'|≤C√R/v`; with `RR'=v√R` this gives
`ρ'≥cv/√R`, and zero energy again gives `e≤-cv²/R`. In the terminal escape lemma take
`η=|e|/2`: its radius is at most `CR/v²`, its δ is at least `cv²/R`, and its tidal term
is at most `C/(v²R)`, so all hypotheses hold strictly at a finite noncollision point.
They are scale invariant, open, and do not involve total energy. Members of J near β
enter the same cone and escape (the lemma's bootstrap passes through inner
collisions), contradicting regularized 2T-periodicity. (d) Otherwise v is bounded; that part of the regularized collision manifold is
compact, v is constant on the ω-limit set, and central configurations are isolated,
so γ converges to a rest point
with `v>-v_L`, hence to an outgoing one. If it is Euler, members of J spend
unbounded τ-time near it and N is unbounded as in (a). So it is Lagrange. ∎

**Corollary.** Let S be the set of u whose masses admit such a connection. Let
`c<c'` be parameters whose *regularized* solutions provably have no triple collision
and reach the terminal escape cone. If (c,c') contains at most one point of S, then
P∩(c,c') is countable.

*Proof.* Otherwise the open part of P meets (c,c'), giving a maximal J. J contains
neither c nor c', whose solutions are not periodic, so J lies in (c,c'). It does not
end at c or c' either, since Lemma 2 would put a triple collision there. By Theorem 1
its two ends are distinct points of S in (c,c'), a contradiction. ∎

Leg exchange `φ(u)=(1-u)/(1+u)` preserves S, P and certified escapes. No infinite-time
integration of the tied family enters S; that is the gain.

## 5. Review record and remaining points

The review rederived Lemmas 1-4, Theorem 1 and the Corollary. It supplied the argument
now used in 4(c), the compactness step in 4(d) and the Corollary's proof. The Euler
root is unique by Descartes' rule applied to Euler's quintic; the script proves the
inequality wherever a root can lie. S is not shown to be discrete, and is not needed
to be. Each certificate used as c or c' must be checked to enclose the regularized flow
with unselected pairs separated. Human expert review is still wanted.

Related literature, found by search but not yet read: Simó and Susín on equilibrium
connections in the planar triple collision manifold (compare Section 6); Moeckel,
Montgomery and Sánchez Morgado, arXiv 1705.00723, on the spiraling mass region.

## 6. Numerical enumeration of S (ORDINARY NUMERICAL EVIDENCE)

`lagrange_flow.c` starts on the unstable circle of the incoming Lagrange point and
follows the globally regularized flow to `v=κv_L`, reporting the two unstable
coordinates F and stable coordinates P at the outgoing point. A connection needs
F=0 *and* P→0 as κ→1; F=0 alone gave spurious roots (near u=0.092, 0.130, 0.229).

| u | syzygies | remark |
| --- | --- | --- |
| ≈0.08797 | 6 and 7 | tight pair, not separated reliably |
| ≈0.12155 | 5 (6 expected) | second member unresolved |
| 0.178000 | 4 | through a {2,3} collision |
| 0.189951, 0.190040 | 5, 4 | |

On the grids used, none was seen in `[0.191,√2-1]`. Below u=1/14 further
connections occur and may accumulate at 0. In double precision u=2/11 and u=0.19
escape and would separate the last three gaps; neither is certified.

Checks: the identity in Lemma 1 agrees to ten digits at four F30 family members
(`check_period_identity.py`); regularized and unregularized integrators agree to
about five digits; Lemma 4's criterion matches finite differences.

## 7. Validated computation: not done

`lagconn_capd_wip.cpp` encloses the unstable manifold by a cone condition and
transports it until `v>v_L`. Isolated boxes of width about 1e-8 in u and 1e-7 in
`θ/2π` pass at u=0.33; wider ones fail. **It covers no parameter interval.** The
loss is amplification from the very small starting radius. Next: a validated
high-order parametrization of the unstable manifold at radius about 0.1. First
target: no connection for `u∈[1/5,√2-1]`. By leg exchange this covers `[1/5,2/3]`, and
the Corollary with `c=1/5`, `c'=2/3` would give countability there.
