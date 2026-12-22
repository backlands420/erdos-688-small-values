# Research notes · Erdős #688

- Starting point: erdosproblemaday.com working report of 27 July 2026: exact reduction to L(n), lim sup ε_n ≤ 1/e, exact table 11 ≤ n ≤ 70. Its pure-Python search took about 49 s at n = 66 and a scout at n = 100 was stopped after 75 s.
- ZeroxLeVrai/erdos-688-lean-proof: Lean covers (lower bounds) up to n = 100, with least prime 3 for 67 ≤ n ≤ 100; its CP-SAT note on upper bounds is explicitly "not a proof". acikgozibrahim032-hub/erdos688-lean4-proof: asymptotic bounds in Lean.
- erdosproblemaday: no submissions on #688 when we started (22 Dec 2026).
- First attempt: a direct CNF with a generic SAT solver (CaDiCaL via python-sat) did not finish even at n = 66 or find covers at n = 70 within a minute. Dropped.
- What works: with primes from 5 the total capacity Σ⌈n/p⌉ exceeds n by little, so the capacity bound cuts almost everything. n = 71..79 close in 6 nodes; the cost grows to millions of nodes near n = 160.
- Covers with least prime 3 are easy for local search (seconds per n up to 200).
- Open: is there an n where L(n) ≥ 5? Our local search found no cover with least prime 5 for n = 105..110, 161..166 and 221..226 (not a proof).
