# read "g6 maskhex" candidates; exact isomorphism test (pynauty cert, confirmed by networkx VF2); summary per graph
import sys, networkx as nx, pynauty
from collections import OrderedDict
def cert(G,S):
    S=sorted(S); idx={v:i for i,v in enumerate(S)}
    return pynauty.certificate(pynauty.Graph(len(S),adjacency_dict={idx[v]:[idx[w] for w in G[v] if w in idx] for v in S}))
res=OrderedDict(); Gs={}
for line in sys.stdin:
    s,m=line.split(); 
    if s not in res: res[s]=None; Gs[s]=nx.from_graph6_bytes(s.encode())
    if res[s] is not None: continue
    G=Gs[s]; m=int(m,16); A={v for v in G if (m>>v)&1}; B=set(G)-A
    if cert(G,A)==cert(G,B):
        assert nx.is_isomorphic(G.subgraph(A),G.subgraph(B)) and nx.is_connected(G.subgraph(A)) and nx.is_connected(G.subgraph(B))
        res[s]=sorted(A)
for s in res: print("OK" if res[s] else "NOPARTITION", s, res[s] if res[s] else "")
