"""Checks covers_q3.txt: for each n, the residues use every prime 3<=p<=n exactly once and cover 1..n.
So L(n) >= 3 for those n. Standard library only."""
import sys
def primes(lo,hi): return [p for p in range(max(2,lo),hi+1) if all(p%d for d in range(2,int(p**.5)+1))]
ok=0
for line in open(sys.argv[1] if len(sys.argv)>1 else 'covers_q3.txt'):
    if line.startswith('#') or not line.strip(): continue
    t=line.split(); n=int(t[0]); w={}
    for s in t[1:]:
        p,a=map(int,s.split(':')); assert p not in w and 0<=a<p; w[p]=a
    assert sorted(w)==primes(3,n), n
    bad=[x for x in range(1,n+1) if all(x%p!=a for p,a in w.items())]
    assert not bad,(n,bad); ok+=1
print('covers checked:',ok,'PASS')
