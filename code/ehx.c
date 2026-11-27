// Equal halves exhaustive: all A with 0 in A, |A| = n/2, G[A] and G[A^c] connected, matching vertex invariants.
// Prints candidate masks (hex) for exact isomorphism testing downstream; stops after maxout candidates.
#include <stdio.h>
#include <stdlib.h>
#include "g6.h"
static u64 adj[64]; static int n;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y;}
static void inv(u64 S, u64*out){ int k=0; u64 s=S; while(s){int v=__builtin_ctzll(s); s&=s-1; u64 N=adj[v]&S; int d=__builtin_popcountll(N);
    int tri=0, d2=0; u64 t=N; while(t){int w=__builtin_ctzll(t); t&=t-1; tri+=__builtin_popcountll(adj[w]&N); d2+=__builtin_popcountll(adj[w]&S);} out[k++]=((u64)d<<40)|((u64)tri<<20)|(u64)d2; }
  qsort(out,k,8,cmpu); }
int main(int argc,char**argv){ char line[4096]; long maxout=argc>1?atol(argv[1]):1000000;
  while(fgets(line,sizeof line,stdin)){ line[strcspn(line,"\r\n")]=0; n=parse_g6(line,adj); int h=n/2; u64 ALL=(1ULL<<n)-1;
    long cnt=0, conn=0, cand=0; u64 ia[64], ib[64];
    // choose h-1 vertices among 1..n-1: masks over bits 0..n-2, then shift by 1 and add vertex 0
    u64 c=(1ULL<<(h-1))-1, lim=1ULL<<(n-1);
    while(c<lim){ u64 A=(c<<1)|1ULL, B=ALL&~A; cnt++;
      if(connected_mask(adj,A)&&connected_mask(adj,B)){ conn++; inv(A,ia); inv(B,ib);
        if(!memcmp(ia,ib,8*h)){ cand++; if(cand<=maxout) printf("%s %llx\n",line,(unsigned long long)A); } }
      if(c==0) break; u64 u=c&-c, v=c+u; c=v+(((v^c)/u)>>2);
    }
    fprintf(stderr,"%s subsets=%ld bothconnected=%ld candidates=%ld\n",line,cnt,conn,cand); fflush(stdout);
  }
}
