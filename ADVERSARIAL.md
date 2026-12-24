# Adversarial verification — Erdős 400 g_3 table

1. **Witness validity (all n).** `verify400.py` (stdlib only) checks every
   row: a+b+c−n = g_3(n), 1 ≤ a ≤ b ≤ c ≤ n, and
   v_p(a!)+v_p(b!)+v_p(c!) ≤ v_p(n!) for every prime p ≤ n, using
   Legendre's formula directly (not the digit-sum table of `g400.c`).
   All 6000 rows pass, so every table entry is a valid lower bound.
2. **Brute-force overlap.** Independent triple enumeration in Python
   (a ≤ b ≤ c ≤ n, prime-exponent divisibility) reproduces g_3(n)
   exactly for all n ≤ 300.
3. **Bug caught by the verifier.** A first census stored base-p digit sums
   in `unsigned char`; s_p(x) exceeds 255 for large p, silently corrupting
   the criterion (verifier rejected witness at n = 5492, p = 239). Table
   changed to `unsigned short` (s_p(x) ≤ 6040 in range), census rerun in
   full; shipped table is from the corrected run. The buggy run's sum
   (100096) differs from the correct sum (102197) — a reminder that the
   witness check, not the census program, is the ground truth for lower
   bounds, and maximality rests on the exhaustive enumeration argument.
4. **Maximality argument.** Every admissible triple has a ≤ b ≤ c ≤ n
   (if c > n, a prime in (n, c] or the digit-sum criterion at large p
   excludes it; the enumeration also enforces n ≥ c via r ≤ a+b) and
   excess r ≤ s_2(a)+s_2(b)+s_2(c) ≤ 36 < 40 cap. All triples with
   a+b+c ≤ 6040 are enumerated; for each, every feasible r with
   n = a+b+c−r ≤ 6000 is tested against all primes p ≤ c (for p > c the
   digit-sum criterion is automatic since s_p(a)=a etc. when p > c ≥ a,
   giving RHS = a+b+c−s_p(n) ≥ r as s_p(n) ≤ n). Hence no admissible
   triple is missed.
5. **Clean-copy test.** Fresh directory; `./g400 500` output diff-identical
   to the first 500 rows of the shipped table. See `clean_copy.log`.

Caveats: exact finite table only; typical/mean asymptotics for k = 3
remain open. No solver trusted.
