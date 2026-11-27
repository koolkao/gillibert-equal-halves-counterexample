// Geodesic Deletion check for large sparse VT graphs (Lane D, 27 Nov 2026). Input: cvt lines (see ftbig.c), or
// FMT=adj "id n d nbrs...". Every geodesic is the image of one starting at vertex 0 (vertex-transitivity), so DFS over
// all geodesics from 0 (each prefix is a geodesic) and test that G - V(P) is connected (BFS). Graphs whose geodesic
// count from 0 (sum of shortest-path counts sigma(0,v)) exceeds CAP are reported as SKIP (not checked).
// Output: "VIOLATION id path..." / "SKIP id count"; summary on stderr. Usage: geobig [CAP]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, d, *nb, *dist, *rem, *mark, *q, *path, stamp; static long ngeo; static int viol, vlen, *vpath;
static int connected_rest(int len){
  int start=-1; for(int k=0;k<len&&start<0;k++) for(int j=0;j<d;j++){ int w=nb[path[k]*d+j]; if(!rem[w]){ start=w; break; } }
  if(start<0) return (n-len)==0 ? 2 : 0;
  stamp++; int h=0,t=0; q[t++]=start; mark[start]=stamp;
  while(h<t){ int v=q[h++]; for(int j=0;j<d;j++){ int w=nb[v*d+j]; if(!rem[w] && mark[w]!=stamp){ mark[w]=stamp; q[t++]=w; } } }
  return t==n-len;
}
static void dfs(int last,int len){
  ngeo++;
  int c=connected_rest(len);
  if(c!=1 && !viol){ viol=c==2?2:1; vlen=len; memcpy(vpath,path,sizeof(int)*len); return; }
  for(int j=0;j<d;j++){ int w=nb[last*d+j]; if(dist[w]==dist[last]+1){ path[len]=w; rem[w]=1; dfs(w,len+1); rem[w]=0; if(viol) return; } }
}
int main(int argc,char**argv){
  double CAP=argc>1?atof(argv[1]):2e6; int adjfmt=getenv("FMT")&&!strcmp(getenv("FMT"),"adj");
  char*line=0; size_t cap=0; char id[64]; long ngr=0, nskip=0, nviol=0; double tot=0;
  while(getline(&line,&cap,stdin)>0){
    char*s=line; int off;
    if(adjfmt){ if(sscanf(s,"%63s %d %d%n",id,&n,&d,&off)<3) continue; s+=off; }
    else { if(sscanf(s,"%63s %d%n",id,&n,&off)<2) continue; char*colon=strchr(s,':'); if(!colon) continue; s=colon+1; d=3; }
    nb=realloc(nb,sizeof(int)*n*d); dist=realloc(dist,sizeof(int)*n); rem=realloc(rem,sizeof(int)*n); mark=realloc(mark,sizeof(int)*n);
    q=realloc(q,sizeof(int)*n); path=realloc(path,sizeof(int)*n); vpath=realloc(vpath,sizeof(int)*n);
    int bad=0; for(int i=0;i<n*d;i++){ if(sscanf(s,"%d%n",&nb[i],&off)<1){ bad=1; break; } s+=off; }
    if(bad){ fprintf(stderr,"bad line %s\n",id); continue; }
    ngr++;
    double *sig=malloc(sizeof(double)*n); for(int i=0;i<n;i++){ dist[i]=-1; sig[i]=0; rem[i]=0; mark[i]=0; }
    int h=0,t=0; q[t++]=0; dist[0]=0; sig[0]=1;
    while(h<t){ int v=q[h++]; for(int j=0;j<d;j++){ int w=nb[v*d+j]; if(dist[w]<0){ dist[w]=dist[v]+1; q[t++]=w; } if(dist[w]==dist[v]+1) sig[w]+=sig[v]; } }
    double cnt=0; for(int i=0;i<n;i++) cnt+=sig[i]; free(sig);
    if(t!=n){ fprintf(stderr,"disconnected %s\n",id); continue; }
    if(cnt>CAP){ nskip++; printf("SKIP %s %.3g\n",id,cnt); fflush(stdout); continue; }
    ngeo=0; viol=0; stamp=0; path[0]=0; rem[0]=1; dfs(0,1); rem[0]=0; tot+=ngeo;
    if(viol){ nviol++; printf("VIOLATION %s type=%d path=",id,viol); for(int i=0;i<vlen;i++) printf("%d ",vpath[i]); printf("\n"); fflush(stdout); }
  }
  fprintf(stderr,"graphs=%ld checked=%ld skipped=%ld geodesics_from_0=%.0f violations=%ld\n",ngr,ngr-nskip,nskip,tot,nviol);
}
