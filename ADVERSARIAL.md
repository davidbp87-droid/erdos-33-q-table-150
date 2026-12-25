# Adversarial self-audit (depth 2/2, no independent reviewer)
- Finite table only; #33 limsup constant remains open, no prize claimed.
  q(150)/sqrt(150)=1.715 is not an asymptotic bound in either direction.
- Exactness rests on bb.cpp exhaustiveness: branching over all d in
  H_u, pruning only by top-r gains, disjoint packing, dominance
  (cover containment), memoised impossible states, and the N>144
  subinterval bound using q(M) for M<=144 (itself proved by the
  114/122/135 infeasibilities + prior table to 100; bound is inactive
  for N<=144, so no circularity). Python B&B independently proves
  99/16 and 114/17; MILP corroborates q(114), q(122).
- Novelty search-based only (25 Dec 2026); table is unconditional.
- Clean-copy run of run.sh performed before publication.
