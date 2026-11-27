// Geodesic deletion check: for every geodesic P starting at vertex 0 (wlog by vertex-transitivity), G - V(P) connected.
#include <stdio.h>
#include <stdlib.h>
#include "g6.h"
static u64 adj[64]; static int n, dist[64]; static u64 ALL; static long ngeo; static int viol; static int vpath[64], vlen; static int path[64];
static void dfs(int last,int len,u64 removed){
  ngeo++;
  u64 rest=ALL&~removed;
  if(rest && !connected_mask(adj,rest)){ if(!viol){viol=1; vlen=len; memcpy(vpath,path,sizeof(int)*len);} }
  if(!rest){ if(!viol){viol=2; vlen=len; memcpy(vpath,path,sizeof(int)*len);} }
  u64 nb=adj[last]&~removed;
  while(nb){ int w=__builtin_ctzll(nb); nb&=nb-1; if(dist[w]==dist[last]+1){ path[len]=w; dfs(w,len+1,removed|(1ULL<<w)); if(viol) return; } }
}
int main(int argc,char**argv){
  char line[4096]; long idx=0, ngraphs=0, nconn=0, tot=0, nviol=0;
  while(fgets(line,sizeof line,stdin)){
    idx++; line[strcspn(line,"\r\n")]=0; n=parse_g6(line,adj); if(n<0){fprintf(stderr,"bad line %ld\n",idx); continue;}
    ngraphs++; ALL=(n==64)?~0ULL:((1ULL<<n)-1);
    if(n<3 || !connected_mask(adj,ALL)) continue; nconn++;
    for(int i=0;i<n;i++) dist[i]=-1; dist[0]=0; int q[64],h=0,t=0; q[t++]=0;
    while(h<t){int v=q[h++]; u64 nb=adj[v]; while(nb){int w=__builtin_ctzll(nb); nb&=nb-1; if(dist[w]<0){dist[w]=dist[v]+1; q[t++]=w;}}}
    ngeo=0; viol=0; path[0]=0; dfs(0,1,1ULL);
    tot+=ngeo;
    if(viol){ nviol++; printf("VIOLATION idx=%ld g6=%s type=%d path=",idx,line,viol); for(int i=0;i<vlen;i++) printf("%d ",vpath[i]); printf("\n"); fflush(stdout); }
    if(argc>1) printf("%ld %ld\n",idx,ngeo);
  }
  fprintf(stderr,"graphs=%ld connected(n>=3)=%ld geodesics_from_0=%ld violations=%ld\n",ngraphs,nconn,tot,nviol);
}
