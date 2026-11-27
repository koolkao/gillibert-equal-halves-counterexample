"""Independent sanity checks for the 30- and 36-vertex Equal Halves witnesses (witnesses30.tsv, witnesses36.tsv;
needs networkx only).

For each graph: order 30 (resp. 36), regularity and edge count as listed, connectivity, the full automorphism group (all
automorphisms enumerated with networkx's VF2 matcher), vertex-transitivity (the orbit of vertex 0 is everything),
|Aut| as listed, the element-order statistics of Aut (for |Aut| = 60: 1 identity, 15 involutions, 20 elements of
order 3, 24 of order 5, the statistics of A5; for |Aut| = 504: 1, 63, 56, 216, 168 elements of orders 1, 2, 3, 7, 9,
the statistics of PSL(2,8)), absence of a fixed-point-free involutive automorphism (so not a
Cayley graph, see verify_witnesses.py), and the complement pairing given in the table.
The exhaustive split searches are in code/ (methods A2, C and, for some graphs, B).
Usage: python3 verify_witnesses_n30_n36.py [witnesses30.tsv [30] | witnesses36.tsv 36]   (a few minutes). Exits with status 1 if any check fails."""
import csv
import sys
from collections import Counter
import networkx as nx
from networkx.algorithms.isomorphism import GraphMatcher

TSV = sys.argv[1] if len(sys.argv) > 1 else "witnesses30.tsv"
NV = int(sys.argv[2]) if len(sys.argv) > 2 else (36 if TSV.endswith("36.tsv") else 30)
EXPECT = {30: (316, 60, {1: 1, 2: 15, 3: 20, 5: 24}), 36: (4, 504, {1: 1, 2: 63, 3: 56, 7: 216, 9: 168})}[NV]
rows = list(csv.DictReader(open(TSV, newline=""), delimiter="\t", quoting=csv.QUOTE_NONE))
ok = len({r["census_index"] for r in rows}) == len(rows) == len({r["graph6"] for r in rows}) == EXPECT[0]
graphs = {}
for r in rows:
    graphs[int(r["census_index"])] = nx.from_graph6_bytes(r["graph6"].encode())


def perm_order(p):
    n = len(p)
    seen, o = [False] * n, 1
    for i in range(n):
        if not seen[i]:
            L, j = 0, i
            while not seen[j]:
                seen[j] = True
                j = p[j]
                L += 1
            o = o * L // __import__("math").gcd(o, L)
    return o


for r in rows:
    idx = int(r["census_index"])
    G = graphs[idx]
    n = G.number_of_nodes()
    degs = {d for _, d in G.degree()}
    good = n == NV and degs == {int(r["degree"])} and G.number_of_edges() == int(r["edges"]) and nx.is_connected(G)
    K = G if 2 * max(degs) <= n - 1 else nx.complement(G)  # Aut(G) = Aut(complement); VF2 is faster on the sparser one
    auts = [tuple(m[v] for v in range(n)) for m in GraphMatcher(K, K).isomorphisms_iter()]
    orbit0 = {a[0] for a in auts}
    good &= len(orbit0) == n and len(auts) == int(r["aut_order"])
    orders = Counter(perm_order(a) for a in auts)
    good &= len(auts) == EXPECT[1] and orders == Counter(EXPECT[2])
    fpf_inv = [a for a in auts if perm_order(a) == 2 and all(a[v] != v for v in range(n))]
    good &= not fpf_inv
    partner = r["complement_of"]
    good &= partner != "" and partner != r["census_index"]
    if partner:
        H = graphs.get(int(partner))
        back = next((x["complement_of"] for x in rows if x["census_index"] == partner), None)
        good &= H is not None and back == r["census_index"] and nx.is_isomorphic(nx.complement(G), H)
    print(f"{idx}: n={n} deg={sorted(degs)} |Aut|={len(auts)} orders={dict(sorted(orders.items()))} "
          f"transitive={len(orbit0) == n} fpf_involutions={len(fpf_inv)} -> {'OK' if good else 'FAIL'}", flush=True)
    ok &= good
print("ALL OK" if ok else "FAILURE")
sys.exit(0 if ok else 1)
