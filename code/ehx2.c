// Equal Halves exhaustive search, method A2 (Lane D, 27 Nov 2026; extends ../ehx.c with in-process nauty test).
// Input "idx g6" lines (connected VT graph, even n <= 62). Enumerates every A with 0 in A, |A| = n/2 (WLOG: Aut is
// transitive and A, B may be swapped), keeps those with G[A] and G[B] connected and equal sorted per-vertex invariant
// triples (induced degree, 2*triangles, sum of induced neighbour degrees), and tests each survivor exactly by comparing
// nauty canonical forms. Output: "SPLIT idx mask" (first isomorphic split, then stops) or
// "NOSPLIT idx subsets=.. bothconnected=.. candidates=.." (no isomorphic split exists).
#define MAXN 64
#include "nauty.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int parse_g6(const char*s, u64*adj){
  int n=s[0]-63; if(n>62||n<0) return -1; const char*p=s+1;
  for(int i=0;i<n;i++) adj[i]=0;
  int bit=0, val=0;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){
    if(bit==0){ if(!*p) return -1; val=(*p++)-63; bit=6; }
    bit--; if((val>>bit)&1){ adj[i]|=1ULL<<j; adj[j]|=1ULL<<i; }
  }
  return n;
}
static int connected_mask(const u64*adj, u64 S){
  if(!S) return 0; u64 seen=S&(~S+1), fr=seen;
  while(fr){ u64 nf=0, f=fr; while(f){ int v=__builtin_ctzll(f); f&=f-1; nf|=adj[v]; } nf&=S&~seen; seen|=nf; fr=nf; }
  return seen==S;
}
static u64 adj[64]; static int n;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y;}
static void inv(u64 S, u64*out){ int k=0; u64 s=S; while(s){int v=__builtin_ctzll(s); s&=s-1; u64 N=adj[v]&S; int d=__builtin_popcountll(N);
    int tri=0, d2=0; u64 t=N; while(t){int w=__builtin_ctzll(t); t&=t-1; tri+=__builtin_popcountll(adj[w]&N); d2+=__builtin_popcountll(adj[w]&S);} out[k++]=((u64)d<<40)|((u64)tri<<20)|(u64)d2; }
  qsort(out,k,8,cmpu); }
static void canon_induced(u64 S, graph*out){
  int vs[64], m=0; u64 s=S; while(s){ vs[m++]=__builtin_ctzll(s); s&=s-1; }
  graph g[64]; int lab[64], ptn[64], orb[64]; static DEFAULTOPTIONS_GRAPH(opt); statsblk st; opt.getcanon=TRUE;
  EMPTYGRAPH(g,1,m); for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) if((adj[vs[i]]>>vs[j])&1) ADDONEEDGE(g,i,j,1);
  densenauty(g,lab,ptn,orb,&opt,&st,1,m,out); }
int main(void){ static char line[1<<16];
  while(fgets(line,sizeof line,stdin)){
    char*tok=strtok(line," \t\r\n"); char*tok2=strtok(NULL," \t\r\n"); char*g6=tok; long cidx=0; if(tok2){ cidx=atol(tok); g6=tok2; }
    n=parse_g6(g6,adj); int h=n/2; u64 ALL=(1ULL<<n)-1;
    long cnt=0, conn=0, cand=0; u64 ia[64], ib[64]; u64 found=0;
    u64 c=(1ULL<<(h-1))-1, lim=1ULL<<(n-1);
    while(c<lim){ u64 A=(c<<1)|1ULL, B=ALL&~A; cnt++;
      if(connected_mask(adj,A)&&connected_mask(adj,B)){ conn++; inv(A,ia); inv(B,ib);
        if(!memcmp(ia,ib,8*h)){ cand++; graph ca[64], cb[64]; canon_induced(A,ca); canon_induced(B,cb);
          if(!memcmp(ca,cb,sizeof(graph)*h)){ found=A; break; } } }
      if(c==0) break; u64 u=c&-c, v=c+u; c=v+(((v^c)/u)>>2);
    }
    if(found) printf("SPLIT %ld %llx after_subsets=%ld\n",cidx,found,cnt);
    else printf("NOSPLIT %ld subsets=%ld bothconnected=%ld candidates=%ld %s\n",cidx,cnt,conn,cand,g6);
    fflush(stdout);
  }
}
