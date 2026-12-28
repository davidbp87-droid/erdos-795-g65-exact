"""UNSAT proof that no 25-element subset of [65] has distinct subset products.

Encoding (x_a = [a in A], a = 2..65; 1 is never in such a set):
  * relation clauses: for each clause C in base-relations.txt (45987) and
    cegar-clauses.json (23293), not all of C can lie in A, because C splits
    into two disjoint nonempty parts with equal product (checked exactly by
    check_clauses.cpp). Any A with distinct subset products satisfies these.
  * cardinality: sum x_a >= 25 (sequential counter).
  * forced primes p in (65/2, 65]: x_p = 1. WLOG: adjoining such a prime to
    a distinct-subset-products set preserves distinctness (its exponent
    distinguishes subsets containing it), so a size>=25 example extends to
    one containing all of them.
  * solitary-multiple normalisation, primes p > sqrt(65): if pc (c>1) is in
    A then another multiple of p is in A. WLOG by choosing, among size>=25
    examples containing the forced primes, one with the most prime elements:
    if pc were the unique multiple of p and p not in A, replacing pc by p
    preserves size and distinctness (p-exponent argument) and adds a prime.
  * pattern lex-ordering: for primes p<q<=65/2 with floor(65/p)=floor(65/q),
    the pattern (x_p,x_2p,...) is lex >= (x_q,x_2q,...). WLOG: permuting the
    patterns of such primes (swapping pc<->qc) swaps the p- and q-exponents
    of every subset product and fixes all other exponents, because no
    element of [65] is divisible by both p and q (pq>65); hence distinctness,
    size, prime count and the normalisation above are preserved, and the
    patterns can be sorted lex-descending within each group.

UNSAT of this encoding therefore implies g(65) <= 24. The infeasibility
verdict itself is solver-trusted (no DRAT certificate is included);
it was reproduced with CaDiCaL 1.9.5 and Glucose 4 (see README).
Requires: python-sat (pip install python-sat).
Usage: python3 prove_unsat.py [cadical|glucose]
"""
import json, math, sys, time
from collections import defaultdict
from pysat.card import CardEnc, EncType

n, target = 65, 25
base = [[int(t) for t in l.split()] for l in open('base-relations.txt') if l.strip()]
clauses = json.load(open('cegar-clauses.json'))
print('base', len(base), 'cegar', len(clauses), flush=True)

name = sys.argv[1] if len(sys.argv) > 1 else 'cadical'
if name == 'glucose':
    from pysat.solvers import Glucose4 as Solver
else:
    from pysat.solvers import Cadical195 as Solver
s = Solver()
for c in base + clauses:
    s.add_clause([-i for i in c])
enc = CardEnc.atleast(lits=list(range(2, n + 1)), bound=target, top_id=n,
                      encoding=EncType.seqcounter)
for c in enc.clauses:
    s.add_clause(c)
def is_prime(p):
    return all(p % d for d in range(2, int(p ** .5) + 1))
for p in range(n // 2 + 1, n + 1):
    if is_prime(p):
        s.add_clause([p])
for p in range(int(math.isqrt(n)) + 1, n + 1):
    if is_prime(p):
        mults = [p * c for c in range(1, n // p + 1)]
        for m in mults[1:]:
            s.add_clause([-m] + [x for x in mults if x != m])
groups = defaultdict(list)
for p in range(int(math.isqrt(n)) + 1, n // 2 + 1):
    if is_prime(p):
        groups[n // p].append(p)
aux = [10000]
def lex_ge(A, B):
    eq = None
    for a, b in zip(A, B):
        s.add_clause([a, -b] if eq is None else [-eq, a, -b])
        aux[0] += 1
        neq = aux[0]
        if eq is not None:
            s.add_clause([-neq, eq])
        s.add_clause([-neq, -a, b]); s.add_clause([-neq, a, -b])
        if eq is None:
            s.add_clause([neq, -a, -b]); s.add_clause([neq, a, b])
        else:
            s.add_clause([neq, -eq, -a, -b]); s.add_clause([neq, -eq, a, b])
        eq = neq
for f, ps in groups.items():
    for p, q in zip(ps, ps[1:]):
        lex_ge([p * c for c in range(1, f + 1)], [q * c for c in range(1, f + 1)])
print('groups', dict(groups), flush=True)
t0 = time.time()
sat = s.solve()
print(name, 'SAT' if sat else 'UNSAT', round(time.time() - t0, 2), 's', flush=True)
if sat:
    print(sorted(i for i in range(2, n + 1) if i in set(s.get_model())))
    sys.exit(1)
print('g(65) <= 24')
