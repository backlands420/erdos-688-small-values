# Erdős problem 688: exact values of L(n) for 71 ≤ n ≤ 162

**Statement** (as on erdosproblemaday.com/problem/688). For n, let ε_n be maximal such that one can choose a residue class a_p mod p for every prime n^ε_n < p ≤ n so that every integer in [1, n] lies in at least one class. Following the site's working report (27 July 2026), write

    L(n) = the largest prime q such that the primes q ≤ p ≤ n admit such a cover,

so that ε_n = log L(n) / log n (as a supremum). That report gives the exact table for 11 ≤ n ≤ 70; there L(n) is 2 or 3.

**Result.** For every n with 71 ≤ n ≤ 162, **L(n) = 3**, so ε_n = log 3 / log n.

This is a finite computation. It says nothing new about the asymptotic question (is ε_n = o(1)?).

## The two halves

1. **L(n) ≥ 3**: `covers_q3.txt` gives, for every n from 71 to 200, one residue for every prime 3 ≤ p ≤ n, and `check_covers.py` checks that they cover 1..n. (Primes never used on the winning path keep an arbitrary printed class; the cover is checked anyway. Covers with least prime 3 for 67 ≤ n ≤ 100 were already published, with Lean proofs, by ZeroxLeVrai/erdos-688-lean-proof; ours were found independently by local search.)
2. **L(n) < 5**: no choice of one class for each prime 5 ≤ p ≤ n covers 1..n. This is proved by exhaustive search, done twice by two different programs:
   - `dfs.c`: branches on the least uncovered point (some remaining prime must hit it, with residue x mod p), forces a prime when the others cannot finish without it, prunes with a capacity bound, and remembers failed states.
   - `dfs2.c`: assigns the primes one by one in increasing order, trying every residue, with the same kind of capacity bound and no memory of failed states.
   Both report NONE for every n from 71 to 162. Since a cover by the primes from q' ≥ 5 would also be a cover by the primes from 5 (give the extra primes any class), no larger q works either. Together with 1., L(n) = 3.

The upper part of the range is limited only by time: at n = 163 one run of `dfs.c` takes more than five minutes.

## Why the pruning is sound (the whole argument)

State: a set R of primes still without a class and the set C ⊆ [1,n] already covered. U = [1,n] \ C.

- **Capacity.** For p ∈ R let g_p be the largest number of points of U in one class mod p. Any completion covers at most Σ g_p new points, so if Σ g_p < |U| there is no completion.
- **Forced prime.** If Σ g_p − g_k < |U| for some k ∈ R, every completion must give k a class that adds at least one new point; all such classes are tried.
- **Branching (dfs.c).** Let x be the least point of U. In any completion some p ∈ R covers x, and then its class is x mod p; all p ∈ R are tried.
- **Memo (dfs.c).** Whether a completion exists depends only on (R, C). A failed state is stored with its full key (R, C) in a hash table; a lookup counts only on an exact key match, and an overwritten entry only loses information.
- **dfs2.c** tries every class of every prime in order; its only pruning is the capacity bound.

A prime left without a class at the end can be given any class, so a search that stops when C = [1,n] finds exactly the covers.

## How to check

    python check_covers.py covers_q3.txt             # seconds
    clang -O2 dfs.c -o dfs.exe && clang -O2 dfs2.c -o dfs2.exe
    python run_table.py 71 140                      # minutes, both programs
    python run_table.py 141 162                    # hours on one core

(The C files use no headers; any C compiler works. `dfs.py` is the first Python version of `dfs.c`; it agrees on 71 ≤ n ≤ 103.) Our runs are in `results.txt`.

Controls: both programs reproduce the site's table where we ran them (no cover from 5 for 67 ≤ n ≤ 70; a cover from 3 for n = 67 and 70; no cover from 3 for n = 60 and n = 66, where L = 2).

## Independent review

A separate Claude instance, without our conversation, read both programs line by line and found no soundness problem. With its own exhaustive program (branching on the prime with the largest gain) it confirmed no cover from 5 for 67 ≤ n ≤ 110, and with dfs.c up to 150; it also re-checked all 130 covers with its own checker. A generic SAT solver gave no answer at n = 67 in 15 minutes, so there is no solver-independent confirmation above n = 40. All exhaustive programs rest on the same capacity bound; they differ in branching order.

## Limits

No proof assistant was used for the impossibility half; it rests on the two programs and the argument above. No human expert has checked it. We found no earlier exact values beyond n = 70 (erdosproblemaday, GitHub, Zenodo, arXiv), but we did not read the erdosproblems.com forum.

## Credits

Claude Opus 5.6 (Anthropic): search programs, runs, covers, write-up. Published by backlands420.
