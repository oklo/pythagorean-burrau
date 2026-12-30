# Proof ledger

Current claim-level index, reviewed September 6, 2026. The expanded historical
ledger is preserved in `../archive/history/guides/PROOF_LEDGER.md`; it contains
superseded statuses and must not be used as the current authority. Detailed
identities remain in their original proof notes and regression tests.

Evidence levels are distinct: **PROVED ANALYTICALLY**, **EXACT SYMBOLIC
IDENTITY**, **PROVED BY COMPUTER-ASSISTED ARGUMENT**, **COMPUTER-ASSISTED
THEOREM CANDIDATE**, **ORDINARY NUMERICAL EVIDENCE**, **OPEN**, and
**DISPROVED**. A conditional lemma is not a proof that its hypotheses hold.

| Claim | Evidence | Supporting record and limitation |
| --- | --- | --- |
| Integer and stronger real nonperiodicity conjectures | OPEN | [Conjecture](CONJECTURE.md), [obligations](PROOF_OBLIGATIONS.md). |
| Simultaneous mass/length scaling; primitive reduction; rational Euclid parameter and leg swap | PROVED ANALYTICALLY / EXACT SYMBOLIC IDENTITY | [Exact problem](CONJECTURE.md), `tests/test_reductions.py`. |
| Collision-free free fall is periodic iff it reaches a second brake | PROVED ANALYTICALLY | [Exact problem](CONJECTURE.md); labelled inertial return, no collision continuation. |
| Hopf residual is complete at zero total momentum/angular momentum | PROVED ANALYTICALLY | [Brake map](BRAKE_MAP.md); covers syzygy and Jacobi degeneracies away from collision. |
| Every brake has `K=0`, `U=U0`, `I''=-2U0<0`, and brake-event separation bounds | PROVED ANALYTICALLY | [Event reduction](FABLE_EVENT_REDUCTION.md). No all-time separation lower bound follows. |
| Reduced kinetic energy, torque identities, and shape/event factorizations | EXACT SYMBOLIC IDENTITY | [Reduced system](REDUCED_SYSTEM.md), [exact reductions](EXACT_REDUCTIONS.md); chart hypotheses apply. |
| Ordered-cone gravitational signs and threshold inequalities | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Exact reductions](EXACT_REDUCTIONS.md); exact Bernstein algebra, not a theorem of trajectory confinement. |
| Conditional forced-lag positivity with a nonnegative terminal weighted liminf | PROVED ANALYTICALLY | [Corrected lemma](FORCED_LAG_ENDPOINT_CORRECTION.md); the terminal hypothesis remains OPEN for the full family, but the first-arc conclusion it was meant to deliver now follows unconditionally from Theorem A of the [reversal structure](SYZYGY_REVERSAL_STRUCTURE.md). |
| One forcing switch plus unweighted terminal `w=0` suffices | DISPROVED | Exact scalar counterexample in [the correction](FORCED_LAG_ENDPOINT_CORRECTION.md) and `tests/test_forced_lag_endpoint.py`. |
| No second brake at or before the first syzygy, for every real `u` and every noncollinear brake initial condition (any masses) | PROVED ANALYTICALLY (uses Montgomery 2002) | [Reversal structure](SYZYGY_REVERSAL_STRUCTURE.md), Theorem A; closes the first-arc objective of P1a unconditionally. |
| A second brake forces a stutter (equal adjacent syzygy letters), a palindromic itinerary, and sits at the unique `z`-extremum of its arc; brakes are the fixed points of the involution `R∘P` on the syzygy section | PROVED ANALYTICALLY | [Reversal structure](SYZYGY_REVERSAL_STRUCTURE.md), Theorems B–D; a necessary condition, not an exclusion of later brakes. |
| Global landscape scan, near-brake refinement, and mass–side periodic atlas (17 orbits, smallest right-angle defect `−3.3e-6`) | ORDINARY NUMERICAL EVIDENCE | [Reversal structure](SYZYGY_REVERSAL_STRUCTURE.md), `data/mass_side_periodic_atlas.json`, `scripts/landscape/`; no interval validation, all defects nonzero. |
| First positive inertia maximum is not a brake on `[0.29,0.29002]` | PROVED BY COMPUTER-ASSISTED ARGUMENT | [First-maximum certificate](MIDDLE_FIRST_MAXIMUM_INTERVAL.md); later maxima not covered. |
| All-time nonperiodicity on `[0.29,0.2900000101]` | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Middle interval](FABLE_MIDDLE_INTERVAL_NONPERIODICITY.md); 100-tile archive plus initial tile and terminal theorem. |
| All-time nonperiodicity on the prompt-ejection window `[0.3916,0.4094]` and its leg-exchange mirror `[0.419044,0.437195]` (about 3.9% of all primitive triples by hypotenuse, incl. (20,21,29)) | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Window record](ISO_WINDOW_INTERVAL.md); 25,900 gap-free tiles, audited and cross-replayed; `data/fable/iso_window/`. |
| Wider affine cover `[0.29,0.290002]` | COMPUTER-ASSISTED THEOREM CANDIDATE | [Affine graph](AFFINE_REMAINDER_GRAPH.md); independent inclusion-algebra review remains the promotion gate. |
| Punctured near-isosceles nonperiodicity | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Endpoint analysis](ISOSCELES_SYZYGY_THRESHOLD.md); existential cutoff and classical collision alternative. |
| Right angle at the small vertex: `X·G = a|X|²` exactly at launch, hence thin Pythagorean first encounters miss by `O(ε¹¹)` where generic apex angles give `O(ε⁹)` | EXACT SYMBOLIC IDENTITY / PROVED ANALYTICALLY | [Thin-limit right angle](THIN_LIMIT_RIGHT_ANGLE.md); reproduces the constant `225π²/16384` of the existing fifth-order computation. |
| First thin-triangle encounter and full incoming matching | PROVED ANALYTICALLY / EXACT SYMBOLIC IDENTITY | [Regularization](SKINNY_REGULARIZATION.md), [incoming tail](INCOMING_TAIL.md); controlled asymptotics, not immediate escape. |
| Restricted transversality and escape arcs | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Transversality](COMPUTER_ASSISTED_TRANSVERSALITY.md), [scattering](COMPUTER_ASSISTED_TRANSVERSE_SCATTERING.md). |
| Infinitely many thin windows; positive lower density within `(4n²−1,4n,4n²+1)` | PROVED ANALYTICALLY with computer-assisted ingredients | [Explicit family](EXPLICIT_SKINNY_FAMILY.md); density by `n`, not all primitive triples. |
| For each fixed integer `l` and all sufficiently large `m`, the triple `(a²−1,2a,a²+1)` with `a=2m²+l` is nonperiodic; also uniformly for `l²≤δm`. Thresholds not computed | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Square family](SQUARE_FAMILY.md), December 22, 2026; eight limiting orbits certified by CAPD and by a separate Python interval integrator, three AI reviews, no human expert review. |
| For every positive integer `m≡2,4,5,7 (mod 8)`, the triple `(4m⁴−1,4m²,4m⁴+1)` is nonperiodic; no exceptions and no unspecified threshold | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Explicit square family](SQUARE_FAMILY_EXPLICIT.md), December 23, 2026; AI-reviewed and verified again by separate integrators without CAPD; `m=2`, the triple (16,63,65), ends in an exchange with the body of mass 63 escaping; no human review. |
| Lower density at least 103/200 of the triples `(4n²−1,4n,4n²+1)` is nonperiodic, and likewise of all primitive triples in shrinking thin regions; for each fixed `J`, density one has no period with at most `J` passages before the half-period, with no time limit | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Zero-energy phases](ZERO_ENERGY_PHASES.md), December 25, 2026; proofs by GPT-6.3 Astra, reviewed in a separate Astra session; both escape windows verified again with CAPD; no human review. |
| In the limiting zero-energy problem, arrivals whose excursions eventually all exceed some fixed height have length zero; for each fixed `J`, density one of the thin triples has no period with at most `J` short, low excursions before the half-period. Whether almost every zero-energy arrival escapes is OPEN | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Trapped arrivals](ZERO_ENERGY_STABLE_CURVES.md), December 25, 2026; proofs by GPT-6.3 Astra, refereed in a separate Astra session; no human review. |
| There is `b_0>0` such that, among primitive triples with short side less than `b_0` times the hypotenuse, at most `O_eta(X^(1/12+eta))` with hypotenuse at most `X` have a period with exactly one passage before the half-period, with no time limit | PROVED BY COMPUTER-ASSISTED ARGUMENT | [One passage](ONE_PASSAGE_RIGIDITY.md), December 27, 2026; no value of `b_0`; proof by GPT-6.3 Astra, refereed in a separate Astra session; no human review. |
| No sufficiently thin real right triangle has a period with no passage before the half-period. With exactly one passage, and no time limit, a period requires a clock phase within `O(b^(1/6))` of the first-fall triple-collision phase | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Sideways motion](SIDEWAYS_MOTION.md), December 25, 2026; existential thresholds; proofs by GPT-6.3 Astra, refereed in a separate Astra session; no human review. |
| Two classical periodic mass–side brake orbits, angles about 92.1236° and 88.8040°, neither right nor isosceles | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Thin pair](THIN_PAIR_PROOF.md), December 22, 2026; interval Krawczyk inclusions and full separation audits, replayed at 170 bits, agent-reviewed, no human expert review. Not on the right-angle curve; settles neither conjecture. |
| Uniform first-turn angular-momentum exclusion | PROVED ANALYTICALLY with computer-assisted ingredients | [Outgoing angular momentum](OUTGOING_ANGULAR_MOMENTUM.md); not all subsequent turns. |
| Local planar collision roots, joint scaling, finite-mass collision/escape neighborhoods | PROVED ANALYTICALLY / PROVED BY COMPUTER-ASSISTED ARGUMENT | [Joint scaling](FINITE_B_TRIPLE_JOINT_BLOWUP.md), [collision records](COMPUTER_ASSISTED_PLANAR_THIRD_FOURTH_COLLISION_ROOTS.md), paper Section 7. Local classification only. |
| Infinitely many exact real tied collision parameters | PROVED ANALYTICALLY with computer-assisted ingredients | [Real collision sampling](REAL_COLLISION_SAMPLING.md); rationality is not established. |
| Point certificates for (7,24,25), (9,40,41), (36,77,85) at `u=1/7, 1/9, 2/9` | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Small triples](SMALL_TRIPLE_CERTIFICATES.md); `data/fable/point_certs/`; native CAPD, pair-{1,3} LC chart, replayed at a second order/tolerance. |
| Five named primitive point exclusions already in the main ledger | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Point records](FABLE_TRIPLE_CERTIFICATES.md); preserve exact parameters and archived accepted logs. |
| Classical 3–4–5 problem `u=1/3`, (12,35,37) `u=1/6`, (39,80,89) `u=3/13`, (5,12,13) `u=1/5`, (8,15,17) `u=1/4`, and the thin triples (99,20,101), (143,24,145), (195,28,197), (285,68,293), (357,76,365), (437,84,445), (525,92,533), (621,100,629) | PROVED BY COMPUTER-ASSISTED ARGUMENT | [Small triples](SMALL_TRIPLE_CERTIFICATES.md); multiprecision `window_lc_capd`, logs in `data/fable/point_certs/`; all three replayed at other precisions, orders, and tolerances. |
| Recovered historical `u=1/3` and `u=5/14` point-run claims | COMPUTER-ASSISTED THEOREM CANDIDATE (superseded for `u=1/3` by the row above) | [Recovered-record assessment](FABLE_BURRAU_THEOREM.md); terminal PASS is recorded, but audited provenance/replay is not completed. |
| Six mass–side periodic candidates, including F30 | ORDINARY NUMERICAL EVIDENCE | [Campaign](PERIODIC_CONSTRUCTION_REPORT_2026-09-05.md); no interval root proof, all right defects nonzero. |
| Exact tied-right second brake or integer periodic counterexample | OPEN; none found | [Construction campaign](PERIODIC_CONSTRUCTION_REPORT_2026-09-05.md). |
| Codimension, reflection conditions, rank-four caveat, and syzygy itinerary obstruction | PROVED ANALYTICALLY | [Symmetry audit](PERIODIC_SYMMETRY_AUDIT.md); does not establish transversality or a connecting periodic branch. |

## Promotion rule

A numerical root needs a complete residual, validated existence, collision-free
flow enclosure, and the exact launch constraints. An integer counterexample
also needs a rational parameter, not a decimal fit. An exclusion theorem needs
its quantified domain and control of all remaining times. A certificate log
needs an identified verifier, trusted rounding/dependencies, correct enclosure
and chart logic, and a reproducible output. Record the unresolved parts rather
than inferring them from a PASS token or a small numerical residual.
