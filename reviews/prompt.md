Do NOT use any tools or run any commands; answer purely from reasoning.

Context: we write machine-checked Lean 4 / Mathlib proofs and statements for Left to Solve (lefttosolve.com). Proofs
are checked by CI on Lean v4.33.1 / mathlib 0df444a; our local development uses Mathlib v4.36. Only the axioms
propext, Classical.choice and Quot.sound are allowed. Correctness and faithfulness to the mathematical source matter
more than speed.

We claim a counterexample to Gillibert's Equal Halves conjecture (2026): a connected vertex-transitive graph on 28 vertices (graph6 given) with no partition into two nonempty sets inducing connected isomorphic subgraphs. Review: (1) is the WLOG 0 in A valid; (2) are the enumerations in ehx.c and eh_indep.py exhaustive and correct (Gosper loop, combinations range, connectivity, invariants are genuine isomorphism invariants); (3) any reason the census graph might not be vertex-transitive or the statement might be misread; (4) do you know of literature stating this conjecture fails or of a known 28-vertex non-Cayley graph with this property? Be concrete about any bug.

Be specific and skeptical, and cite file and line where relevant. Skip generic advice.

===== FILE code/witness_equal_halves.md =====
# Claimed counterexample to Gillibert's Equal Halves conjecture (PR #337 statement)

