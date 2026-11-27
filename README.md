# Counterexamples to Gillibert's Equal Halves conjecture

**Conjecture** (Luc Gillibert, 2026; [source](https://github.com/Gillibert/ConjecturesGillibert/blob/main/equal_halves_conjecture.tex)).
Every finite connected vertex-transitive graph G of even order admits a partition V = A ⊔ B, with A and B nonempty,
such that the induced subgraphs G[A] and G[B] are connected and isomorphic. Gillibert proves it for Cayley graphs and
leaves the non-Cayley case open. A formal statement is in Left to Solve PR
[#337](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/337) (by Gillibert); we use the same reading:
**induced** subgraphs, so |A| = |B| = n/2.

**Result.** The conjecture is false. We give three connected vertex-transitive graphs on 28 vertices, none of them a
Cayley graph, that admit no such partition.

| Census index (Holt–Royle, n = 28) | Degree | Edges | graph6 |
|---|---|---|---|
| 462 (`alltrans28_k=09.gz`, line 462) | 9 | 126 | `[saCkZ@gj?E?Q?CH@AXGfPHXDGhKQgiX?MJ?Cj`GQ{EMAOcYH?pEMEEEWTGaUI`C` |
| 2659 | 9 | 126 | `[}aKKQacQAGP?rAI?a`GPE@SObh?faTOpDSWSWojCdI@eO{EpH?HqO_ecdAHoq_S` |
| 4091 | 10 | 140 | `[taDSnCqLwC_E?GDACWG}AJlaCaaEIEO{bRQCxJHPlHAewQXQX?UaW_hq`GiZCaS` |

Index 462 has an automorphism group of order 56 and is a union of three orbital graphs of AGL(1,8) acting on the 28
two-element subsets of GF(8). Two explicit automorphisms generating a vertex-transitive group are:
- p = (0 1 12 22 18 13 3)(2 27 21 9 24 20 25)(4 10 15 11 6 8 23)(5 16 26 7 17 14 19)
- q = (1 2)(3 4)(6 7)(8 9)(11 12)(13 14)(15 16)(17 18)(19 20)(21 22)(23 24)(26 27)
Index 2659 has an automorphism group of order 504. None of the three is a Cayley graph: an exhaustive search finds
no fixed-point-free involutive automorphism, and every Cayley graph of even order has one. That is exactly why
Gillibert's Cayley argument does not apply.

## How it was checked

By vertex-transitivity we may assume vertex 0 ∈ A, after swapping A and B if necessary. That leaves C(27,13) =
20,058,300 candidate sets A per graph.
1. **C (`code/ehx.c`)** enumerates every candidate. Of those where G[A] and G[B] are both connected (for example
   19,817,724 for index 462), none passes an isomorphism-invariant filter: sorted per-vertex triples of induced degree,
   triangle count and neighbour-degree sum.
2. **Python (`code/eh_indep.py`)** shares no code with the C program. It reproduces the identical count of connected
   splits for each graph. For every split with matching induced degree sequences (363,834 / 1,235,502 / 315,814) it
   runs an exact isomorphism test (networkx VF2) and finds **0 isomorphic splits** (`results-independent.txt`).
3. `verify_witnesses.py` independently confirms, for all three graphs, order 28, regularity, connectivity and
   vertex-transitivity.
- **Sanity check:** the same pipeline finds valid splits for every even-order vertex-transitive graph on ≤ 26 vertices
  and for the other hard 28-vertex cases.
- **Reviews:** two independent automated referee reviews (Astra 6.2 and Gemini 4 Neon) examined the enumeration,
  the invariants and the reduction to 0 ∈ A, and found no error (`reviews/`). One review notes that a *non-induced*
  reading of "halves" would be satisfied (the graphs have Hamiltonian paths). The source and PR #337 both use
  induced subgraphs.
- **Not done:** no Lean proof yet. The non-existence claim rests on the two independent exhaustive searches above.

## Status and novelty

The conjecture was posted on 17 November 2026. As of 27 November 2026 we found no prior counterexample: none in the
source repository (no issues) and none in PR #337's discussion. Five more 28-vertex candidates (census indices
4355, 21479, 21933, 23293, 24010) await the second, independent check and may be added in a later version.

## Data and credit

- Vertex-transitive graph census: D. Holt and G. Royle, *A census of small transitive groups and vertex-transitive
  graphs*, J. Symbolic Comput. 101 (2020) 51–60, doi:10.1016/j.jsc.2019.06.006. Data: doi:10.5281/zenodo.4010122
  (CC BY 4.0). Only the three graph6 strings and indices are reproduced here.
- Conjecture: Luc Gillibert (2026).
- Author: Ming-Chih Kao (Stanford University). The computations were developed with Claude (Anthropic) and reviewed
  by Astra 6.2 and Gemini 4 Neon. The author reviewed the work and takes responsibility for it.

License: Apache-2.0 (code and text).
