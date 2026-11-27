// Equal Halves fast split finder (Lane D, 27 Nov 2026). Input: graph6 lines (even n <= 62). For each graph, tries to
// FIND a valid split (A, B = V\A, both induced halves connected and isomorphic); a graph it cannot settle is "HARD".
//  (1) automorphism route: random elements sigma of Aut(G) (product replacement on nauty generators). If every cycle of
//      sigma has even length, any A taking alternate points of each cycle has sigma(A) = B, so G[A] ~ G[B]. Choose the
//      cycle phases by random restarts + hill climbing on (#components of G[A]) + (#components of G[B]).
//  (2) random route: grow random connected A (|A| = n/2) from vertex 0, require G[B] connected, compare nauty
//      canonical forms of G[A] and G[B].
// Every FOUND split is re-verified here (sigma automorphism and sigma(A)=B, or canonical forms equal).
// Output: "FOUND aut|rand idx mask" or "HARD idx g6". Usage: ehs [nelements] [phase_tries] [rand_tries] [seed]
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
static int ncomp(const u64*adj, u64 S){ int c=0; while(S){ u64 seen=S&(~S+1), fr=seen;
    while(fr){ u64 nf=0, f=fr; while(f){ int v=__builtin_ctzll(f); f&=f-1; nf|=adj[v]; } nf&=S&~seen; seen|=nf; fr=nf; }
    S&=~seen; c++; } return c; }
static int n; static u64 adj[64], ALL;
static int gens[200][64], ng;
static void autproc(int count, int *perm, int *orbits, int numorbits, int stabvertex, int nn){ if(ng<200){ memcpy(gens[ng],perm,sizeof(int)*n); ng++; } }
static u64 rs=88172645463325252ULL; static u64 rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static int isaut(const int*p){ for(int i=0;i<n;i++){ u64 im=0, a=adj[i]; while(a){ int j=__builtin_ctzll(a); a&=a-1; im|=1ULL<<p[j]; } if(im!=adj[p[i]]) return 0; } return 1; }
static void canon_induced(u64 S, graph*out, int*k){ // canonical form of G[S]
  int vs[64], m=0; u64 s=S; while(s){ vs[m++]=__builtin_ctzll(s); s&=s-1; }
  graph g[64], cg[64]; int lab[64], ptn[64], orb[64]; static DEFAULTOPTIONS_GRAPH(opt); statsblk st; opt.getcanon=TRUE;
  EMPTYGRAPH(g,1,m); for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) if((adj[vs[i]]>>vs[j])&1) ADDONEEDGE(g,i,j,1);
  densenauty(g,lab,ptn,orb,&opt,&st,1,m,cg); memcpy(out,cg,sizeof(graph)*m); *k=m; }
static int iso_halves(u64 A){ graph ca[64], cb[64]; int ka, kb; canon_induced(A,ca,&ka); canon_induced(ALL&~A,cb,&kb);
  return ka==kb && !memcmp(ca,cb,sizeof(graph)*ka); }
