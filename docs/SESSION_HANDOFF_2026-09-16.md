# Restart prompt — September 16, 2026

Resume with Greg Laughlin in `/Users/greglaughlin/Projects/pythagorean-burrau`,
branch `master`, remote `https://github.com/oklo/pythagorean-burrau.git`.
The sole objective is to prove the Pythagorean nonperiodicity conjecture or
establish an exact counterexample. Read `AGENTS.md`, then this file, then
`docs/STATUS.md`, `docs/RESEARCH_PLAN.md`, `docs/PROOF_LEDGER.md`, and the
five records this session produced:
`docs/SYZYGY_REVERSAL_STRUCTURE.md`, `docs/ISO_WINDOW_INTERVAL.md`,
`docs/SMALL_TRIPLE_CERTIFICATES.md`, `docs/THIN_LIMIT_RIGHT_ANGLE.md`,
`docs/COUNTEREXAMPLE_STRATEGY_2026-09-07.md`. Begin with a very brief status
acknowledgment and follow Greg's next request.

## Repository state

- Last commit of this session: `130e578` (pushed). All results below are
  committed; nothing of this session is unpushed.
- **Inspect `git status` first.** Later sessions have left uncommitted
  work in the tree (F30 continuation surface and movies, a 38-page
  `paper/main.pdf`, `docs/SESSION_HANDOFF_2026-10-21.md`,
  `docs/F30_TARGET_AND_BOUNDING.md`). Preserve it; do not commit or discard
  it without Greg. If a newer dated handoff exists, it supersedes the
  stopping point here but not the results.
- The reviewed PDF sent to Richard Montgomery on September 6 is archived
  unchanged at `paper/archive/main-2026-09-06-sent-to-montgomery.pdf`
  (SHA-256 `d2b50b01…`). Archive the current `main.pdf` the same way before
  any rebuild that follows a review round.
- Evidence labels are mandatory: PROVED ANALYTICALLY, EXACT SYMBOLIC
  IDENTITY, PROVED BY COMPUTER-ASSISTED ARGUMENT, COMPUTER-ASSISTED THEOREM
  CANDIDATE, ORDINARY NUMERICAL EVIDENCE, OPEN, DISPROVED. A certificate is
  promoted only with a stored PASS log and an independent replay at a
  different precision, Taylor order, and tolerance.

## Results established September 7–16

1. **Reversal theorems** (PROVED ANALYTICALLY, using Montgomery's 2002
   infinitely-many-syzygies theorem; `paper/sections/reversal.tex`).
   No second brake at or before the first syzygy, for every real `u` and
   every positive mass triple: a brake at `τ` makes the orbit `2τ`-periodic
   by reflection, and a syzygy-free bounded orbit is impossible. Any later
   brake is a *stutter* (the two adjacent syzygies share configuration with
   opposite velocities), sits at the unique extremum of Montgomery's
   normalized area `z` on its arc, and is a fixed point of the involution
   `R∘P` on the syzygy section. This closes the first-arc goal of the
   forced-lag route (P1a) unconditionally; the global gap is unchanged in
   substance but now has the form "exclude fixed points of `R∘P` along the
   tied syzygy curves".
2. **Window theorem** (PROVED BY COMPUTER-ASSISTED ARGUMENT). Every real
   `u ∈ [0.3916, 0.4094]`, and by leg exchange `[0.419044, 0.437195]`, is
   nonperiodic: 25,900 gap-free tiles (16,900 × 1e-6, 9,000 × 1e-7), audited
   from the logs alone and cross-replayed. About 3.906 % of all primitive
   triples by hypotenuse, including (20,21,29). Records in
   `data/fable/iso_window/`; driver `iso_window_lc_capd.cpp`, runner
   `scripts/run_iso_window_campaign.py`, auditor
   `scripts/audit_iso_window_campaign.py`. Keep these unchanged for
   provenance.
3. **Point certificates** (PROVED BY COMPUTER-ASSISTED ARGUMENT, each with
   an independent replay; logs in `data/fable/point_certs/`):
   (3,4,5) by a fresh 330-bit certificate independent of the unpromoted
   August log; (5,12,13); (8,15,17); (7,24,25); (9,40,41); (12,35,37);
   (36,77,85); (39,80,89); and the thin triples (99,20,101), (143,24,145),
   (195,28,197), (285,68,293), (357,76,365), (437,84,445), (525,92,533),
   (621,100,629), with selected-pair passages down to 6.5e-11. With
   (20,21,29) inside the window and (65,72,97) from the earlier programme,
   every primitive triple with hypotenuse below 90 is settled except
   (28,45,53), (11,60,61), (16,63,65), (33,56,65), (48,55,73), (13,84,85).
   Those are expected to be routine with the automatic driver (item 6).
4. **Thin-limit right angle** (EXACT SYMBOLIC IDENTITY plus PROVED
   ANALYTICALLY; `docs/THIN_LIMIT_RIGHT_ANGLE.md`, paper Remark
   `rem:right-angle-thin`). The right angle sits at body 3, giving exactly
   `X·G = a|X|²` at launch for the tight pair. This suppresses the only
   torque on the pair by one power of `ε`, so the first encounter misses by
   `ε¹¹` where a generic apex angle gives `ε⁹`; it reproduces the paper's
   constant `225π²/16384` exactly. Measured slopes 11.3→11.15 and
   7.5→8.6 confirm both laws. Section 5 of that note records a tested and
   insufficient route to a uniform thin-end theorem (pair-angular-momentum
   kick versus tidal drift): the post-encounter coefficient is ~1e-2 at
   generic returning phases, so it only works below `ε ~ 1e-4`.
