# Erdős Problem #795 — g(65) = 24, and finite bounds for 66 ≤ n ≤ 83

**Author:** David Balsa <davidbp87@gmail.com>
**Date:** 28 December 2026
**Disclosure:** Prepared with Muse (Meta) Spark 1.3. David Balsa authorised
publication and did not personally check the mathematics. No peer review.
Publication consent: yes.

## Definition

Let g(n) be the maximum size of a set A ⊆ {1, …, n} such that all subset
products ∏_{a∈S} a (S ⊆ A) are distinct. This is OEIS A401472. Erdős
Problem #795 asked about the asymptotic size of g(n); that question was
solved by Raghavan (2025, arXiv:2501.02695):
g(n) = π(n) + π(√n) + O(n^{5/12}). **This package does not address the
asymptotic problem and does not solve #795.** It records finite bounds.
No prize is associated with #795 as far as we could determine; nothing
here is claimed to be prize-eligible, complete, or a new term of A401472
beyond the stated bounds.

## Prior finite values (cited, not ours)

- OEIS A401472 (Seiichi Manyama, Oct 2026): exact values to n = 43,
  ending a(43) = 19; b-file ends at 43.
- EPAD submission q7bsjv on Problem #425 (reviewed Dec 2026) tabulates
  F₄(n), the maximum size of A ⊆ [n] with distinct 4-subset products,
  exactly for n ≤ 83, and deduces g(n) = F₄(n) − 1 for 44 ≤ n ≤ 63 and
  g(64) = 24. We cite that table; we did not rerun their searches.

Since {1} ∪ A has distinct 4-subset products whenever A has distinct
subset products, F₄(n) ≥ g(n) + 1, so the cited table gives
g(n) ≤ F₄(n) − 1 for n ≤ 83. These upper bounds are **conditional on the
cited F₄ table**.

## New finite content claimed here

The explicit set

    A = {13, 19, 21, 22, 24, 25, 29, 30, 31, 33, 34, 37,
         41, 43, 46, 47, 49, 53, 54, 59, 61, 63, 64, 65}

has 24 elements, lies in [65], and has all subset products distinct
(verified exactly by two independent implementations, see below).
Hence g(65) ≥ 24. We also prove g(65) ≤ 24 (next section), so

    **g(65) = 24** (exact; extends the cited g(64) = 24 by one term,
    and the OEIS A401472 table, which ends at n = 43, by the cited
    values to 64 plus this term).

## Upper bound g(65) ≤ 24: SAT infeasibility

Suppose A ⊆ [65], |A| ≥ 25, has distinct subset products. Encode
x_a = [a ∈ A] (a = 2..65) in SAT with:

- **Relation clauses** (45987 base + 23293 CEGAR-learned): for each clause
  C, ¬⋀_{a∈C} x_a, where C splits into two disjoint nonempty parts with
  equal product, so A cannot contain all of C. Every clause is verified
  to be a genuine relation, exactly, by `check_clauses.cpp`
  (`ALL CLAUSES GENUINE`, with negative controls). Base clauses are the
  minimal equal-product relations with both sides of size ≤ 4 and support
  ≤ 6; CEGAR clauses were learned from collisions in SAT candidates
  (both sides of size ≤ 5). Their provenance does not matter for validity:
  genuineness is checked from the definition.
- **Cardinality** Σx_a ≥ 25 (sequential counter).
- **Forced primes** p ∈ (65/2, 65]: x_p = 1. WLOG, since adjoining such a
  prime preserves distinctness of subset products.
- **Solitary-multiple normalisation** for primes p > √65: if pc (c > 1)
  ∈ A then another multiple of p is in A. WLOG by taking an example with
  the most prime elements: a unique multiple pc with p ∉ A could be
  replaced by p, preserving size and distinctness and adding a prime.
- **Pattern lex-ordering**: for primes p < q ≤ 65/2 with
  ⌊65/p⌋ = ⌊65/q⌋, (x_p, x_2p, …) ≥_lex (x_q, x_2q, …). WLOG: permuting
  such primes' patterns swaps the p- and q-exponents of every subset
  product and fixes other exponents (no element of [65] is divisible by
  both, as pq > 65), preserving distinctness, size, prime count and the
  normalisation; patterns can then be sorted lex-descending.

This encoding is **UNSAT**, reproduced independently with two solvers on
the final clause set: CaDiCaL 1.9.5 (301.5 s) and Glucose 4 (158.5 s),
28 December 2026, via `prove_unsat.py [cadical|glucose]`
(requires python-sat). The infeasibility verdict is solver-trusted; no
DRAT certificate is included. Full encoding rationale is in the docstring
of `prove_unsat.py`.

Adding the primes 67, 71, 73, 79, 83 successively (none divides an
earlier element, so distinctness of subset products is preserved: the
exponent of the new prime distinguishes subsets containing it) gives
witnesses of sizes 25, 26, 27, 28, 29 in [67], [71], [73], [79], [83].
Combined with monotonicity of g and the cited upper bounds:

| n | lower | upper (cond.) |
|---|-------|---------------|
| 65 | 24 | 24 (exact, proved here) |
| 66 | 24 | 25 |
| 67–70 | 25 | 26 |
| 71–72 | 26 | 27 |
| 73–78 | 27 | 28 |
| 79–80 | 28 | 29 |
| 81–82 | 28 | 30 |
| 83 | 29 | 31 |

Bounds for 66 ≤ n ≤ 83 are not exact; exact values there are not claimed.

## Verification

- `verify.cpp` — exact meet-in-the-middle check with reduced fractions in
  `unsigned __int128` (no floating point, no value hashing): a collision
  exists iff some nontrivial signed assignment has equal positive and
  negative products. Checks all six witnesses and negative controls
  (adding 1, dense set {2,…,25}, {2,4,8,…}, {2,11,22,…}).
- `verify2.py` — independent second implementation using exact
  `fractions.Fraction` signed ratios, same witnesses and controls.
- `run.sh` — builds and runs both; prints `ALL CHECKS PASS` /
  `VERIFY2 ALL CHECKS PASS`.
- `results.json` — machine-readable bounds and witness.
- `prove_unsat.py` — the UNSAT encoding above (python-sat; CaDiCaL or
  Glucose). `base-relations.txt`, `cegar-clauses.json` — its relation
  clauses. `check_clauses.cpp` — exact genuineness check of every clause.
- `sa.cpp`, `genrel.cpp`, `collide.cpp` — search code used to find the
  witness and generate relations. Search code is not part of the proof;
  the witness and clauses are checked from the definition.
- `SHA256SUMS` — checksums of the package files.

## Novelty checks performed

28 December 2026, before computing and repeated before publication:
OEIS A401472 terms, b-file and Links (to n = 43 only); EPAD submissions
for #795 (none found) and #425 q7bsjv (g to n = 64, F₄ to n = 83);
Zenodo/DataCite and web search for exact values g(65) and A401472
extensions (none located; Raghavan's asymptotic solution and a Lean
formalisation of it were found); teorth database (no exact-value claim
located). Repeated immediately before publication with the same outcome.
A negative search is not proof of priority.

## Caveats

Finite partial result only. Not a complete solution of #795 (the
asymptotic problem was already solved by Raghavan), not emerald/diamond,
not prize-eligible. Upper bounds for n ≥ 66 are conditional on the cited
F₄ table; g(65) = 24 rests on our witness plus solver-trusted SAT
infeasibility (two solvers, all clauses verified genuine).
