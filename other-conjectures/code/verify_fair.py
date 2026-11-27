# Usage: python3 verify_fair.py GRAPH6_FILE PATHS_FILE   (exit status 0 only if certified)
# Independent check: graph6 -> networkx; vertex-transitivity + edge orbits via pynauty; each dumped path Hamiltonian;
# LP (HiGHS) for convex combination = target, then exact rational re-verification of the support solution.
import sys, networkx as nx, pynauty, numpy as np
from fractions import Fraction
from scipy.optimize import linprog
g6=open(sys.argv[1]).read().split()[0]; G=nx.from_graph6_bytes(g6.encode()); n=G.number_of_nodes(); m=G.number_of_edges()
adj={v:list(G[v]) for v in G}; gens,_,_,orbits,_=pynauty.autgrp(pynauty.Graph(n,adjacency_dict=adj))
assert len(set(orbits))==1, "not VT"; assert nx.is_connected(G)
E=[tuple(sorted(e)) for e in G.edges()]; idx={e:i for i,e in enumerate(E)}; par=list(range(m))
def f(x):
    while par[x]!=x: par[x]=par[par[x]]; x=par[x]
    return x
for p in gens:
    for (a,b) in E:
        j=idx[tuple(sorted((p[a],p[b])))]; ra,rb=f(idx[(a,b)]),f(j)
        if ra!=rb: par[ra]=rb
roots=sorted(set(f(i) for i in range(m))); oi={r:k for k,r in enumerate(roots)}; t=len(roots)
osz=[0]*t
for i in range(m): osz[oi[f(i)]]+=1
w=[Fraction((n-1)*osz[k],m) for k in range(t)]
V=[]
for line in open(sys.argv[2]):
    if not line.startswith("PATH"): continue
    P=list(map(int,line.split()[1:])); assert sorted(P)==list(range(n))
    c=[0]*t
    for a,b in zip(P,P[1:]): assert G.has_edge(a,b); c[oi[f(idx[tuple(sorted((a,b)))])]]+=1
    V.append(c)
A=np.array(V,dtype=float).T
res=linprog(np.zeros(len(V)),A_eq=A,b_eq=np.array([float(x) for x in w]),bounds=[(0,None)]*len(V),method="highs")
print("n",n,"m",m,"|Aut|gens",len(gens),"orbits t",t,"sizes",osz,"paths",len(V),"LP",res.status)
if res.status!=0: sys.exit("LP infeasible: not certified")
if res.status==0:
    S=[j for j in range(len(V)) if res.x[j]>1e-9]
    R=[[Fraction(V[j][k]) for j in S]+[w[k]] for k in range(t)]; cols=len(S); piv=[]; r=0
    for c in range(cols):
        p=next((i for i in range(r,t) if R[i][c]!=0),None)
        if p is None: continue
        R[r],R[p]=R[p],R[r]; R[r]=[x/R[r][c] for x in R[r]]
        for i in range(t):
            if i!=r and R[i][c]!=0: fac=R[i][c]; R[i]=[a-fac*b for a,b in zip(R[i],R[r])]
        piv.append(c); r+=1
    assert all(R[i][cols]==0 for i in range(r,t)), "inconsistent"
    x=[Fraction(0)]*cols
    for i,c in enumerate(piv): x[c]=R[i][cols]
    chk=all(sum(V[S[j]][k]*x[j] for j in range(cols))==w[k] for k in range(t)); ok=chk and all(v>=0 for v in x)
    print("exact rational solution nonneg & exact:",ok,"support",len(S),"path lines",[j+1 for j in S],"sum lambda",sum(x),[str(v) for v in x])
    if not (ok and sum(x)==1): sys.exit("exact check FAILED")
    print("CERTIFIED FAIR")
