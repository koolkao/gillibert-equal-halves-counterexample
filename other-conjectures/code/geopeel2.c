// Geodesic Deletion by branch-and-peel (Lane D, 27 Nov 2026). For VT graphs: fix v0 = 0; for every target u, every
// geodesic 0 -> u is checked at once by "peeling", branching on the next path vertex only where peeling fails.
// State = a geodesic prefix Q = (0 = q_0, ..., q_k) towards u. Future vertices F = {x : d(q_k,x) + d(x,u) = d(q_k,u),
// x != q_k}, in layers by d(0,x) (k+1 .. l). Every geodesic extending Q deletes Q plus exactly one vertex of each layer
// of F; R = V \ (Q u F) is never deleted.
//   SAFE(x), x in F (means: if x survives, x reaches R in G - V(P)): x has a neighbour in R; or two SAFE neighbours
//   y1, y2 that no extension AVOIDING x contains together (same layer; adjacent layers and y1 !~ y2; or layers c-1,
//   c+1 with x their only common neighbour in layer c of F). Target u = 0 (the one-vertex geodesic) is not needed:
//   a connected VT graph on >= 3 vertices has no cut vertex. (Comment clarified after review; code unchanged.) Vertices of 1-element layers are always deleted (never SAFE).
//   If G[R] is nonempty and connected and every x in F outside 1-element layers is SAFE, every extension is fine.
//   Otherwise branch on q_{k+1}. At Q = full path F is empty, so the test is exact (R = V \ V(P) connected).
// Input as geobig (cvt lines, or FMT=adj). Output VIOLATION / UNRESOLVED (node budget) lines; summary on stderr.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, d, *nb, *d0, *du, *dq, *inF, *inQ, *lsz, *safe, *mark, *q, *wl, *path, stamp, U, L; static long nodes, NODECAP;
static int viol, vlen, *vpath;
static void bfs(int s, int *dist){ for(int i=0;i<n;i++) dist[i]=-1; int h=0,t=0; q[t++]=s; dist[s]=0;
  while(h<t){ int v=q[h++]; for(int j=0;j<d;j++){ int w=nb[v*d+j]; if(dist[w]<0){ dist[w]=dist[v]+1; q[t++]=w; } } } }
