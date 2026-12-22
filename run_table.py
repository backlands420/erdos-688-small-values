"""Runs both exhaustive programs (dfs.exe from dfs.c, dfs2.exe from dfs2.c) for primes from 5 and n in [a,b],
and prints one line per n. Compile first: clang -O2 dfs.c -o dfs.exe ; clang -O2 dfs2.c -o dfs2.exe"""
import subprocess,sys
a,b=int(sys.argv[1]),int(sys.argv[2]); ex='.exe' if sys.platform=='win32' else ''
for n in range(a,b+1):
    r=[subprocess.run(['./'+e+ex,str(n),'5'],capture_output=True,text=True).stdout.split() for e in ('dfs','dfs2')]
    print(n,r[0][2],r[1][2],'nodes',r[0][3],r[1][3],flush=True)
