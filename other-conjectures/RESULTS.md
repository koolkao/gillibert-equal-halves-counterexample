# Gillibert's other two conjectures: computational checks (no counterexample found)

Luc Gillibert's repository [ConjecturesGillibert](https://github.com/Gillibert/ConjecturesGillibert) holds three
conjectures on finite connected vertex-transitive (VT) graphs. Equal Halves is refuted in the main part of this
repository. This folder records our checks of the other two. Both are open problems on Left to Solve, with
statements merged from PRs [#334](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/334) and
[#339](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/339). **We found no counterexample to either.**

- **Geodesic Deletion (GD).** If |V(G)| ≥ 3, then for every geodesic P of G the induced subgraph G − V(P) is connected.
- **Fair Traversal (FT).** If |V(G)| ≥ 2, then G has a nonempty finite multiset of Hamiltonian paths in which every
  edge occurs equally often.

## Method

**GD (`code/geo.c`, `code/geobig.c`, `code/geopeel2.c`).** Every geodesic is mapped by an automorphism to one that
starts at vertex 0. So it suffices to take every geodesic from vertex 0 (every prefix of a geodesic is a geodesic),
by depth-first search in the BFS layers, and to test that the rest of the graph is connected.

- `geo.c` handles n ≤ 62 with bitmasks. `geobig.c` handles any n with adjacency lists, and skips a graph whose number
  of geodesics from 0 exceeds a cap.
- `geopeel2.c` treats the graphs with too many geodesics to list one by one. It works one target u at a time, for
  every u ≠ 0. A one-vertex geodesic cannot disconnect a connected VT graph on at least 3 vertices, which has no cut
  vertex. A geodesic from 0 to u deletes exactly one vertex from each layer of the interval between 0 and u. The
  vertices outside that interval are never deleted. A vertex x of the interval is marked *safe* (meaning: if x
  survives, it reaches the never-deleted part) in two cases. Either x is adjacent to such a vertex, or x has two safe
  neighbours that no geodesic extension avoiding x can contain together. If the never-deleted part
  is connected and every interval vertex outside one-element layers is safe, then all geodesics to u pass at once.
  Otherwise the program fixes the next path vertex and repeats. At a complete path the test is exact. The soundness
  argument is in the header of the source file.
- **Validation.** `geobig` and `geopeel2` were run on 400 random cubic graphs (not VT, so violations occur). Each
  reported exactly the same 50 violating graphs as a networkx brute force over all shortest paths from vertex 0.

**FT (`code/ftc.c`, `code/ftbig.c`).** Let O_1, …, O_t be the edge orbits of Aut(G), computed with nauty, and let m
be the number of edges. Averaging over Aut(G) shows that G is fair if and only if the vector w with
w_i = (n − 1)|O_i| / m lies in the convex hull of the orbit-count vectors of Hamiltonian paths. A rational solution
of this LP gives integers r and k.

- The programs sample Hamiltonian paths. `ftc` uses a randomized Warnsdorff DFS. `ftbig` uses a Warnsdorff DFS, then
  Pósa rotations, then simulated annealing over rotations.
- They then solve the phase-1 LP. Its dual direction steers the next samples (column generation).
- A graph is reported FAIR only after the floating-point LP solution is re-checked: residual below 1e-7 and weights
  ≥ −1e-9.
- **These are numerical results, not certificates.** Only the 42-vertex graph below was certified exactly, with
  rational arithmetic (`code/verify_fair.py`).
- Since review: `ftbig.c` checks every sampled path (a permutation, with consecutive vertices adjacent) before using it
  (`badpaths` counter). It also restores the last Hamiltonian path when a restart fails. The Astra review found that
  an earlier version could build a column from a partial path after a failed restart. All `ftbig` results reported
  here are from the fixed version, and all of them had `badpaths=0`.
- **Control** (`FT_TEST=1`). Moving the target to a vertex of the simplex makes most graphs undecided, as it should.
  A graph whose first edge orbit alone carries a Hamiltonian path is correctly reported fair even then.
- Edge-transitive graphs (t = 1) are fair as soon as they have a Hamiltonian path.

## Results

### 1. Every connected VT graph on at most 47 vertices (Holt–Royle census, doi:10.5281/zenodo.4010122)

Orders 3 to 9 were generated with `geng -c` and pynauty (30 connected VT graphs). The census covers 10 to 47 vertices.

| Order n | Census graphs | Connected | GD violations | FT: fair / connected |
|---|---|---|---|---|
| 3–9 | (generated) | 30 | 0 | 30 / 30 |
| 2 | 1 (K2) | 1 | (n < 3) | 1 / 1 |
| 10–39, 41, 43, 45, 47 | per `data/census-ft.txt`, `data/census-gd.txt` | per `data/census-ft.txt` | 0 | every connected graph fair |
| 40 | 13,104,170 | 13,102,946 | 0 | 13,102,946 / 13,102,946 |
| 42 | 9,462,226 | 9,461,929 | 0 | 9,461,929 / 9,461,929 |
| 44 | 39,134,640 | 39,133,822 | 0 | 39,133,822 / 39,133,822 |
| 46 | 34,333,800 | 34,333,611 | 0 | 34,333,611 / 34,333,611 |

- **Census counts.** The numbers of graphs per order match OEIS A006799 where we compared them (40, 42, 44, 46).
- **Two hard graphs.** For one graph on 45 vertices and one on 42, the default Hamiltonian-path search hit its node
  limit. With a larger limit (`ft/ftc 40 30 10000000`) both are fair.
  - The 45-vertex graph is `alltrans45_k=12.gz`, line 62 (`data/n45-noham-graph.g6`). `data/census-ft.txt` still shows
    its original `noham=1`.
  - The 42-vertex graph is line 7695 of worker 2 of the three-way round-robin stream, so line 3·7694 + 2 = 23,084 of
    the concatenated census file (`data/n42-noham-graph.g6`). It is 10-regular and has 5 edge orbits of 42 edges each.
  - Its fairness was **certified exactly** by an independent script, `code/verify_fair.py` (pynauty orbits, path
    checks, HiGHS, then an exact rational solve; non-zero exit status unless certified). It uses 29 Hamiltonian paths
    (`data/n42-noham-graph-paths.txt`). The convex weights 98053/316065, 71248/316065, 285221/2528520, 6356/316065 and
    838043/2528520 sit on path lines 6, 9, 16, 24 and 27, and give 41/5 in each orbit.
- **Truncated streams.** The n = 44 and n = 46 downloads were each cut off once by the server. The missing tails were
  processed from a complete download, with a few lines of overlap. After the overlap is removed, the line totals equal
  the census sizes exactly (`data/census-40-46.txt`). The partial GD counts include the truncated last line, which
  `g6.h` decoded as a garbage graph; that census line was checked again in the tail.

### 2. Cubic VT graphs, partial run (Potočnik–Spiga–Verret census to 1280 vertices, doi:10.5281/zenodo.6576526)

The census has 111,360 graphs. Its data file lists neighbourhoods; `code/conv.py` converts them.

We ran the census in its own order (graph ids 1 to 111,360, by increasing order n). At release time the runs had
covered the following. They are still running, and the final counts will be added in a later version.

- **FT, ids 1–30,000 (all cubic VT graphs on at most 676 vertices).**
  - 30,000 graphs, run in chunks of 5,000 with `ftbig 15 20 7`. Undecided graphs were retried with heavier annealing
    (`60 500 11`, then `100 5000 23`).
  - Result: all 30,000 fair (numerically), none undecided after the retries, no graph without a Hamiltonian path,
    `badpaths=0`.
- **GD, ids 1–30,000.**
  - 29,173 graphs passed direct enumeration of every geodesic from vertex 0 (`geobig 2e6`), with no violation.
  - The other 827 have more than 2·10^6 geodesics from a vertex (330 up to 10^8, 176 up to 10^10, 321 more) and were
    not completed by release time. They are mostly long, thin graphs.
  - `geopeel2` with a node cap of 2·10^5 per target did not resolve the first few of them, so they need a larger
    budget.

### 3. Orbital graphs of almost simple groups beyond the census

We built VT graphs on 48 to 400 vertices as unions of orbital classes of transitive coset actions G/H. Each class is
a self-paired orbital or an orbital together with its inverse, so every union is an undirected VT graph. This is a
sample of such actions, not an enumeration.

- **Groups:** PSL(2,q) for selected q ≤ 32, PGL(2,q) for q = 7, 8, 9, 11, 13, and S5, A6, S6, A7, S7 and M11.
- **Generator:** `code/orbgraphs.py`. Subgroups are generated by one or two random elements and grouped by a coarse
  signature, one subgroup per signature. Isomorphic graphs are removed by nauty certificates within each run.
- **Motivation.** The Equal Halves counterexamples come from actions of this kind (A5 on 30 points, PSL(2,8) on 28 and
  36 points). Those orders are below 48, so these runs do not include them.
- **48–100 vertices, valency ≤ 12:** 11,931 connected graphs. Deduplication was per generator run, so there are
  11,859 distinct graphs up to isomorphism. All are fair (numerically) and have no GD violation.
- **Equal Halves on the orbital graphs.** The check covers only the 10,219 of even order with at most 62 vertices
  (the limit of `eh.c`/`ehs.c`). Each has a split: 10,066 by a fixed-point-free involution, 153 by `ehs`. The 1,662
  larger even-order graphs were not checked for Equal Halves.
- **101–400 vertices, valency ≤ 6:** 813 connected graphs (728 distinct up to isomorphism) on 36 different orders
  from 102 to 396. Groups contributing graphs: S5, PSL(2,7), PGL(2,7), PSL(2,8), A6, PGL(2,9), S6, PSL(2,11),
  PGL(2,11), PSL(2,13), PGL(2,13), PSL(2,16), PSL(2,17), PSL(2,19), PSL(2,23), PSL(2,25), PSL(2,31), A7, S7, M11.
  - **FT:** all 813 fair (numerically). Three needed a retry with heavier annealing.
  - **GD:** no violation; every graph was checked completely by direct enumeration.
  - For valency above 3, actions with more than 40 orbital classes were skipped (valency ≤ 3 there), to keep the
    number of unions manageable.

## Why counterexamples may be hard to find (heuristic remarks, not proved here)

- **GD.** VT graphs have vertex connectivity at least 2(d + 1)/3 (Watkins, Mader), while a geodesic has at most
  diam + 1 vertices. If a component C of G − V(P) is cut off, any two of its neighbours on P are at most
  diam(G[C]) + 2 apart along P, so they lie within diam(G[C]) + 3 consecutive path vertices.
- **FT, cubic truncations.** In the truncation of a cubic arc-transitive graph X on k vertices (2 edge orbits, n = 3k),
  the target triangle-edge count is 2k − 2/3. A Hamiltonian path uses 2k − 2, 2k − 1 or 2k triangle edges, and 2k
  needs a Hamiltonian path of X.
  - Our hand argument: such a graph is fair if X has a Hamiltonian path and a spanning "lollipop".
  - This applies, for instance, to the truncated Coxeter graph (84 vertices, not Hamiltonian, so outside the census).
    We did not check that graph by computer.

  These remarks came out of brainstorming with two AI models (Anthropic's Claude and Google's Gemini). Only the
  truncation count was checked, by hand.
