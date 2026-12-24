# Erdős Problem 400 — exact g_3(n) table to n = 6000

**Status: PARTIAL finite computation. This does not solve Erdős Problem 400.**
For fixed k ≥ 2, g_k(n) is the greatest excess a_1+…+a_k − n over positive
integers a_i with a_1!···a_k! dividing n!. Erdős–Graham asked for the
typical and average size of g_k(n). For k = 2 the sharp coefficient
1/ln 2 was claimed in 2026 work (Davis); for fixed k ≥ 3 both asymptotics
remain open. Known bounds (Li, arXiv:2606.23661, June 2026):
g_k(n) ≥ (3(k−1)/ln 12 − ε) ln n for almost all n, and
g_k(n) ≤ (k−1) log_2 n + log_2 log n + O_k(1) pointwise. For k = 3 the
density-one lower coefficient is 6/ln 12 ≈ 2.414.

## Results (exact)

Complete table of g_3(n) with a witness triple (a ≤ b ≤ c, a+b+c−n = g_3(n),
a!b!c! | n!) for every 1 ≤ n ≤ 6000: `g3_table.txt`.

- Σ_{n≤6000} g_3(n) = 102197; mean 17.0328; mean/ln(6000) = 1.9579.
- Summatory means: X=500: 10.010 (mean/ln X = 1.611); X=1000: 12.063
  (1.746); X=2000: 13.946 (1.835); X=4000: 15.844 (1.910); X=6000: 17.033
  (1.958) — still below the asymptotic density-one coefficient 2.414,
  as expected at this height.
- Median g_3(n) for 3000 < n ≤ 6000 is 19 (10th percentile 17, 90th 21).
- Maximum in range: g_3(4385) = 24, witness (959, 1403, 2047).
  Records: 15 at 512, 16 at 513, 17 at 516, 18 at 1026, 19 at 1152,
  20 at 2052, 21 at 2200, 22 at 4131, 23 at 4384, 24 at 4385
  (full record list in `g400-6000.log`).

Novelty check 2026-12-24: no exact g_3 table at this height was found in
OEIS, Zenodo/DataCite, or Dec-2026 submissions on #400 (two 18 Dec 2026
submissions are analytic; one was REFUTED, one PARTIAL, neither tabulates
g_3). Exact computation at a new height is listed as an advance type for
this problem in the SciNet record. We claim only the exact table and the
derived statistics; the typical/mean asymptotics for k = 3 remain open.

## Method

Legendre digit-sum criterion: a!b!c! | n! iff for every prime p,
a+b+c−n ≤ s_p(a)+s_p(b)+s_p(c)−s_p(n), where s_p is the base-p digit sum.
Enumerate all triples a ≤ b ≤ c with a+b+c ≤ 6040 (6.12×10^9 triples),
prune with p = 2, 3, then check all primes p ≤ c. Excess r ≤ 36 in range
by the p = 2 bound (s_2 ≤ 12), so the r ≤ 40 search cap is safe.
Exact integer arithmetic; no solver.

## Reproduce

```
gcc -O2 -o g400 g400.c
nice -n 10 ./g400 6000 g3_table.txt
python3 verify400.py g3_table.txt
```

Author: David Balsa <davidbp87@gmail.com>. Computation and write-up by
Muse (Meta) Spark 1.3 under David's direction; David authorised submission
and did not personally check the mathematics. No peer review.
