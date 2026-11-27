"""Independent sanity checks for the eight Equal Halves witnesses in witnesses.tsv (needs networkx).

For each graph: order 28, regularity and edge count, connectivity, diameter 2, the full automorphism group (all
automorphisms enumerated with networkx's VF2 matcher), vertex-transitivity (the orbit of vertex 0 is everything),
|Aut|, absence of a fixed-point-free involutive automorphism, the complement pairing, and a Hamiltonian path.

Non-Cayley: with the source's convention (edges {h, hs} of Cay(H, S)), left multiplication h -> t h by an element
t of order 2 (which exists by Cauchy's theorem when |H| is even) is a fixed-point-free involutive automorphism.
So a graph of even order with no such automorphism is not a Cayley graph.

For census 1935 it also checks that the two permutations p, q printed in the README are automorphisms and generate
a vertex-transitive group. The exhaustive split search itself is in code/ (methods A and B) and, for census 2659,
in the Lean certificate in lean/. Exits with status 1 if any check fails.
Usage: python3 verify_witnesses.py   (about 15 seconds)"""
import csv
import sys
import networkx as nx
from networkx.algorithms.isomorphism import GraphMatcher


def ham_path(G):
    """Depth-first search for a Hamiltonian path (Warnsdorff order), from each start vertex in turn."""
    n = G.number_of_nodes()
    for start in G:
        path, seen = [start], {start}
        stack = [iter(sorted(G[start], key=lambda w: G.degree(w)))]
        steps = 0
        while stack and steps < 10**6:
            steps += 1
            if len(path) == n:
                return path
            nxt = next((w for w in stack[-1] if w not in seen), None)
            if nxt is None:
                stack.pop()
                seen.discard(path.pop())
                continue
            path.append(nxt)
            seen.add(nxt)
            stack.append(iter(sorted((w for w in G[nxt] if w not in seen),
                                     key=lambda w: sum(1 for x in G[w] if x not in seen))))
    return None


def cycles_to_map(cycles, n):
    m = list(range(n))
    for c in cycles:
        for i, v in enumerate(c):
            m[v] = c[(i + 1) % len(c)]
    return m


rows = list(csv.DictReader(open("witnesses.tsv", newline=""), delimiter="\t", quoting=csv.QUOTE_NONE))
ok = len(rows) == 8 and len({r["census_index"] for r in rows}) == 8 and len({r["graph6"] for r in rows}) == 8
if not ok:
    print("witnesses.tsv must list 8 distinct witnesses")
graphs = {int(r["census_index"]): nx.from_graph6_bytes(r["graph6"].encode()) for r in rows}
for r in rows:
    idx = int(r["census_index"])
    G = graphs[idx]
    degs = {d for _, d in G.degree()}
    autos = list(GraphMatcher(G, G).isomorphisms_iter())
    orbit0 = {m[0] for m in autos}
    fpf_involution = any(all(m[v] != v and m[m[v]] == v for v in G) for m in autos)
    comp = int(r["complement_of"])
    P = ham_path(G)
    checks = {
        "n=28": G.number_of_nodes() == 28,
        "regular": degs == {int(r["degree"])},
        "edges": G.number_of_edges() == int(r["edges"]),
        "connected": nx.is_connected(G),
        "diameter=2": nx.is_connected(G) and nx.diameter(G) == 2,
        "vertex_transitive": orbit0 == set(G.nodes()),
        "aut_order": len(autos) == int(r["aut_order"]),
        "no_fpf_involution": not fpf_involution,
        "complement_pair": comp in graphs and nx.is_isomorphic(nx.complement(G), graphs[comp]),
        "hamiltonian_path": P is not None and len(set(P)) == 28
                            and all(G.has_edge(P[i], P[i + 1]) for i in range(27)),
    }
    ok &= all(checks.values())
    print(f"census {idx}: |Aut|={len(autos)} " + " ".join(f"{k}={v}" for k, v in checks.items()))

# census 1935: the README's generators p, q
G = graphs[1935]
p = cycles_to_map([(0, 1, 12, 22, 18, 13, 3), (2, 27, 21, 9, 24, 20, 25), (4, 10, 15, 11, 6, 8, 23),
                   (5, 16, 26, 7, 17, 14, 19)], 28)
q = cycles_to_map([(1, 2), (3, 4), (6, 7), (8, 9), (11, 12), (13, 14), (15, 16), (17, 18), (19, 20), (21, 22),
                   (23, 24), (26, 27)], 28)
is_aut = lambda m: all(G.has_edge(m[u], m[v]) for u, v in G.edges())
orbit, frontier = {0}, [0]
while frontier:
    v = frontier.pop()
    for m in (p, q):
        if m[v] not in orbit:
            orbit.add(m[v])
            frontier.append(m[v])
pq_ok = is_aut(p) and is_aut(q) and len(orbit) == 28
ok &= pq_ok
print(f"census 1935: p, q are automorphisms generating a vertex-transitive group: {pq_ok}")
print("ALL CHECKS PASSED" if ok else "SOME CHECK FAILED")
sys.exit(0 if ok else 1)
