// Equal halves phase 1: search a fixed-point-free involutive automorphism (Gillibert's lemma then gives the halves).
#include <stdio.h>
#include <stdlib.h>
#include "g6.h"
static u64 adj[64]; static int n, sig[64]; static long nodes, LIMIT;
static int adjb(int a,int b){return (adj[a]>>b)&1;}
static int bt(void){
  if(++nodes>LIMIT) return -1;
  int v=-1; for(int i=0;i<n;i++) if(sig[i]<0){v=i;break;}
  if(v<0) return 1;
  for(int w=v+1;w<n;w++){ if(sig[w]>=0) continue;
    int ok=1;
    for(int x=0;x<n && ok;x++){ if(sig[x]<0) continue; int sx=sig[x];
      if(adjb(v,x)!=adjb(w,sx) || adjb(w,x)!=adjb(v,sx)) ok=0; }
    if(!ok) continue;
    sig[v]=w; sig[w]=v; int r=bt(); if(r!=0) return r; sig[v]=-1; sig[w]=-1;
  }
  return 0;
}
int main(int argc,char**argv){ LIMIT=argc>1?atol(argv[1]):10000000; char line[4096]; long idx=0, ne=0, ninv=0, nno=0, nlim=0;
  while(fgets(line,sizeof line,stdin)){ idx++; line[strcspn(line,"\r\n")]=0; n=parse_g6(line,adj);
    u64 ALL=(1ULL<<n)-1; if(n%2 || n==0 || !connected_mask(adj,ALL)) continue; ne++;
    for(int i=0;i<n;i++) sig[i]=-1; nodes=0; int r=bt();
    if(r==1){ ninv++; if(argc>2){ printf("INV %ld %s ",idx,line); for(int i=0;i<n;i++) printf("%d ",sig[i]); printf("\n"); } }
    else if(r==0){ nno++; printf("NOINV %ld %s\n",idx,line); }
    else { nlim++; printf("LIMIT %ld %s\n",idx,line); }
    fflush(stdout);
  }
  fprintf(stderr,"even_connected=%ld involution=%ld none=%ld limit=%ld\n",ne,ninv,nno,nlim);
}
