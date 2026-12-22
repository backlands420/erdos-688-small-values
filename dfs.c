/* Exhaustive search, same rules as dfs.py: can one residue class per prime p in [q,n] cover 1..n?
   Prints NONE (proved by exhausting the search) or COVER with the residues. n <= 255. */
int printf(const char*,...); void*calloc(unsigned long long,unsigned long long); int atoi(const char*);
typedef unsigned long long U;
#define W 4
static int n,q,K,P[64],ch[64]; static U cls[64][256][W],full[W]; static U nodes;
#define HS (1u<<24)
static U *ht; /* failed states: key words (rem, cov[4]) hashed; store 5 words */
static int pop(const U*a){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(a[i]);return s;}
static U hsh(U rem,const U*c){U h=rem*0x9E3779B97F4A7C15ULL;for(int i=0;i<W;i++)h=(h^c[i])*0xff51afd7ed558ccdULL;return h^(h>>29);}
static int seen(U rem,const U*c){U*e=ht+(hsh(rem,c)&(HS-1))*5;if(e[0]!=rem)return 0;for(int i=0;i<W;i++)if(e[1+i]!=c[i])return 0;return 1;}
static void mark(U rem,const U*c){U*e=ht+(hsh(rem,c)&(HS-1))*5;e[0]=rem;for(int i=0;i<W;i++)e[1+i]=c[i];}
static int gain(int k,const U*c){int b=0,p=P[k];for(int a=0;a<p;a++){int s=0;for(int i=0;i<W;i++)s+=__builtin_popcountll(cls[k][a][i]&~c[i]);if(s>b)b=s;}return b;}
static int go(U rem,const U*c){
  nodes++; int cv=pop(c); if(cv==n)return 1; int unc=n-cv;
  if(seen(rem,c))return 0;
  int g[64],tot=0; for(int k=0;k<K;k++)if(rem>>k&1){g[k]=gain(k,c);tot+=g[k];}
  if(tot<unc){mark(rem,c);return 0;}
  for(int k=0;k<K;k++)if(rem>>k&1&&tot-g[k]<unc){ /* mandatory prime: try every residue that adds coverage */
    for(int a=0;a<P[k];a++){U d[W];int add=0;for(int i=0;i<W;i++){d[i]=c[i]|cls[k][a][i];add|=(d[i]!=c[i]);}
      if(!add)continue; ch[k]=a; if(go(rem&~(1ULL<<k),d))return 1;}
    mark(rem,c);return 0;}
  int x=1; while(c[(x-1)/64]>>((x-1)%64)&1)x++;   /* least uncovered point */
  for(int k=0;k<K;k++)if(rem>>k&1){int a=x%P[k];U d[W];for(int i=0;i<W;i++)d[i]=c[i]|cls[k][a][i];ch[k]=a;if(go(rem&~(1ULL<<k),d))return 1;}
  mark(rem,c);return 0;}
int main(int ac,char**av){n=atoi(av[1]);q=atoi(av[2]);ht=calloc((U)HS*5,8);if(!ht){printf("%d %d ERROR no memory\n",n,q);return 1;}
  for(int p=q;p<=n;p++){int pr=p>1;for(int d=2;d*d<=p;d++)if(p%d==0)pr=0;if(pr)P[K++]=p;}
  for(int x=1;x<=n;x++)full[(x-1)/64]|=1ULL<<((x-1)%64);
  int cap=0;for(int k=0;k<K;k++){cap+=(n+P[k]-1)/P[k];for(int x=1;x<=n;x++){int a=x%P[k];cls[k][a][(x-1)/64]|=1ULL<<((x-1)%64);}}
  U c[W]={0}; if(cap<n){printf("%d %d NONE 0 capacity\n",n,q);return 0;}
  int r=go(K==64?~0ULL:((1ULL<<K)-1),c);
  printf("%d %d %s %llu",n,q,r?"COVER":"NONE",nodes); if(r)for(int k=0;k<K;k++)printf(" %d:%d",P[k],ch[k]); printf("\n");return 0;}
