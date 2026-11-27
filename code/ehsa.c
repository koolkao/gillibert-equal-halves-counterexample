// Equal Halves split finder by simulated annealing (Lane D, 27 Nov 2026). Input lines "idx g6" (even n <= 62).
// State: A with |A| = n/2. Cost = 4*(comp(A)-1 + comp(B)-1) + |multiset difference of per-vertex keys|,
// key(v) = (induced degree, induced triangles at v). Move: swap a in A with b in B (Metropolis).
// At cost 0 test exact isomorphism of G[A], G[B] with nauty canonical forms. Output "FOUND sa idx mask" / "HARD idx g6".
// Usage: ehsa [restarts] [steps_per_restart] [seed]
#define MAXN 64
#include "nauty.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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
static int ncomp(const u64*adj, u64 S){ int c=0; while(S){ u64 seen=S&(~S+1), fr=seen;
    while(fr){ u64 nf=0, f=fr; while(f){ int v=__builtin_ctzll(f); f&=f-1; nf|=adj[v]; } nf&=S&~seen; seen|=nf; fr=nf; }
    S&=~seen; c++; } return c; }
static int n; static u64 adj[64], ALL;
static u64 rs=88172645463325252ULL; static u64 rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static double urand(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
static void canon_induced(u64 S, graph*out, int*k){
  int vs[64], m=0; u64 s=S; while(s){ vs[m++]=__builtin_ctzll(s); s&=s-1; }
  graph g[64], cg[64]; int lab[64], ptn[64], orb[64]; static DEFAULTOPTIONS_GRAPH(opt); statsblk st; opt.getcanon=TRUE;
  EMPTYGRAPH(g,1,m); for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) if((adj[vs[i]]>>vs[j])&1) ADDONEEDGE(g,i,j,1);
  densenauty(g,lab,ptn,orb,&opt,&st,1,m,cg); memcpy(out,cg,sizeof(graph)*m); *k=m; }
static int iso_halves(u64 A){ graph ca[64], cb[64]; int ka, kb; canon_induced(A,ca,&ka); canon_induced(ALL&~A,cb,&kb);
  return ka==kb && !memcmp(ca,cb,sizeof(graph)*ka); }
static int cmpi(const void*a,const void*b){ return *(int*)a-*(int*)b; }
static int keys(u64 S,int*out){ int k=0; u64 s=S; while(s){ int v=__builtin_ctzll(s); s&=s-1; u64 N=adj[v]&S; int d=__builtin_popcountll(N), tri=0;
    u64 t=N; while(t){ int w=__builtin_ctzll(t); t&=t-1; tri+=__builtin_popcountll(adj[w]&N); } out[k++]=d*4096+tri; }
  qsort(out,k,sizeof(int),cmpi); return k; }
static int cost(u64 A){ u64 B=ALL&~A; int c=4*(ncomp(adj,A)-1+ncomp(adj,B)-1); int ka[64], kb[64]; int x=keys(A,ka), y=keys(B,kb);
  int i=0,j=0,diff=0; while(i<x&&j<y){ if(ka[i]==kb[j]){i++;j++;} else if(ka[i]<kb[j]){diff++;i++;} else {diff++;j++;} } diff+=(x-i)+(y-j);
  return c+diff; }
int main(int argc,char**argv){
  int restarts=argc>1?atoi(argv[1]):20; long steps=argc>2?atol(argv[2]):200000; rs^=argc>3?atoll(argv[3]):1;
  static char line[1<<16]; long idx=0, nf=0, nh=0;
  while(fgets(line,sizeof line,stdin)){
    char*tok=strtok(line," \t\r\n"); char*tok2=strtok(NULL," \t\r\n"); char*g6=tok; idx++; long cidx=idx; if(tok2){ cidx=atol(tok); g6=tok2; }
    n=parse_g6(g6,adj); if(n<0||n%2){ printf("SKIP %ld\n",cidx); continue; } ALL=(1ULL<<n)-1; int h=n/2;
    int found=0; u64 FA=0; long isotests=0;
    for(int r=0;r<restarts && !found;r++){
      // start: random connected growth
      u64 A=1ULL<<(rnd()%n); int k=1;
      while(k<h){ u64 fr=0, s=A; while(s){ int v=__builtin_ctzll(s); s&=s-1; fr|=adj[v]; } fr&=ALL&~A; int c=__builtin_popcountll(fr), pick=rnd()%c;
        while(pick--) fr&=fr-1; A|=fr&(~fr+1); k++; }
      int c=cost(A); double T0=2.0;
      for(long s=0;s<steps && !found;s++){
        if(c==0){ isotests++; if(iso_halves(A)){ found=1; FA=A; break; } }
        double T=T0*(1.0-(double)s/steps)+0.05;
        int ia=rnd()%h, ib=rnd()%h; u64 a=A, b=ALL&~A; while(ia--) a&=a-1; while(ib--) b&=b-1; int va=__builtin_ctzll(a), vb=__builtin_ctzll(b);
        u64 A2=(A&~(1ULL<<va))|(1ULL<<vb); int c2=cost(A2);
        if(c2<=c || urand()<exp((c-c2)/T)){ A=A2; c=c2; }
      }
    }
    if(found){ // re-verify
      if(__builtin_popcountll(FA)!=h || ncomp(adj,FA)!=1 || ncomp(adj,ALL&~FA)!=1 || !iso_halves(FA)){ fprintf(stderr,"verify fail %ld\n",cidx); found=0; }
    }
    if(found){ nf++; printf("FOUND sa %ld %llx\n",cidx,FA); } else { nh++; printf("HARD %ld %s isotests=%ld\n",cidx,g6,isotests); }
    fflush(stdout);
  }
  fprintf(stderr,"graphs=%ld found=%ld hard=%ld\n",idx,nf,nh);
}
