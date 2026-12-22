/* Second, independent exhaustive search. Primes are taken from small to large; for each one every residue
   class is tried. Prune: covered points + sum over the remaining primes of the most new points one of their
   classes can add < n. No memo table. Prints NONE or COVER with residues. n <= 255. */
int printf(const char*,...); int atoi(const char*);
typedef unsigned long long U;
static int n,K,P[64],ch[64]; static U C[64][256][4]; static U nodes;
static int pc(U a,U b,U c,U d){return __builtin_popcountll(a)+__builtin_popcountll(b)+__builtin_popcountll(c)+__builtin_popcountll(d);}
static int go(int k,const U*cv,int cnt){
  nodes++; if(cnt==n)return 1; if(k==K)return 0;
  int bound=cnt;
  for(int j=k;j<K;j++){int b=0;for(int a=0;a<P[j];a++){U*m=C[j][a];int s=pc(m[0]&~cv[0],m[1]&~cv[1],m[2]&~cv[2],m[3]&~cv[3]);if(s>b)b=s;}bound+=b;if(bound>=n)break;}
  if(bound<n)return 0;
  for(int a=0;a<P[k];a++){U*m=C[k][a];U d[4]={cv[0]|m[0],cv[1]|m[1],cv[2]|m[2],cv[3]|m[3]};
    ch[k]=a; if(go(k+1,d,pc(d[0],d[1],d[2],d[3])))return 1;}
  return 0;}
int main(int ac,char**av){n=atoi(av[1]);int q=atoi(av[2]);
  for(int p=q;p<=n;p++){int pr=p>1;for(int d=2;d*d<=p;d++)if(p%d==0)pr=0;if(pr)P[K++]=p;}
  for(int k=0;k<K;k++)for(int x=1;x<=n;x++)C[k][x%P[k]][(x-1)/64]|=1ULL<<((x-1)%64);
  U z[4]={0,0,0,0}; int r=go(0,z,0);
  printf("%d %d %s %llu",n,q,r?"COVER":"NONE",nodes); if(r)for(int k=0;k<K;k++)printf(" %d:%d",P[k],ch[k]); printf("\n");return 0;}