static int adjq(int a,int b){ for(int j=0;j<d;j++) if(nb[a*d+j]==b) return 1; return 0; }
// returns 1 if all extensions of path[0..k] are fine; 0 if undecided; -1 if path complete and violating
static int peel(int k){
  int qk=path[k]; bfs(qk,dq); int lq=dq[U];
  int nR=0; for(int x=0;x<n;x++){ inF[x]=(!inQ[x] && dq[x]+du[x]==lq); }
  for(int c=0;c<=L;c++) lsz[c]=0;
  for(int x=0;x<n;x++){ if(inF[x]) lsz[d0[x]]++; else if(!inQ[x]) nR++; }
  if(nR==0) return k==L ? -1 : 0;
  int st=-1; for(int x=0;x<n;x++) if(!inF[x]&&!inQ[x]){ st=x; break; }
  stamp++; int h=0,t=0; q[t++]=st; mark[st]=stamp;
  while(h<t){ int v=q[h++]; for(int j=0;j<d;j++){ int w=nb[v*d+j]; if(!inF[w]&&!inQ[w]&&mark[w]!=stamp){ mark[w]=stamp; q[t++]=w; } } }
  if(t!=nR) return k==L ? -1 : 0;
  if(k==L) return 1;
  int wh=0, wt=0, need=0;
  for(int x=0;x<n;x++){ safe[x]=0; if(inF[x] && lsz[d0[x]]>=2){ need++; for(int j=0;j<d;j++){ int w=nb[x*d+j]; if(!inF[w]&&!inQ[w]){ safe[x]=1; break; } } if(safe[x]) wl[wt++]=x; } }
  int nsafe=wt;
  while(wh<wt){ int y=wl[wh++];
    for(int j=0;j<d;j++){ int x=nb[y*d+j]; if(!inF[x]||safe[x]||lsz[d0[x]]<2) continue;
      int c=d0[x], ok=0;
      for(int a=0;a<d&&!ok;a++) for(int b=a+1;b<d&&!ok;b++){ int y1=nb[x*d+a], y2=nb[x*d+b];
        if(!inF[y1]||!inF[y2]||!safe[y1]||!safe[y2]) continue; int la=d0[y1], lb=d0[y2];
        if(la==lb) ok=1;
        else if((la-lb==1||lb-la==1) && !adjq(y1,y2)) ok=1;
        else if(la-lb==2||lb-la==2){ // x the only common neighbour of y1,y2 in layer c of F?
          int other=0; for(int i=0;i<d;i++){ int z=nb[y1*d+i]; if(z!=x && inF[z] && d0[z]==c && adjq(z,y2)) other=1; } if(!other) ok=1; } }
      if(ok){ safe[x]=1; wl[wt++]=x; nsafe++; } } }
  return nsafe==need;
}
static void rec(int k){
  if(viol || nodes>NODECAP) return; nodes++;
  int r=peel(k);
  if(r==1) return;
  if(r==-1){ viol=1; vlen=k+1; memcpy(vpath,path,sizeof(int)*(k+1)); return; }
  if(k==L){ viol=1; vlen=k+1; memcpy(vpath,path,sizeof(int)*(k+1)); return; }
  int last=path[k]; int cand[64], nc=0;
  for(int j=0;j<d;j++){ int w=nb[last*d+j]; if(d0[w]==k+1 && du[w]==L-k-1) cand[nc++]=w; }
  for(int i=0;i<nc&&!viol;i++){ path[k+1]=cand[i]; inQ[cand[i]]=1; rec(k+1); inQ[cand[i]]=0; }
}
int main(int argc,char**argv){
  NODECAP=argc>1?atol(argv[1]):1000000; int adjfmt=getenv("FMT")&&!strcmp(getenv("FMT"),"adj");
  char*line=0; size_t cap=0; char id[64]; long ngr=0, nok=0, nviol=0, nunres=0, totnodes=0;
  while(getline(&line,&cap,stdin)>0){
    char*s=line; int off;
    if(adjfmt){ if(sscanf(s,"%63s %d %d%n",id,&n,&d,&off)<3) continue; s+=off; }
    else { if(sscanf(s,"%63s %d%n",id,&n,&off)<2) continue; char*colon=strchr(s,':'); if(!colon) continue; s=colon+1; d=3; }
    if(d>64){ fprintf(stderr,"degree too big %s\n",id); continue; }
    nb=realloc(nb,sizeof(int)*n*d); int **arrs[]={&d0,&du,&dq,&inF,&inQ,&lsz,&safe,&mark,&q,&wl,&path,&vpath};
    for(int i=0;i<12;i++) *arrs[i]=realloc(*arrs[i],sizeof(int)*(n+1));
    int bad=0; for(int i=0;i<n*d;i++){ if(sscanf(s,"%d%n",&nb[i],&off)<1){ bad=1; break; } s+=off; }
    if(bad){ fprintf(stderr,"bad line %s\n",id); continue; }
    ngr++; bfs(0,d0); for(int i=0;i<n;i++){ mark[i]=0; inQ[i]=0; } stamp=0;
    int gviol=0, gunres=0;
    for(U=1;U<n && !gviol;U++){
      bfs(U,du); L=d0[U]; viol=0; nodes=0; path[0]=0; inQ[0]=1; rec(0); inQ[0]=0; totnodes+=nodes;
      if(viol){ gviol=1; printf("VIOLATION %s u=%d path=",id,U); for(int i=0;i<vlen;i++) printf("%d ",vpath[i]); printf("\n"); fflush(stdout); }
      else if(nodes>NODECAP){ gunres=1; printf("UNRESOLVED %s u=%d\n",id,U); fflush(stdout); }
    }
    if(gviol) nviol++; else if(gunres) nunres++; else nok++;
  }
  fprintf(stderr,"graphs=%ld ok=%ld violations=%ld unresolved=%ld nodes=%ld\n",ngr,nok,nviol,nunres,totnodes);
}
