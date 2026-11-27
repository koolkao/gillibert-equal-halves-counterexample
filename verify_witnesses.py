"""Independent sanity checks for the three Equal Halves witnesses (needs networkx).
Checks: order 28, regularity, connectivity, and vertex-transitivity (by computing the orbit of vertex 0 under
the full automorphism group via networkx's VF2 isomorphism matcher). The exhaustive split search itself is in code/."""
import networkx as nx
from networkx.algorithms.isomorphism import GraphMatcher
W = {
  "census 462":  "[saCkZ@gj?E?Q?CH@AXGfPHXDGhKQgiX?MJ?Cj`GQ{EMAOcYH?pEMEEEWTGaUI`C",
  "census 2659": "[}aKKQacQAGP?rAI?a`GPE@SObh?faTOpDSWSWojCdI@eO{EpH?HqO_ecdAHoq_S",
  "census 4091": "[taDSnCqLwC_E?GDACWG}AJlaCaaEIEO{bRQCxJHPlHAewQXQX?UaW_hq`GiZCaS",
}
for name, g6 in W.items():
    G = nx.from_graph6_bytes(g6.encode())
    degs = {d for _, d in G.degree()}
    # vertex-transitivity: for every v there is an automorphism sending 0 to v
    vt = all(any(m[0] == v for m in GraphMatcher(G, G).isomorphisms_iter()) for v in G.nodes())
    print(f"{name}: n={G.number_of_nodes()} edges={G.number_of_edges()} degrees={degs} "
          f"connected={nx.is_connected(G)} vertex_transitive={vt}")
