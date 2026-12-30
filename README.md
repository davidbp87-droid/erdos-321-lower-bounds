# Erdős Problem #321 — explicit lower-bound witnesses for R(N), 75 ≤ N ≤ 120

**Category: verified partial result (finite lower bounds).** This does not
determine R(N) exactly for any N > 74, does not address the asymptotic
question, and no prize is attached to #321 (teorth database: prize "no";
informal status "solved" for the order-of-magnitude question, last update
2025-08-31).

## Problem

Let R(N) be the size of the largest A ⊆ {1, …, N} such that all subset sums
∑_{n∈S} 1/n (S ⊆ A) are distinct. What is R(N)? (Erdős Problem #321;
OEIS A391592.)

Equivalently, A is admissible iff there is no nonzero
ε ∈ {−1,0,1}^A with ∑ ε_a/a = 0.

## Result

Explicit admissible sets A ⊆ {1,…,N} (in `witnesses.json`) giving

| N | 75 | 80 | 85 | 90 | 95 | 100 | 105 | 110 | 115 | 120 |
|---|----|----|----|----|----|-----|-----|-----|-----|-----|
| R(N) ≥ | 48 | 49 | 52 | 55 | 58 | 59 | 61 | 64 | 66 | 69 |

For comparison, OEIS A391592 (page, Links and b-file inspected
2026-12-30) lists exact values only up to n = 74, with a(74) = 48
(terms 55–74 from Mus'ab Banat, Dec 2026). These witnesses therefore
give explicit lower bounds beyond the exact table; they are **not**
claimed optimal, and the true values are presumably larger. No
priority claim is made: a negative novelty search is not a priority
proof (see `NOVELTY.md` for sources and gaps).

## How the witnesses were found

Greedy insertion (descending order and seeded random orders), where a
candidate element is accepted iff the exact relation finder
(`relation_finder.c`) proves the enlarged set still has no signed
relation. `greedy.py` reproduces the search. The search is heuristic;
only the verification below is exact.

## Exact verification (two implementations)

Both verifiers decide admissibility exactly, with no floating point:

1. Partition A into the core (largest prime factor ≤ 13) and groups
   G_p = {a ∈ A : largest prime factor of a is p}, p > 13 prime.
   For a ≤ 120 divisible by p > 13: a cannot have a prime factor
   q > p (a ≥ pq ≥ 17·19 > 120) nor p² | a (a ≥ 17² > 120), so the
   elements of A divisible by p are exactly G_p, each a = p·m, p ∤ m.
2. In a relation ∑ ε_a/a = 0, write S_p = ∑_{a∈G_p} ε_a/(a/p).
   The remaining terms have denominator coprime to p, so
   S_p = −pT with T of denominator coprime to p; hence S_p = 0 or
   p divides the numerator of S_p in lowest terms. Only finitely
   many sign patterns on each G_p satisfy this; enumerate them.
3. For the core, enumerate all signed sums of each half as exact
   scaled integers (scale = lcm of the core elements) and meet in
   the middle against each group-pattern contribution.

`relation_finder.c` (C, radix-sorted meet-in-the-middle) was used in
the search; `verify.py` is an independently written pure-Python
implementation (big-integer scaled sums, `Fraction` group patterns)
and re-verifies every witness, plus controls: [1..5] has no
relation, [1..6] has one (1 = 1/2+1/3+1/6), and the N=90 witness
plus {6} has a relation (negative control).

## Reproduce

```sh
./run_tests.sh
```

This compiles the C finder, checks it on the controls and on every
witness (expecting `NONE`), then runs the independent Python
verifier. Python verification takes about a minute.

## Disclosure

Signed: David Balsa <davidbp87@gmail.com>. Produced with Muse (Meta)
Spark 1.3. David authorised the work and did not personally check the
mathematics. No peer review.