5. **Counterexample side** (ORDINARY NUMERICAL EVIDENCE;
   `data/mass_side_periodic_atlas.json`, strategy note). Global scan of
   ~170,000 parameters; 17 mass–side periodic orbits by Newton continuation
   from near-misses, smallest right-angle defect `−3.29e-6` confirmed at 30
   digits; deepest tied near-misses `K/U0 = 7e-9` at `u≈0.2003099995`
   (`t≈7.91`) and `8e-9` at `u≈0.2556321826` (`t≈4.79`), located to 1e-13 in
   `u`, with no rationality signal. The 2026 AI disproofs all lived in
   algebraic spaces with exact verification; this family has none and no
   symmetry at any rational point. No counterexample.
6. **Driver improvements** (`src/fable/verification/window_lc_capd.cpp`).
   General multi-chart Levi–Civita certificate for a tile or an exact
   rational; itinerary syntax `13@0,23@0.5025,13@0.575`; append `,auto` to
   follow the closest pair automatically (threshold 4/5, 40-step
   hysteresis), which is what long interplays need. The step cap now scales
   with the selected separation (the old 1/20000 floor could not resolve
   pericenters below ~1e-9 and aborted otherwise-regular runs). The terminal
   escape check runs in the current chart at every post-launch step. Native
   and `-DFABLE_MP` builds; arguments
   `P Q P2 Q2 ITINERARY [ORDER TOL TP_MAX MIN_MARGIN [BITS]]`.

## Build environment (lesson: `/private/tmp` is wiped)

- CAPD 6.1.0 at commit `731079217a9254ea2948d742df2b170895effe7f` lives in
  `/private/tmp/fable-capd`. The temp cleaner deletes files but leaves
  directories, so check for `CMakeLists.txt` and `libcapd.a`; if missing,
  re-clone: `git clone https://github.com/CAPDGroup/CAPD.git fable-capd &&
  git checkout 7310792…`.
- Native: `cmake .. -DCMAKE_BUILD_TYPE=Release -DCAPD_ENABLE_MULTIPRECISION=OFF
  -DCAPD_INTERVAL_TYPE=NATIVE` in `build-native` (FILIB fails on arm64).
- Multiprecision: `cmake .. -DCAPD_ENABLE_MULTIPRECISION=ON
  -DCAPD_INTERVAL_TYPE=NATIVE -DCMAKE_PREFIX_PATH=/opt/homebrew
  -DCMAKE_CXX_FLAGS="-I/opt/homebrew/include -Wno-deprecated-literal-operator"
  -DCMAKE_EXE_LINKER_FLAGS="-L/opt/homebrew/lib"` in `build-mp`.
  Each build is about ten minutes with `make -j6`.
- Driver builds: `c++ window_lc_capd.cpp $(build-native/bin/capd-config
  --cflags --libs) -o wlc`; MP adds `-DFABLE_MP -Wno-deprecated-literal-operator
  … -I/opt/homebrew/include -L/opt/homebrew/lib -lmpfr -lgmp`.
- Settings that worked: native order 20, tol 1e-15 for passages above
  ~1e-7; MP 256–400 bits, order 36–44, tol 1e-34…1e-42 for deeper passages
  or long interplays. Point runs take minutes to an hour; the machine is
  often shared, so `nice` the jobs and keep to a few at once.
- Ordinary-numerics tools in `scripts/landscape/` (`tied3j.c`, `ms3.c`,
  `thinturn.c`, `refine3.py`, `newton_ms.py`, `mp_replay.py`); compile with
  `cc -O2 … -lm`. Double precision cannot survive passages below ~1e-9;
  use the certificate driver instead.

## Montgomery correspondence

- He asked whether the periodic set `𝒫` might itself be empty. Yes; the
  paper now says so explicitly in Section 1.5 (it had read as if the set
  were nonempty). He suggested thin triples should be easy to dispose of;
  the answer, now documented, is that they are easy to *certify* but hard
  to exclude uniformly, and that the right angle is what makes them the
  degenerate case. A reply draft was given to Greg on September 15.
- Questions worth asking him: whether Conjecture 1 of
  Moeckel–Montgomery–Venturelli (`İ<0` from a brake through the first
  syzygy; verified numerically on the whole family) has been settled; any
  characterization of the image of their syzygy map, which is the fixed set
  of `R∘P`; whether the returning orbits of the restricted problem
  (rectilinear equal-mass binary plus massless particle) can be classified.
- A later session reports `docs/MONTGOMERY_DIMENSION_COUNT.md` and
  IFT/continuation ideas from him; read it if present.

## Priorities and cautions

- Cheap and worthwhile: certify the six remaining triples with hypotenuse
  below 90 using `13@0,auto` at 400 bits, then replay.
- The real gap is unchanged: exclude brakes on stutter arcs for all later
  returns. Tiling cannot reach it; the window is the easy prompt-ejection
  basin and the remainder is chaotic. The cleanest sub-problem is the
  thin-end returning classification.
- Do not make tile widening or more near-miss refinement the default task.
  Do not promote a certificate without its replay. Keep paper, ledger and
  status synchronized when a claim changes; `make paper-check` builds in
  scratch, `make check` runs tests and audits.
- Greg prefers short replies that lead with the outcome, honest labels,
  and ambitious ideas tried quickly and recorded whether or not they work.
