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