Statement (PR #337 / equal_halves_conjecture.tex): every finite connected vertex-transitive graph G of even order has a
partition V = A ⊔ B, A, B nonempty, with G[A] and G[B] connected and isomorphic (so |A| = |B| = n/2).

Witness W: n = 28, 9-regular, 126 edges, |Aut(W)| = 56 (pynauty), one vertex orbit (vertex-transitive), connected.
graph6: [saCkZ@gj?E?Q?CH@AXGfPHXDGhKQgiX?MJ?Cj`GQ{EMAOcYH?pEMEEEWTGaUI`C
Holt–Royle census (Zenodo 4010122): alltrans28.tar, file alltrans28_k=09.gz, line 462.
Structure: W is isomorphic to a union of three AGL(1,8)-orbital graphs on the 28 two-subsets of GF(8)
(GF(8) = F2[x]/(x^3+x+1); AGL(1,8) of order 56 acts on 2-subsets with point stabilizer of order 2). Not Cayley
(no fixed-point-free involutive automorphism exists; a Cayley graph of even order always has one).

Method A (C, ehx.c): all C(27,13) = 20,058,300 sets A with vertex 0 ∈ A (WLOG, swap A and B), |A| = 14.
19,817,724 have both G[A], G[B] connected; none passes the invariant filter (sorted triples (deg, 2·triangles,
sum of neighbour degrees) inside the induced subgraph), so no isomorphic split exists.
Method B (pure Python, eh_indep.py, shares no code): same enumeration via itertools.combinations; both connected:
19,817,724 (identical count); 363,834 have equal induced degree sequences; networkx VF2 isomorphism on each: 0.
Also: eh.c exhaustive backtracking finds no fixed-point-free involutive automorphism; 20,000 random connected splits failed.
Same pipeline on 11 other hard 28-vertex graphs and all VT graphs on <= 26 vertices finds splits (sanity).
Other zero-candidate graphs on 28 vertices (method A; B in progress): census idx 2659, 4091, 4355, 21479, 21933, 23293, 24010
(concatenated k=00..27 order), including complement-type partners of degrees 10, 17, 18 and two with |Aut| = 504.

===== FILE code/ehx.c =====
// Equal halves exhaustive: all A with 0 in A, |A| = n/2, G[A] and G[A^c] connected, matching vertex invariants.
// Prints candidate masks (hex) for exact isomorphism testing downstream; stops after maxout candidates.
#include <stdio.h>
#include <stdlib.h>
#include "g6.h"
static u64 adj[64]; static int n;
static int cmpu(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y;}
static void inv(u64 S, u64*out){ int k=0; u64 s=S; while(s){int v=__builtin_ctzll(s); s&=s-1; u64 N=adj[v]&S; int d=__builtin_popcountll(N);
    int tri=0, d2=0; u64 t=N; while(t){int w=__builtin_ctzll(t); t&=t-1; tri+=__builtin_popcountll(adj[w]&N); d2+=__builtin_popcountll(adj[w]&S);} out[k++]=((u64)d<<40)|((u64)tri<<20)|(u64)d2; }
  qsort(out,k,8,cmpu); }
int main(int argc,char**argv){ char line[4096]; long maxout=argc>1?atol(argv[1]):1000000;
  while(fgets(line,sizeof line,stdin)){ line[strcspn(line,"\r\n")]=0; n=parse_g6(line,adj); int h=n/2; u64 ALL=(1ULL<<n)-1;
    long cnt=0, conn=0, cand=0; u64 ia[64], ib[64];
    // choose h-1 vertices among 1..n-1: masks over bits 0..n-2, then shift by 1 and add vertex 0
    u64 c=(1ULL<<(h-1))-1, lim=1ULL<<(n-1);
    while(c<lim){ u64 A=(c<<1)|1ULL, B=ALL&~A; cnt++;
      if(connected_mask(adj,A)&&connected_mask(adj,B)){ conn++; inv(A,ia); inv(B,ib);
        if(!memcmp(ia,ib,8*h)){ cand++; if(cand<=maxout) printf("%s %llx\n",line,(unsigned long long)A); } }
      if(c==0) break; u64 u=c&-c, v=c+u; c=v+(((v^c)/u)>>2);
    }
    fprintf(stderr,"%s subsets=%ld bothconnected=%ld candidates=%ld\n",line,cnt,conn,cand); fflush(stdout);
  }
}

===== FILE code/g6.h =====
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

===== FILE code/eh_indep.py =====
# Independent exhaustive Equal Halves check (implementation B, pure Python; shares no code with ehx.c).
# For a connected VT graph on n = 2h vertices: every A with 0 in A (WLOG: swap A, B), |A| = h, both sides connected,
# equal sorted induced degree sequences -> exact test with networkx VF2. Reports all isomorphic splits found.
import sys, itertools, networkx as nx
from multiprocessing import Pool
def load(s):
    G=nx.from_graph6_bytes(s.encode()); n=G.number_of_nodes()
    adj=[0]*n
    for u,v in G.edges(): adj[u]|=1<<v; adj[v]|=1<<u
    return G,n,adj
def conn(adj,S):
    seen=S & -S; fr=seen
    while fr:
        nf=0; f=fr
        while f:
            low=f & -f; nf|=adj[low.bit_length()-1]; f^=low
        nf&=S & ~seen; seen|=nf; fr=nf
    return seen==S
def degseq(adj,S):
    out=[]; s=S
    while s:
        low=s & -s; v=low.bit_length()-1; out.append(bin(adj[v]&S).count("1")); s^=low
    out.sort(); return out
def work(args):
    s,first=args; G,n,adj=load(s); h=n//2; ALL=(1<<n)-1
    found=[]; nconn=0; ncand=0
    rest=range(first+1,n)
    for comb in itertools.combinations(rest,h-2):
        A=1|(1<<first)
        for v in comb: A|=1<<v
        B=ALL&~A
        if not (conn(adj,A) and conn(adj,B)): continue
        nconn+=1
        if degseq(adj,A)!=degseq(adj,B): continue
        ncand+=1
        SA=[v for v in range(n) if A>>v&1]; SB=[v for v in range(n) if B>>v&1]
        if nx.is_isomorphic(G.subgraph(SA),G.subgraph(SB)): found.append(A)
    return first,nconn,ncand,found
if __name__=="__main__":
    s=sys.argv[1]; G,n,adj=load(s); h=n//2
    with Pool(int(sys.argv[2]) if len(sys.argv)>2 else 2) as p:
        res=p.map(work,[(s,f) for f in range(1,n-h+2)],chunksize=1)
    tot=sum(r[1] for r in res); cand=sum(r[2] for r in res); found=[a for r in res for a in r[3]]
    print(f"{s} n={n} bothconnected={tot} degseq_candidates={cand} isomorphic_splits={len(found)}", [hex(a) for a in found[:3]])

===== FILE code/eh.c =====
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

