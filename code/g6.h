#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
// parse graph6 (n <= 62); returns n, fills adj[]
static int parse_g6(const char*s, u64*adj){
  int n=s[0]-63; if(n>62||n<0) return -1; const char*p=s+1;
  for(int i=0;i<n;i++) adj[i]=0;
  int bit=0; int val=0;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){
    if(bit==0){ val=(*p++)-63; bit=6; }
    bit--; if((val>>bit)&1){ adj[i]|=1ULL<<j; adj[j]|=1ULL<<i; }
  }
  return n;
}
static int connected_mask(const u64*adj, u64 S){ // is induced subgraph on S connected (S nonempty)
  if(!S) return 0; u64 seen=S&(~S+1), fr=seen;
  while(fr){ u64 nf=0; u64 f=fr; while(f){ int v=__builtin_ctzll(f); f&=f-1; nf|=adj[v]; } nf&=S&~seen; seen|=nf; fr=nf; }
  return seen==S;
}
