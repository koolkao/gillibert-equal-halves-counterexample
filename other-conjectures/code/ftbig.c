// Fair Traversal checker for large sparse VT graphs (Lane D, 27 Nov 2026). Input: cvt lines
//   "id n f1 f2 f3 f4 f5 f6 f7 : nbr lists" (d nbrs per vertex, 0-based), or with FMT=adj "n d nbrs..." lines.
// Edge orbits of Aut(G) from nauty generators (union-find). G fair <=> w=((n-1)|O_i|/m)_i in conv{c(P)}, P Ham path.
// Ham paths: Posa extension-rotation from random starts; then simulated annealing over rotations (Ham path -> Ham path)
// maximizing y.c(P) for LP-dual y (column generation, phase-1 simplex as in ../ft/ftc.c, solution re-verified).
// Output only when not FAIR: "UNDECIDED id t nvec gap" / "NOHAM id" / "NOTVT id". Summary on stderr.
// Usage: ftbig [iters] [anneal_moves_per_n] [seed]
#include "nauty.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long long u64;
#define MAXD 16
static int n, d, m, t; static int *nb, *eidx, *par, *orbe, *osize; // nb[v*d+k], eidx[v*d+k] edge id
static int fnd(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
static int edge_of(int a,int b){ for(int k=0;k<d;k++) if(nb[a*d+k]==b) return eidx[a*d+k]; return -1; }
static void autproc(int count,int*perm,int*orbits,int numorbits,int stabvertex,int nn){
  for(int v=0;v<n;v++) for(int k=0;k<d;k++){ int w=nb[v*d+k]; if(w<v) continue; int e=eidx[v*d+k];
    int f=edge_of(perm[v],perm[w]); int r1=fnd(e), r2=fnd(f); if(r1!=r2) par[r1]=r2; }
}
static u64 rs=88172645463325252ULL; static u64 rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static double urand(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
static int *p, *pos, *psave; // path and positions (pos=-1 unvisited)
static void rev(int a,int b){ while(a<b){ int x=p[a], y=p[b]; p[a]=y; p[b]=x; pos[y]=a; pos[x]=b; a++; b--; } }
// Posa: returns 1 if a Ham path is in p[0..n-1]
static int posa(long limit){
  for(int v=0;v<n;v++) pos[v]=-1; int len=1; p[0]=rnd()%n; pos[p[0]]=0;
  for(long it=0; it<limit; it++){
    if(len==n) return 1;
    int e=p[len-1]; int cand[MAXD], k=0, best=1<<30;
    for(int j=0;j<d;j++){ int w=nb[e*d+j]; if(pos[w]<0){ int fd=0; for(int q=0;q<d;q++) if(pos[nb[w*d+q]]<0) fd++; fd=fd*4+(int)(rnd()%3);
        if(fd<best){ best=fd; k=0; } if(fd==best) cand[k++]=w; } }
    if(k){ int w=cand[rnd()%k]; p[len]=w; pos[w]=len; len++; continue; }
    if(rnd()%2){ rev(0,len-1); e=p[len-1]; }
    int c2[MAXD]; k=0; for(int j=0;j<d;j++){ int w=nb[e*d+j]; if(pos[w]>=0 && pos[w]<len-2) c2[k++]=w; }
    if(!k) continue; int u=c2[rnd()%k]; rev(pos[u]+1,len-1);
  }
  return len==n;
}
// Warnsdorff DFS with node limit (fast on long thin graphs where Posa wanders); fills p/pos
static long wnodes, WNL;
static int wdfs(int v,int len){
  if(len==n) return 1; if(++wnodes>WNL) return 0;
  int cand[MAXD], key[MAXD], k=0;
  for(int j=0;j<d;j++){ int w=nb[v*d+j]; if(pos[w]<0){ int fd=0; for(int q=0;q<d;q++) if(pos[nb[w*d+q]]<0) fd++; cand[k]=w; key[k]=fd*8+(int)(rnd()%8); k++; } }
  for(int i=1;i<k;i++){ int c=cand[i], kk=key[i], j=i-1; while(j>=0&&key[j]>kk){ key[j+1]=key[j]; cand[j+1]=cand[j]; j--; } key[j+1]=kk; cand[j+1]=c; }
  for(int i=0;i<k;i++){ int w=cand[i]; p[len]=w; pos[w]=len; if(wdfs(w,len+1)) return 1; pos[w]=-1; if(wnodes>WNL) return 0; }
  return 0;
}
static int findham(void){
  for(int r=0;r<10;r++){ for(int v=0;v<n;v++) pos[v]=-1; int s0=rnd()%n; p[0]=s0; pos[s0]=0; wnodes=0; WNL=50L*n+1000; if(wdfs(s0,1)) return 1; }
  for(int r=0;r<20;r++) if(posa(200L*n*n+100000)) return 1;
  return 0;
}
static double *y; static int *cvec;
static long nbadpath; static int *chk;
// returns 1 and fills c iff p[0..n-1] is a Hamiltonian path (permutation, consecutive vertices adjacent); review fix v1.2
static int cnt(int*c){ for(int i=0;i<t;i++) c[i]=0; for(int v=0;v<n;v++) chk[v]=0;
  for(int i=0;i<n;i++){ if(p[i]<0||p[i]>=n||chk[p[i]]){ nbadpath++; return 0; } chk[p[i]]=1; }
  for(int i=0;i+1<n;i++){ int e=edge_of(p[i],p[i+1]); if(e<0){ nbadpath++; return 0; } c[orbe[e]]++; }
  return 1; }
// annealing over rotations of a Ham path maximizing y.c
static void anneal(long moves,double T0){
  double cur=0; int c[64]; cnt(c); for(int i=0;i<t;i++) cur+=y[i]*c[i];
  for(long it=0; it<moves; it++){
    double T=T0*(1.0-(double)it/moves)+1e-9;
    if(rnd()%2) rev(0,n-1);
    int e=p[n-1]; int j=rnd()%d; int u=nb[e*d+j]; int i=pos[u]; if(i>=n-2) continue;
    double del=y[orbe[edge_of(u,e)]]-y[orbe[edge_of(u,p[i+1])]];
    if(del>=0 || urand()<exp(del/T)){ rev(i+1,n-1); cur+=del; }
  }
}
#define MAXV 3000
static int vecs[MAXV][64], nv;
static int addvec(const int*c){ for(int j=0;j<nv;j++) if(!memcmp(vecs[j],c,sizeof(int)*t)) return 0;
  if(nv>=MAXV) return 0; memcpy(vecs[nv++],c,sizeof(int)*t); return 1; }
static double T[64][MAXV+64+1]; static int basis[64];
static double phase1(const double*w, double*yy){
  int R=t, C=nv+R;
  for(int i=0;i<R;i++){ for(int j=0;j<nv;j++) T[i][j]=vecs[j][i]; for(int j=0;j<R;j++) T[i][nv+j]=(i==j); T[i][C]=w[i]; basis[i]=nv+i; }
  static double z[MAXV+64+1];
  for(int j=0;j<=C;j++){ double s=0; for(int i=0;i<R;i++) s+=T[i][j]; z[j]=((j>=nv&&j<C)?1.0:0.0)-s; }
  for(int it=0; it<20000; it++){
    int pc=-1; for(int j=0;j<C;j++) if(z[j]< -1e-10){ pc=j; break; }
    if(pc<0) break;
    int pr=-1; double best=1e300;
    for(int i=0;i<R;i++) if(T[i][pc]>1e-10){ double r=T[i][C]/T[i][pc]; if(pr<0 || r<best-1e-12 || (fabs(r-best)<=1e-12 && basis[i]<basis[pr])){ best=r; pr=i; } }
    if(pr<0) break;
    double pv=T[pr][pc]; for(int j=0;j<=C;j++) T[pr][j]/=pv;
    for(int i=0;i<R;i++) if(i!=pr && T[i][pc]!=0){ double f=T[i][pc]; for(int j=0;j<=C;j++) T[i][j]-=f*T[pr][j]; }
    { double f=z[pc]; for(int j=0;j<=C;j++) z[j]-=f*T[pr][j]; }
    basis[pr]=pc;
  }
  for(int i=0;i<R;i++) yy[i]=1.0-z[nv+i];
  static double lam[MAXV]; for(int j=0;j<nv;j++) lam[j]=0; double neg=0;
  for(int i=0;i<R;i++) if(basis[i]<nv){ lam[basis[i]]=T[i][C]; if(T[i][C]<neg) neg=T[i][C]; }
  double res=0; for(int i=0;i<R;i++){ double s=0; for(int j=0;j<nv;j++) s+=vecs[j][i]*lam[j]; if(fabs(s-w[i])>res) res=fabs(s-w[i]); }
  if(-z[C]<1e-9 && (res>1e-7 || neg<-1e-9)){ fprintf(stderr,"LP verify fail res=%g neg=%g\n",res,neg); return 1; }
  return -z[C];
}
int main(int argc,char**argv){
  int iters=argc>1?atoi(argv[1]):40; double amul=argc>2?atof(argv[2]):20; rs^=argc>3?atoll(argv[3]):7;
  int adjfmt=getenv("FMT")&&!strcmp(getenv("FMT"),"adj");
  static char *line; size_t cap=0; long ngr=0, nfair=0, nund=0, nnoham=0, net=0, nnvt=0;
  DYNALLSTAT(graph,g,g_sz); DYNALLSTAT(int,lab,lab_sz); DYNALLSTAT(int,ptn,ptn_sz); DYNALLSTAT(int,orbits,orbits_sz);
  static DEFAULTOPTIONS_GRAPH(options); statsblk stats; options.userautomproc=autproc;
  char id[64];
  while(getline(&line,&cap,stdin)>0){
    char*s=line; int off;
    if(adjfmt){ if(sscanf(s,"%63s %d %d%n",id,&n,&d,&off)<3) continue; s+=off; }
    else { int dummy; if(sscanf(s,"%63s %d%n",id,&n,&off)<2) continue; char*colon=strchr(s,':'); if(!colon) continue; s=colon+1; d=3; }
    ngr++; m=n*d/2;
    nb=realloc(nb,sizeof(int)*n*d); eidx=realloc(eidx,sizeof(int)*n*d); par=realloc(par,sizeof(int)*m); orbe=realloc(orbe,sizeof(int)*m);
    osize=realloc(osize,sizeof(int)*m); p=realloc(p,sizeof(int)*n); pos=realloc(pos,sizeof(int)*n); psave=realloc(psave,sizeof(int)*n); chk=realloc(chk,sizeof(int)*n);
    int bad=0; for(int i=0;i<n*d;i++){ if(sscanf(s,"%d%n",&nb[i],&off)<1){ bad=1; break; } s+=off; }
    if(bad){ fprintf(stderr,"bad line %s\n",id); continue; }
    int ec=0; for(int v=0;v<n;v++) for(int k=0;k<d;k++){ int w=nb[v*d+k]; if(v<w){ eidx[v*d+k]=ec++; } }
    for(int v=0;v<n;v++) for(int k=0;k<d;k++){ int w=nb[v*d+k]; if(v>w){ int f=-1; for(int q=0;q<d;q++) if(nb[w*d+q]==v) f=eidx[w*d+q]; eidx[v*d+k]=f; if(f<0) bad=1; } }
    if(bad||ec!=m){ fprintf(stderr,"asym %s\n",id); continue; }
    for(int e=0;e<m;e++) par[e]=e;
    int mm=SETWORDSNEEDED(n); nauty_check(WORDSIZE,mm,n,NAUTYVERSIONID);
    DYNALLOC2(graph,g,g_sz,mm,n,"m"); DYNALLOC1(int,lab,lab_sz,n,"m"); DYNALLOC1(int,ptn,ptn_sz,n,"m"); DYNALLOC1(int,orbits,orbits_sz,n,"m");
    EMPTYGRAPH(g,mm,n); for(int v=0;v<n;v++) for(int k=0;k<d;k++) if(v<nb[v*d+k]) ADDONEEDGE(g,v,nb[v*d+k],mm);
    densenauty(g,lab,ptn,orbits,&options,&stats,mm,n,NULL);
    int vt=1; for(int i=0;i<n;i++) if(orbits[i]!=orbits[0]) vt=0;
    if(!vt){ nnvt++; printf("NOTVT %s\n",id); fflush(stdout); continue; }
    int *root=malloc(sizeof(int)*m); for(int e=0;e<m;e++) root[e]=-1; t=0;
    for(int e=0;e<m;e++){ int r=fnd(e); if(root[r]<0) root[r]=t++; orbe[e]=root[r]; } free(root);
    if(t>64){ printf("MANYORB %s t=%d\n",id,t); continue; }
    for(int i=0;i<t;i++) osize[i]=0; for(int e=0;e<m;e++) osize[orbe[e]]++;
    double w[64]; for(int i=0;i<t;i++) w[i]=(double)(n-1)*osize[i]/m;
    if(getenv("FT_TEST")){ for(int i=0;i<t;i++) w[i]=0; w[0]=n-1; }
    int found=findham();
    if(!found){ nnoham++; printf("NOHAM %s\n",id); fflush(stdout); continue; }
    if(t==1){ nfair++; net++; continue; }
    y=realloc(y,sizeof(double)*64); nv=0; int c[64];
    // initial: random directions
    if(cnt(c)) addvec(c);
    for(int r=0;r<2*t;r++){ for(int i=0;i<t;i++) y[i]=0; y[r/2]=(r%2)?-1:1; anneal((long)(amul*n/10),0.3); if(cnt(c)) addvec(c); }
    double yy[64], gap=1; int decided=0;
    for(int it=0; it<iters; it++){
      gap=phase1(w,yy); if(gap<1e-9){ decided=1; break; }
      double ym=0; for(int i=0;i<t;i++) if(fabs(yy[i])>ym) ym=fabs(yy[i]); if(ym==0) ym=1;
      for(int r=0;r<4;r++){ double beta=1+urand()*4; for(int i=0;i<t;i++) y[i]=beta*yy[i]/ym;
        if(r==3){ memcpy(psave,p,sizeof(int)*n); if(!findham()){ memcpy(p,psave,sizeof(int)*n); for(int v=0;v<n;v++) pos[v]=-1; for(int i=0;i<n;i++) pos[p[i]]=i; } }
        anneal((long)(amul*n*(1+it)/4),0.3+urand()); if(cnt(c)) addvec(c); }
    }
    if(decided) nfair++; else { nund++; printf("UNDECIDED %s t=%d nvec=%d gap=%.3g\n",id,t,nv,gap); fflush(stdout); }
  }
  fprintf(stderr,"graphs=%ld fair=%ld (edge-transitive %ld) undecided=%ld noham=%ld notvt=%ld badpaths=%ld\n",ngr,nfair,net,nund,nnoham,nnvt,nbadpath);
}
