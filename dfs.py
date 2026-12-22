"""Exhaustive search: can one residue class per prime p in [q,n] cover 1..n?  Returns a witness or None."""
import sys,time
def primes(lo,hi): return [p for p in range(max(2,lo),hi+1) if all(p%d for d in range(2,int(p**.5)+1))]
def run(n,q):
    P=primes(q,n); full=(1<<n)-1
    cls={p:[sum(1<<(x-1) for x in range(1,n+1) if x%p==a) for a in range(p)] for p in P}
    cap={p:-(-n//p) for p in P}
    if sum(cap.values())<n: return None,0
    seen=set(); nodes=[0]
    def best(p,cov): return max(bin(m&~cov).count('1') for m in cls[p])
    def go(rem,cov,ch):
        nodes[0]+=1
        if cov==full: return dict(ch)
        unc=n-bin(cov).count('1')
        key=(cov,rem)
        if key in seen: return None
        gains={p:best(p,cov) for p in rem}
        tot=sum(gains.values())
        if tot<unc: seen.add(key); return None
        # mandatory prime?
        for p in rem:
            if tot-gains[p]<unc:
                r2=rem-{p}
                for a,m in sorted(enumerate(cls[p]),key=lambda t:-bin(t[1]&~cov).count('1')):
                    if m&~cov:
                        ch[p]=a; w=go(r2,cov|m,ch)
                        if w: return w
                        del ch[p]
                seen.add(key); return None
        # branch on the least uncovered point: some remaining prime p must cover it, with class x mod p
        bx=None;bo=None
        x=1
        c=~cov&full
        while c:
            if c&1:
                o=[p for p in rem]
                if bo is None or len(o)<len(bo): bx,bo=x,o
                break
            c>>=1;x+=1
        # point bx must be covered by some remaining prime p with residue bx%p
        for p in sorted(bo):
            ch[p]=bx%p; w=go(rem-{p},cov|cls[p][bx%p],ch)
            if w: return w
            del ch[p]
        seen.add(key); return None
    w=go(frozenset(P),0,{})
    return w,nodes[0]
if __name__=='__main__':
    n,q=int(sys.argv[1]),int(sys.argv[2]); t=time.time(); w,k=run(n,q)
    print(n,q,'COVER' if w else 'NONE',k,round(time.time()-t,1),w if w else '',flush=True)
