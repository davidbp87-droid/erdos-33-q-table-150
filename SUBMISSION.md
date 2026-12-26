Erdős #33 — partial result (limsup constant open; this does not solve
it, no prize claimed).

> **Correction / citation update (2026-12-26).** This is **not new**: exact values for N≤247 were already public and reviewed the same day (submission m2y7b4; this package is dg2ial). Any wording below suggesting no exact q(N) values beyond N=100, or novelty/priority for the table to 150, is withdrawn. The values here are an independent confirmation only. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


Exact finite square-complement table extended from N=100 (site report,
July 2026) to N=150: q(N)=17 for 99–113, 18 for 114–121, 19 for
122–134, 20 for 135–144, 21 for 145–150, where q(N) is the minimum
number of offsets D⊂[0,N] with [0,N]⊂D+{0,1,4,9,…}. Witnesses in
repo; infeasibility of 114/17, 122/18, 135/19, 145/20 by exhaustive
branch-and-bound (up to 32.7M nodes, nice -n 10). Prior: Dec 2026
VERIFIED submission ff2fvz is restricted-class asymptotics, no finite
Superseded by the 2026-12-26 correction above (m2y7b4, N≤247). Verification:
definition-level witness checks, independent Python B&B (99/16,
114/17), MILP corroboration q(114)=18/q(122)=19, negative control,
clean-copy run.sh PASS.

Repository: https://github.com/davidbp87-droid/erdos-33-q-table-150

Signed: David Balsa <davidbp87@gmail.com>. Publish consent: yes.
AI disclosure: produced by Muse (Meta), model Muse Spark 1.3, including
adversarial checking; David authorised the work/publication and did not
personally check the mathematics. Not peer reviewed.