int main(int argc,char**argv){
  int nel=argc>1?atoi(argv[1]):3000, ptries=argc>2?atoi(argv[2]):30, rtries=argc>3?atoi(argv[3]):20000; rs^=argc>4?atoll(argv[4]):1;
  static char line[1<<16]; long idx=0, nf_aut=0, nf_rand=0, nhard=0;
  graph g[64]; int lab[64], ptn[64], orbits[64]; static DEFAULTOPTIONS_GRAPH(options); statsblk stats; options.userautomproc=autproc;
  while(fgets(line,sizeof line,stdin)){
    // line = "g6" or "idx g6" (census index kept for output)
    char*tok=strtok(line," \t\r\n"); char*tok2=strtok(NULL," \t\r\n"); char*g6=tok; idx++; long cidx=idx;
    if(tok2){ cidx=atol(tok); g6=tok2; }
    n=parse_g6(g6,adj); if(n<0||n%2){ printf("SKIP %ld\n",idx); continue; }
    ALL=(1ULL<<n)-1; int h=n/2;
    EMPTYGRAPH(g,1,n); for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if((adj[i]>>j)&1) ADDONEEDGE(g,i,j,1);
    ng=0; densenauty(g,lab,ptn,orbits,&options,&stats,1,n,NULL);
    int found=0; u64 FA=0; const char*how="";
    // (1) automorphism route: product replacement with 10 slots
    int slot[10][64], ns=10; for(int s=0;s<ns;s++){ if(ng) memcpy(slot[s],gens[s%ng],sizeof(int)*n); else for(int i=0;i<n;i++) slot[s][i]=i; }
    int acc[64]; for(int i=0;i<n;i++) acc[i]=i;
    for(int e=0;e<nel && !found && ng;e++){
      int a=rnd()%ns, b=rnd()%ns; if(a==b) b=(b+1)%ns; int tmp[64];
      for(int i=0;i<n;i++) tmp[i]=slot[b][slot[a][i]]; memcpy(slot[a],tmp,sizeof(int)*n); // slot[a] = slot[a] then slot[b]
      for(int i=0;i<n;i++) tmp[i]=slot[a][acc[i]]; memcpy(acc,tmp,sizeof(int)*n);
      // cycle decomposition of acc
      int cyc[64][64], cl[64], nc=0, ok=1; u64 seen=0;
      for(int i=0;i<n && ok;i++) if(!((seen>>i)&1)){ int L=0, v=i; do{ cyc[nc][L++]=v; seen|=1ULL<<v; v=acc[v]; }while(v!=i); if(L%2) ok=0; cl[nc++]=L; }
      if(!ok) continue;
      u64 part[64][2]; for(int c=0;c<nc;c++){ part[c][0]=part[c][1]=0; for(int j=0;j<cl[c];j++) part[c][j&1]|=1ULL<<cyc[c][j]; }
      for(int tr=0;tr<ptries && !found;tr++){
        int ph[64]; u64 A=0; for(int c=0;c<nc;c++){ ph[c]=rnd()&1; A|=part[c][ph[c]]; }
        int sc=ncomp(adj,A)+ncomp(adj,ALL&~A);
        for(int step=0; step<4*nc && sc>2; step++){ int best=-1, bs=sc; int st=rnd()%nc;
          for(int q=0;q<nc;q++){ int c=(st+q)%nc; u64 A2=(A&~part[c][ph[c]])|part[c][1-ph[c]]; int s2=ncomp(adj,A2)+ncomp(adj,ALL&~A2); if(s2<bs){bs=s2; best=c;} }
          if(best<0) break; A=(A&~part[best][ph[best]])|part[best][1-ph[best]]; ph[best]^=1; sc=bs; }
        if(sc==2){ // verify
          u64 im=0, a=A; while(a){ int v=__builtin_ctzll(a); a&=a-1; im|=1ULL<<acc[v]; }
          if(isaut(acc) && im==(ALL&~A) && __builtin_popcountll(A)==h && ncomp(adj,A)==1 && ncomp(adj,ALL&~A)==1){ found=1; FA=A; how="aut"; }
          else { fprintf(stderr,"verify failed idx %ld\n",idx); }
        }
      }
    }
    if(found) nf_aut++;
    // (2) random connected growth
    for(int r=0;r<rtries && !found;r++){
      u64 A=1ULL<<(rnd()%n); int k=1;
      while(k<h){ u64 fr=0, s=A; while(s){ int v=__builtin_ctzll(s); s&=s-1; fr|=adj[v]; } fr&=ALL&~A; int c=__builtin_popcountll(fr), pick=rnd()%c;
        while(pick--) fr&=fr-1; A|=fr&(~fr+1); k++; }
      if(ncomp(adj,ALL&~A)!=1) continue;
      if(iso_halves(A)){ found=1; FA=A; how="rand"; nf_rand++; }
    }
    if(found) printf("FOUND %s %ld %llx\n",how,cidx,FA); else { nhard++; printf("HARD %ld %s\n",cidx,g6); }
    fflush(stdout);
  }
  fprintf(stderr,"graphs=%ld found_aut=%ld found_rand=%ld hard=%ld\n",idx,nf_aut,nf_rand,nhard);
}
