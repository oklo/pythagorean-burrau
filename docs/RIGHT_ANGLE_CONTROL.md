# Is the right angle dynamically special? A control experiment

December 22, 2026. **ORDINARY NUMERICAL EVIDENCE; negative result.**

Question: Greg's general conjecture is that some real right triangle, with masses equal
to opposite sides, has a periodic solution. Counting gives three brake conditions and two
unknowns (shape u, time), so existence would need structure peculiar to 90 degrees. Does
the mass=side curve at 90 degrees differ from curves with neighbouring largest angle?

Method: `tiedg.c` is `scripts/landscape/tied3j.c` with the angle opposite mass 1 set by
the environment variable `GAM` (degrees). Samples use `0.2<u<0.41`, times up to 25.
Compile with `cc -O3 -o tiedg tiedg.c -lm` and run the Python scripts beside it.

1. Runs containing a stutter, which a second brake requires, peak at 90 degrees: 0.451,
   against 0.436 at 89.5 and 90.5, and 0.427 and 0.423 at 89 and 91. The paired
   differences are 0.015 +- 0.006 and about 0.025 +- 0.007. An earlier independent
   sample showed the same peak. (`ctrl.py`, `ctrl2.py`)
2. Near-brake depth shows no resolved peak: the median least K/U0 is 0.017 from 89 to 91.
3. First-encounter spin of pair {1,3} is smooth through 90 degrees and is not zero
   there, so it does not explain the peak. (`spin.py`)
4. The excess is created at syzygies 7-12. Two stutter windows in u approach near
   u=0.282 as the angle increases and merge; the total then falls because the outer
   edges move inward. (`fine.py`)
5. Bisection puts the merger at about 89.954 degrees, not 90. (`merge.py`)

Conclusion: the peak is a near-coincidence of two windows. This search gives no evidence
of right-angle structure that would favour a second brake. It does not disprove the
general conjecture, and it tested only these statistics on this range.
