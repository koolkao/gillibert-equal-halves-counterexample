// Fair Traversal checker (Lane D, 27 Nov 2026). Method A (C + nauty).
// For each graph6 line on stdin: connected, n >= 2. Edge orbits of Aut(G) from nauty generators (union-find).
// G is fair  <=>  w = ((n-1)|O_1|/m, ..., (n-1)|O_t|/m)  lies in conv{ c(P) : P Hamiltonian path },
// where c(P)_i = #edges of P in orbit O_i  (average a rational convex combination over Aut(G)).
// Sample Hamiltonian paths (randomized Warnsdorff DFS biased by orbit weights), phase-1 simplex for feasibility;
// if infeasible, the phase-1 dual y separates the sampled vectors from w: search paths with large y.c(P), repeat.
// Output per graph only when not decided FAIR: "UNDECIDED idx g6 t nvec gap" or "NOHAM idx g6".
// Summary on stderr. Usage: ftc [rounds_per_iter] [iters] [nodelimit] [seed]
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
static int connected_mask(const u64*adj, u64 S){
  if(!S) return 0; u64 seen=S&(~S+1), fr=seen;
  while(fr){ u64 nf=0, f=fr; while(f){ int v=__builtin_ctzll(f); f&=f-1; nf|=adj[v]; } nf&=S&~seen; seen|=nf; fr=nf; }
  return seen==S;
}
static int n, m, t; static u64 adj[64]; static int eu[2048], ev[2048], eid[64][64], par[2048], orb[64][64], osize[64];
static int fnd(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
static void autproc(int count, int *perm, int *orbits, int numorbits, int stabvertex, int nn){
  for(int e=0;e<m;e++){ int a=perm[eu[e]], b=perm[ev[e]]; int f=eid[a][b]; int r1=fnd(e), r2=fnd(f); if(r1!=r2) par[r1]=r2; }
}
// ---------- Hamiltonian path sampling ----------
static u64 rs=88172645463325252ULL; static u64 rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static double urand(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
static double pref[64], noise; static long nodes, NL; static int path[64];
static int dfs(int v,int len,u64 vis){
  if(len==n) return 1; if(++nodes>NL) return 0;
  int cand[64], k=0; double key[64]; u64 nb=adj[v]&~vis;
  while(nb){ int w=__builtin_ctzll(nb); nb&=nb-1; int fd=__builtin_popcountll(adj[w]&~vis);
    cand[k]=w; key[k]=fd - pref[orb[v][w]] + urand()*noise; k++; }
  for(int i=1;i<k;i++){ int c=cand[i]; double kk=key[i]; int j=i-1; while(j>=0&&key[j]>kk){key[j+1]=key[j];cand[j+1]=cand[j];j--;} key[j+1]=kk; cand[j+1]=c; }
  for(int i=0;i<k;i++){ int w=cand[i]; path[len]=w; if(dfs(w,len+1,vis|(1ULL<<w))) return 1; if(nodes>NL) return 0; }
  return 0;
}
#define MAXV 3000
static int vecs[MAXV][64], nv;
static int addvec(const int*c){ for(int j=0;j<nv;j++) if(!memcmp(vecs[j],c,sizeof(int)*t)) return 0;
  if(nv>=MAXV) return 0; memcpy(vecs[nv++],c,sizeof(int)*t); return 1; }
static int sample(int start){ nodes=0; path[0]=start; if(!dfs(start,1,1ULL<<start)) return 0;
  int c[64]={0}; for(int i=0;i+1<n;i++) c[orb[path[i]][path[i+1]]]++; addvec(c); return 1; }
// ---------- phase-1 simplex: find lambda>=0, V lambda = w (t rows). Returns infeasibility (sum of artificials), y = duals ----------
static double T[64][MAXV+64+1]; static int basis[64];
static double phase1(const double*w, double*y){
  int R=t, C=nv+R; // columns: nv lambda, R artificials; last column = rhs
  for(int i=0;i<R;i++){ for(int j=0;j<nv;j++) T[i][j]=vecs[j][i]; for(int j=0;j<R;j++) T[i][nv+j]=(i==j); T[i][C]=w[i]; basis[i]=nv+i; }
  // objective row: minimize sum artificials; reduced costs r_j = c_j - sum_i T[i][j] (artificials basic, cost 1)
  static double z[MAXV+64+1];
  for(int j=0;j<=C;j++){ double s=0; for(int i=0;i<R;i++) s+=T[i][j]; z[j]=((j>=nv&&j<C)?1.0:0.0)-s; }
  for(int it=0; it<20000; it++){
    int pc=-1; for(int j=0;j<C;j++) if(z[j]< -1e-10){ pc=j; break; } // Bland
    if(pc<0) break;
    int pr=-1; double best=1e300;
    for(int i=0;i<R;i++) if(T[i][pc]>1e-10){ double r=T[i][C]/T[i][pc]; if(pr<0 || r<best-1e-12 || (fabs(r-best)<=1e-12 && basis[i]<basis[pr])){ best=r; pr=i; } }
    if(pr<0) break; // unbounded cannot happen in phase 1
    double pv=T[pr][pc]; for(int j=0;j<=C;j++) T[pr][j]/=pv;
    for(int i=0;i<R;i++) if(i!=pr && T[i][pc]!=0){ double f=T[i][pc]; for(int j=0;j<=C;j++) T[i][j]-=f*T[pr][j]; }
    { double f=z[pc]; for(int j=0;j<=C;j++) z[j]-=f*T[pr][j]; }
    basis[pr]=pc;
  }
  for(int i=0;i<R;i++) y[i]=1.0-z[nv+i];
  // verify: lambda from basis, residual of V lambda = w
  static double lam[MAXV]; for(int j=0;j<nv;j++) lam[j]=0; double neg=0;
  for(int i=0;i<R;i++) if(basis[i]<nv){ lam[basis[i]]=T[i][C]; if(T[i][C]<neg) neg=T[i][C]; }
  double res=0; for(int i=0;i<R;i++){ double s=0; for(int j=0;j<nv;j++) s+=vecs[j][i]*lam[j]; if(fabs(s-w[i])>res) res=fabs(s-w[i]); }
  if(-z[C]<1e-9 && (res>1e-7 || neg<-1e-9)){ fprintf(stderr,"LP verify fail res=%g neg=%g\n",res,neg); return 1; }
  return -z[C];
}
int main(int argc,char**argv){
  int rounds=argc>1?atoi(argv[1]):40, iters=argc>2?atoi(argv[2]):30; NL=argc>3?atol(argv[3]):100000; rs^=argc>4?atoll(argv[4]):7;
  static char line[1<<16]; long idx=0, ngr=0, nconn=0, nfair=0, nund=0, nnoham=0, net=0;
  DYNALLSTAT(graph,g,g_sz); DYNALLSTAT(int,lab,lab_sz); DYNALLSTAT(int,ptn,ptn_sz); DYNALLSTAT(int,orbits,orbits_sz);
  static DEFAULTOPTIONS_GRAPH(options); statsblk stats; options.userautomproc=autproc;
  while(fgets(line,sizeof line,stdin)){
    idx++; line[strcspn(line,"\r\n")]=0; n=parse_g6(line,adj); if(n<0){ fprintf(stderr,"bad line %ld\n",idx); continue; }
    ngr++; u64 ALL=(1ULL<<n)-1; if(n<2 || !connected_mask(adj,ALL)) continue; nconn++;
    m=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if((adj[i]>>j)&1){ eu[m]=i; ev[m]=j; eid[i][j]=eid[j][i]=m; par[m]=m; m++; }
    int mm=SETWORDSNEEDED(n); nauty_check(WORDSIZE,mm,n,NAUTYVERSIONID);
    DYNALLOC2(graph,g,g_sz,mm,n,"m"); DYNALLOC1(int,lab,lab_sz,n,"m"); DYNALLOC1(int,ptn,ptn_sz,n,"m"); DYNALLOC1(int,orbits,orbits_sz,n,"m");
    EMPTYGRAPH(g,mm,n); for(int e=0;e<m;e++) ADDONEEDGE(g,eu[e],ev[e],mm);
    densenauty(g,lab,ptn,orbits,&options,&stats,mm,n,NULL);
    int vt=1; for(int i=0;i<n;i++) if(orbits[i]!=orbits[0]) vt=0;
    if(!vt){ printf("NOTVT %ld %s\n",idx,line); fflush(stdout); continue; }
    int root[2048]; for(int e=0;e<m;e++) root[e]=-1; t=0; for(int i=0;i<64;i++) osize[i]=0;
    static int rl[2048]; for(int e=0;e<m;e++){ int r=fnd(e); if(root[r]<0) root[r]=t++; rl[e]=root[r]; osize[rl[e]]++; }
    for(int e=0;e<m;e++) orb[eu[e]][ev[e]]=orb[ev[e]][eu[e]]=rl[e];
    double w[64]; for(int i=0;i<t;i++) w[i]=(double)(n-1)*osize[i]/m;
    if(getenv("FT_TEST")){ for(int i=0;i<t;i++) w[i]=0; w[0]=n-1; }
    nv=0; int found=0;
    for(int i=0;i<t;i++) pref[i]=0; noise=0.5;
    for(int r=0;r<5 && !found;r++) found|=sample(0);
    if(!found){ NL*=20; for(int r=0;r<5 && !found;r++){ noise=2; found|=sample(r%n); } NL/=20; }
    if(!found){ nnoham++; printf("NOHAM %ld %s\n",idx,line); fflush(stdout); continue; }
    if(t==1){ nfair++; net++; continue; }
    // initial diverse samples
    for(int r=0;r<rounds;r++){ for(int i=0;i<t;i++) pref[i]=(urand()*2-1)*3; noise=1.0; sample(0); }
    double y[64], gap=1; int decided=0;
    for(int it=0; it<iters; it++){
      gap=phase1(w,y);
      if(gap<1e-9){ decided=1; break; }
      double ym=0; for(int i=0;i<t;i++) if(fabs(y[i])>ym) ym=fabs(y[i]); if(ym==0) ym=1;
      int before=nv;
      for(int r=0;r<rounds;r++){ double beta=1+urand()*6; for(int i=0;i<t;i++) pref[i]=beta*y[i]/ym; noise=0.3+urand()*1.5; sample(r%3==0?0:(int)(rnd()%n)); }
      if(nv==before && nv>=MAXV) break;
    }
    if(decided) nfair++; else { nund++; printf("UNDECIDED %ld %s t=%d nvec=%d gap=%.3g\n",idx,line,t,nv,gap); fflush(stdout); }
  }
  fprintf(stderr,"graphs=%ld connected=%ld fair=%ld (edge-transitive %ld) undecided=%ld noham=%ld\n",ngr,nconn,nfair,net,nund,nnoham);
}
