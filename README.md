# Erdős Problem #33 — exact finite square-complement table q(N) to N=150 (finite partial result)

> **Correction / citation update (2026-12-26).** This is **not new**: exact values for N≤247 were already public and reviewed the same day (submission m2y7b4; this package is dg2ial). Any wording below suggesting no exact q(N) values beyond N=100, or novelty/priority for the table to 150, is withdrawn. The values here are an independent confirmation only. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


## Problem
Let A⊂ℕ be such that every large integer is n²+a (a∈A, n≥0). What is
the smallest possible limsup |A∩[1,N]|/√N? Open (erdosproblems.com/33);
lower bound 4/π≈1.273 (Cilleruelo, Habsieger, Balasubramanian–Ramana),
upper constructions ≈6.66 (van Doorn; a Sept 2026 forum comment
announces ≈4.596, unrefereed in the sources checked). No prize recorded
in the sources checked. The finite companion: q(N)=min{|D|: D⊂[0,N],
[0,N]⊂D+{0,1,4,9,…}} (t(X)=q(X-1) in the positive convention).

## Prior state / novelty check (25 December 2026)
- Site working report (27 July 2026): exact q(N) through N=100
  (q=17 for 99–100), witnesses and exhaustive lower bounds.
- December 2026 submission ff2fvz (VERIFIED): restricted-class
  optimality of van Doorn's constant; exact q(N) values to N≤247 were already public/reviewed the same day (m2y7b4); see correction above.
- Superseded by the 2026-12-26 correction above (m2y7b4, N≤247).

## Result (partial, finite)
Exact q(N) extended from N=100 to N=150:

| N | q(N) |
|---|---|
| 99–113 | 17 |
| 114–121 | 18 |
| 122–134 | 19 |
| 135–144 | 20 |
| 145–150 | 21 |

Witnesses (results.json): 17 offsets cover [0,113], 18 cover [0,121],
19 cover [0,134], 20 cover [0,144], 21 cover [0,150], e.g.
21 offsets {0,2,4,6,7,8,10,12,14,18,41,43,57,59,61,68,80,94,101,109,111}
cover [0,150]. Infeasibility of 114/17, 122/18, 135/19, 145/20 is
proved by exhaustive branch-and-bound (bb.cpp; 0.89M/2.50M/10.99M/
32.72M nodes). Hence q(150)=21, q(150)/√150≈1.715. This finite table
does not determine the limsup constant; q(N)/√N at these N is far
from any asymptotic claim.

## Method
`bb.cpp` decides "k offsets cover [0,N]?" branching on the smallest
uncovered u (some d∈{u-j²} must be chosen), with top-r-gains bound,
disjoint-H_u packing bound, candidate dominance, memoisation, and
(for N>144) a subinterval bound using exact q(M), M≤144. All pruning
is elementary-rigorous; a negative answer is an exhaustive proof.
Runs at nice -n 10; hardest case 145/20 took 267 s.

## Verification
- `verify.py`: witnesses cover from the definition; range/infeasibility
  consistency; essential-offset counts.
- `alt_verify.py`: independent pure-Python exact B&B proves 99/16 and
  114/17 infeasible; SciPy/HiGHS MILP agrees q(114)=18, q(122)=19
  (corroboration only, float solver); negative control rejected.
- `run.sh` reruns all four infeasibility proofs and both verifiers;
  also run from a clean copy before publication.
