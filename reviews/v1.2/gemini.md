# Pre-Publication Referee Report — `gillibert-equal-halves-counterexample` v1.2 (draft)

**Scope note.** This review covers all embedded source files, prose, and data excerpts. The following files referenced by the draft were not included in the review bundle and could not be inspected directly: `CITATION.cff`, `.zenodo.json`, `code/ehx2.c`, `code/eh.c`, `code/ehs.c`, `code/ehsa.c`, `other-conjectures/code/{geo.c,geobig.c,ftc.c,ftbig.c,verify_fair.py,orbgraphs.py,conv.py}`, and rows 6–316 of `witnesses30.tsv` / `results-n30-{A2,C}.txt`.

---

## Executive Assessment by Review Area

1. **`code/ehc.c` (exhaustive search, Method C): Sound and complete.**
   - **Enumeration:** `rec(1, H - 1, 1)` branches on including/excluding each vertex $v \in \{1, \dots, N-1\}$ while maintaining $|A| = N/2$ and $0 \in A$, calling `leaf(A)` for every such subset **exactly once** ($\binom{29}{14} = 77{,}558{,}760$ for $n=30$; $\binom{35}{17} = 4{,}537{,}567{,}650$ for $n=36$).
   - **WLOG $0 \in A$:** Fully justified solely by $A \leftrightarrow B$ symmetry (does not require vertex-transitivity; see nit on the header comment).
   - **Graph6 parser (`readg6`):** Correctly decodes simple graphs on $1 \le N \le 62$ in column-major upper-triangular MSB-first 6-bit chunks.
   - **Connectivity (`flood`):** Starts from the lowest set bit `S & (~S + 1)` (well-defined unsigned arithmetic) and iterates adjacency expansion within `S` to fixpoint; exact for nonempty `S`.
   - **Degree-histogram filter:** `ha` and `hb` count induced degrees in $G[A]$ and $G[B]$; equality is a valid necessary condition for $G[A] \cong G[B]$ and cannot drop a true isomorphism.
   - **Backtracking isomorphism (`iso`, `bt`):** Both **sound** (at `k == na == nb2`, `mapab` is a bijection preserving all adjacencies and non-adjacencies) and **complete** (any isomorphism $\varphi$ is followed along the permutation `order_[]` without over-pruning; `usedb` is reset at the start of every `iso()` call, so early returns on positive controls do not corrupt subsequent calls).
   - **Independence from `ehx2.c`:** `ehc.c` is self-contained standard C with no nauty dependency, uses a different filter (`degcand` vs A2's triple-invariant `candidates`), and enumerates subsets in a different order (witnessed on control 44212: first split `186019ff` in C vs `364f05f` in A2; both have popcount 15 and bit 0 set). Note that `ehx2.c` itself was not in the bundle to verify zero shared code line-by-line.
   - **Portability issue:** `static long nboth, ncand, niso;` overflows 32-bit `long` on LLP64 (Windows) / 32-bit systems at $n=36$ (see should-fix #8).

2. **Agreement and data consistency (`witnesses30/36.tsv`, `results-n30/36-*.txt`, `code/build_witnesses.py`):**
   - All 4 rows of $n=36$ and all 5 excerpted rows of $n=30$ plus the positive control `44212` match exactly across `results-*-A2.txt`, `results-*-C.txt`, `witnesses*.tsv`, and `README.md`.
   - Arithmetic checks pass: $\binom{27}{13} = 20{,}058{,}300$; $\binom{29}{14} = 77{,}558{,}760$; $\binom{35}{17} = 4{,}537{,}567{,}650$; $489 + 317 = 806$; $316 + 1 = 317$; constant file offset $439$ on `alltrans30_k=07.gz`; edge counts $nd/2$ and complementary degree sums $n-1$ match. On $n=36$, the matching A2 candidate counts (`504` on both 4390 and 1961014; `0` on both 400687 and 1693952) and matching C counts (`55,699,196` on 400687/1693952) are strong independent sanity checks.
   - `build_witnesses.py` enforces exact `bothconnected` agreement and `NOSPLIT` from both A2 and C as its inclusion condition.
   - **Anomaly to check:** All 4 lines of `results-n36-A2.txt` are truncated at column 120, cutting off the graph6 strings (see should-fix #2).

3. **`verify_witnesses_n30_n36.py` and group/non-Cayley arguments:**
   - **Non-Cayley argument:** Completely sound. Every Cayley graph $\mathrm{Cay}(H, S)$ of even order has an element $t \in H$ of order 2 by Cauchy's theorem, and left multiplication $h \mapsto th$ is a fixed-point-free involutive automorphism. Absence of any FPF involution therefore proves non-Cayleyness without depending on the isomorphism type of $\mathrm{Aut}(G)$.
   - **Element-order statistics:** Mathematically exact for both $A_5$ ($1 + 15 + 20 + 24 = 60$) and $\mathrm{PSL}(2,8)$ ($1 + 63 + 56 + 216 + 168 = 504$). In fact, each element-order profile uniquely determines the group up to isomorphism (ruling out every possible proper nontrivial normal subgroup by forced elements of order $10, 15$ for order 60, or $4, 6, 14, 21$ for order 504), and neither $A_5$ nor $\mathrm{PSL}(2,8)$ has a regular subgroup of order 30 resp. 36. Wording in `README.md` is cautious for $n=36$ ("we did not machine-check the isomorphism type") and slightly less parallel for $n=30$ (see nit #12).
   - **Script gaps:** `verify_witnesses_n30_n36.py` only checks element orders *if* `len(auts) in {60, 504}` and does not enforce non-empty, irreflexive, mutual `complement_of` pairing (see should-fix #9).

4. **`other-conjectures/` (GD, FT, `geopeel2.c`, `RESULTS.md`):**
   - **GD reduction:** Sound. By vertex-transitivity, every geodesic maps to one starting at vertex $0$; $n \ge 3$ connected VT graphs have $\kappa(G) \ge 2$, so the length-0 geodesic $(0)$ cannot disconnect $G$.
   - **`geopeel2.c` soundness:** The **implementation is mathematically sound**. In particular, for any geodesic extension $P$ of $Q$ avoiding $x \in F_c$, if $y_1, y_2 \in V(P)$ lie in layers $c-1$ and $c+1$, then $p_c \in F_c \setminus \{x\}$ must be a common neighbour of $y_1, y_2$. If no such $z \neq x$ exists in $F_c$, then $P$ cannot contain both $y_1$ and $y_2$, so whichever survives reaches $R$ by induction. **However**, both `RESULTS.md` and the header comment of `geopeel2.c` misstate this rule as "no single geodesic/extension can contain both $y_1, y_2$" (see should-fix #3).
   - **FT orbit-averaging reduction:** Sound. Rational feasibility follows from rational LP data (Carathéodory / BFS), and averaging over $\mathrm{Aut}(G)$ weights every edge $e \in O_i$ identically to $D|\mathrm{Aut}(G)|(n-1)/m$. The $n=42$ rational certificate weights sum to $\frac{784424 + 569984 + 285221 + 50848 + 838043}{2528520} = 1$ exactly.
   - **Issues in `RESULTS.md`:** Floating-point LP residual $< 10^{-7}$ is not an exact proof (should-fix #5); off-by-one error in the GD heuristic (`diam(G[C]) + 2` vs `+ 3`, should-fix #4); over-generalized $d \ge 4$ truncation remark in the FT heuristic (should-fix #6); unfinished placeholders `CVTFT`, `CVTGD`, `ORBBIG` (blocker #1).

5. **Factual claims, credits, licences:**
   - **Missing attribution item:** `README.md` ("Data and credit") lists the 8 (28-vertex) and 316 (30-vertex) census graph6 strings reproduced, but **omits the 4 36-vertex graph6 strings** in `witnesses36.tsv` (blocker #2 / should-fix).
   - Stale "Lane D" internal notes appear in `ehc.c`, `build_witnesses.py`, and `geopeel2.c`, and `build_witnesses.py`'s docstring contradicts `README.md` by saying raw outputs are not part of the release.

---

## Detailed Findings

### Blockers

1. **Unresolved placeholders and draft status**
   - **Files / sections:** `README.md` ("Data and credit": `REVIEWV12`), `other-conjectures/RESULTS.md` (Section 2: `CVTFT`, `CVTGD`; Section 3: `ORBBIG`), `CHANGELOG.md` (`v1.2.0 (draft, ...)`).
   - **Problem:** Placeholder tokens remain in public prose, and `README.md` / `CHANGELOG.md` already claim "no counterexample ... in any cubic vertex-transitive graph on at most 1280 vertices, or in a family of orbital graphs on up to 400 vertices" before those computations are reported.
   - **Concrete fix:** Fill in `CVTFT`, `CVTGD`, `ORBBIG`, and `REVIEWV12` once runs and reviews complete, remove `draft, ` from `CHANGELOG.md`, and verify that `CVTFT`/`CVTGD`/`ORBBIG` have **zero unresolved graphs** (if any graph hits a node/iteration cap, qualify the top-level claims in `README.md` and `CHANGELOG.md` accordingly). Also verify `CITATION.cff` and `.zenodo.json` (not in bundle) are updated to `1.2.0`.

2. **CC BY 4.0 data reproduction statement omits the 36-vertex witnesses**
   - **File / section:** `README.md`, `## Data and credit`.
   - **Problem:** States *"Only the eight 28-vertex and 316 30-vertex witness graph6 strings and their positions are reproduced here, with the eleven graph6 strings in `code/sanity-splits.txt` and one 42-vertex graph6 string in `other-conjectures/data/`."* This omits the **four 36-vertex witness graph6 strings** in `witnesses36.tsv` (and also the graph6 strings echoed in `results-n30-A2.txt` and `results-n36-A2.txt`).
   - **Concrete fix:** Update to: *"Only the eight 28-vertex, 316 30-vertex and four 36-vertex witness graph6 strings and their positions are reproduced here (and echoed in the raw A2 outputs), together with the eleven graph6 strings in `code/sanity-splits.txt` and one 42-vertex graph6 string in `other-conjectures/data/`."* Including the CC BY 4.0 license URL (`https://creativecommons.org/licenses/by/4.0/`) is also good practice under CC BY 4.0.

---

### Should-Fix

3. **Inaccurate statement of the third SAFE rule in `geopeel2.c` and `RESULTS.md`**
   - **Files / sections:** `other-conjectures/code/geopeel2.c` (lines 6–8) and `other-conjectures/RESULTS.md` (`## Method`, GD bullet 2).
   - **Problem:** Both say $x$ is marked safe if it has two safe neighbours $y_1, y_2$ *"that no extension / single geodesic can contain together."* That is **false** for the third rule ($|d(0,y_1) - d(0,y_2)| = 2$ with $x$ their unique common neighbour in layer $c$ of $F$): a geodesic extension *can* contain both $y_1$ and $y_2$ by passing through $x$ ($y_1 - x - y_2$). The algorithm is nonetheless sound because `SAFE(x)` only requires reachability to $R$ *when $x$ survives* ($x \notin V(P)$), and no extension **avoiding $x$** can contain both $y_1$ and $y_2$.
   - **Concrete fix:** Change both descriptions to: *"two safe neighbours $y_1, y_2$ that no geodesic extension **avoiding $x$** can contain together."*

4. **Off-by-one error in the GD heuristic**
   - **File / section:** `other-conjectures/RESULTS.md`, `## Why counterexamples are hard to find` (GD bullet).
   - **Problem:** Claims *"its neighbours on $P$ lie within $\mathrm{diam}(G[C]) + 2$ consecutive path vertices."* If $p_i, p_j \in N(C) \cap V(P)$ with $i \le j$, the shortest path through $C$ gives $j - i \le \mathrm{diam}(G[C]) + 2$, which spans up to **$j - i + 1 = \mathrm{diam}(G[C]) + 3$** consecutive path vertices. Counterexample: a single-vertex component $C = \{u\}$ ($\mathrm{diam}(G[C]) = 0$) can be adjacent to $p_0, p_1, p_2$ — **3** consecutive vertices, not 2.
   - **Concrete fix:** Change to *"within $\mathrm{diam}(G[C]) + 3$ consecutive path vertices (i.e., at distance at most $\mathrm{diam}(G[C]) + 2$ along $P$)."*

5. **Floating-point LP check in FT should be explicitly distinguished from an exact certificate**
   - **File / section:** `other-conjectures/RESULTS.md`, `## Method` (FT bullets).
   - **Problem:** `RESULTS.md` states *"A graph is reported FAIR only after the LP solution is re-checked: residual below 1e-7 and nonnegative weights."* A floating-point residual $< 10^{-7}$ is strong numerical evidence, not a mathematical proof of exact convex-hull membership: even with $t = 5$ edge orbits on the 42-vertex graph, the exact rational weights already have denominator $2{,}528{,}520$, and on dense graphs ($n \le 46$, $t \le d$) a point outside the hull can lie within $10^{-7}$ of a facet.
   - **Concrete fix:** Add one sentence noting that the bulk `ftc`/`ftbig` checks are numerical (floating-point LP with residual $< 10^{-7}$, unlike the exact rational solve in `verify_fair.py` for the 42-vertex graph), so they constitute an extensive computational search rather than a certified proof for all ~96M graphs.

6. **Over-generalized $d \ge 4$ claim in the FT truncation heuristic**
   - **File / section:** `other-conjectures/RESULTS.md`, `## Why counterexamples are hard to find` (FT bullet).
   - **Problem:** States *"Replace each vertex of a $d$-valent arc-transitive graph by $K_d$ (truncation for $d = 3$). Then FT holds if and only if the base graph has a Hamiltonian path."* For $d = 3$ this is rigorously true (there are only two edge orbits: original edges and triangle edges). For $d \ge 4$, while FT $\Rightarrow$ base Hamiltonian path holds (a lifting with $N-1$ original edges forces a spanning tree of max degree $\le 2$ in $H$), the converse is **not** immediate from mere arc-transitivity because the $K_d$ edges can split into multiple edge orbits unless the local action is 2-homogeneous (e.g., 2-arc-transitive).
   - **Concrete fix:** Either restrict the statement to $d = 3$ (truncation of a cubic arc-transitive graph, which already covers the truncated Coxeter graph), or require 2-arc-transitivity / local 2-homogeneity for $d \ge 4$.

7. **Clarify verification boundary for completeness claims on $n \in \{30, 32, 34, 36, 38\}$**
   - **File / section:** `README.md`, `## Status and novelty` (and `## The 30-vertex witnesses` / `## The 36-vertex witnesses`).
   - **Problem:** `Status and novelty` writes *"On 32, 34 and 38 vertices, every graph also got an explicit split, from a fixed-point-free involution or the heuristic finders (not re-verified independently). So the census orders with counterexamples up to 38 are exactly 28, 30 and 36."* Likewise, the 489 heuristic splits on $n=30$ and the non-witness splits on $n=36$ are not stated to have been independently re-verified. Stating flatly *"So the census orders with counterexamples up to 38 are exactly 28, 30 and 36"* blurs the line between the doubly verified **existence** of the 328 counterexamples and the single-pipeline **exhaustiveness** of the census sweep.
   - **Concrete fix:** Explicitly separate the two claims: (i) the 328 listed graphs are independently verified counterexamples; (ii) the claim that no *other* counterexamples exist for $n \in \{30, 32, 34, 36, 38\}$ depends on the FPF-involution and heuristic split finders (`eh.c`, `ehs.c`, `ehsa.c`), whose splits on those orders were not independently re-verified.

8. **Truncated lines in `results-n36-A2.txt`**
   - **File / section:** `results-n36-A2.txt` (all 4 lines).
   - **Problem:** Every line in the embedded `results-n36-A2.txt` is cut off at exactly 120 characters, truncating each 106-character graph6 string after 45–48 characters (whereas `results-n30-A2.txt` lines are 139–141 characters and intact). Even though all numerical fields precede the cut and `build_witnesses.py` loads graph6 from the census, shipping truncated raw output files would look sloppy.
   - **Concrete fix:** Check `results-n36-A2.txt` on disk. If it is genuinely truncated at column 120 (e.g., from terminal capture), restore the full lines from the original log or re-emit clean lines.

9. **Non-portable 32-bit `long` counters in `code/ehc.c`**
   - **File / section:** `code/ehc.c`, lines 49, 66–67.
   - **Problem:** `nboth`, `ncand`, `niso` are declared `long`. On 64-bit Linux/macOS (LP64) this is 64-bit, but on Windows (LLP64) or 32-bit platforms `long` is 32-bit signed (`LONG_MAX = 2,147,483,647`), which **overflows with UB** on $n=36$ (`bothconnected = 4,537,567,650`).
   - **Concrete fix:** Change `static long nboth, ncand, niso;` to `static unsigned long long nboth, ncand, niso;` (matching `W`) and use `%llu` in `printf`. (Similarly, consider `unsigned long long` / `int64_t` for `nodes`, `NODECAP`, `totnodes` in `other-conjectures/code/geopeel2.c`.)

10. **Tighten two assertions in `verify_witnesses_n30_n36.py`**
    - **File / section:** `verify_witnesses_n30_n36.py`, lines 30–39.
    - **Problem:**
      1. Element-order checks are guarded by `if len(auts) == 60:` and `if len(auts) == 504:`; a row with an unexpected `aut_order` matching `len(auts)` would silently bypass the element-order check.
      2. `if r["complement_of"]:` skips rows with an empty `complement_of`, and does not verify irreflexivity (`comp != idx`) or mutual symmetry (`comp_of[comp] == idx`), so the script does not strictly verify the claimed 158 / 2 complementary pairs.
    - **Concrete fix:** Assert `len(auts) == (504 if NV == 36 else 60)` (or fail in an `else` branch), and assert `r["complement_of"]` is nonempty, `comp != idx`, and `comp_map[comp] == idx` for all rows.

11. **Stale docstring and internal "Lane D" jargon in released source files**
    - **Files / sections:** `code/build_witnesses.py` (line 3), `code/ehc.c` (line 1), `other-conjectures/code/geopeel2.c` (line 1).
    - **Problem:** `code/build_witnesses.py` says *"Inputs (Lane D working files, not part of the release): method A2 outputs ... method C outputs ... method B results"*, which contradicts `README.md` (those raw outputs *are* in the release: `results-n30-*.txt`, `results-n36-*.txt`). "Lane D" is internal working jargon unexplained anywhere in the repo.
    - **Concrete fix:** Update `build_witnesses.py`'s docstring to reference `results-n30-*.txt` / `results-n36-*.txt` (and both `witnesses30.tsv` and `witnesses36.tsv`), and strip `(Lane D, ...)` from the headers of `ehc.c` and `geopeel2.c`.

---

### Nits

12. **`code/ehc.c` WLOG comment contradicts v1.1 wording fix** (`code/ehc.c`, line 5): Says `WLOG 0 in A, |A| = n/2 (Aut transitive, A/B swap).` As `CHANGELOG.md` (v1.1.0) itself notes, $0 \in A$ uses only $A/B$ symmetry, not vertex-transitivity. Change to `(by symmetry between A and B)`. Also remove unused variable `k` in `readg6` (line 13) and optionally validate `cur >= 0 && cur <= 63`.
13. **Parallelism on $A_5$ isomorphism caveat** (`README.md`, "The 30-vertex witnesses" -> "Properties"): For $n=36$, `README.md` carefully adds *"we did not machine-check the isomorphism type."* For $n=30$, it says *"also, A5 has no subgroup of order 30"* without the parallel note (even though the element orders mathematically force $\mathrm{Aut}(G) \cong A_5$). Adding a brief parenthetical keeps the two sections consistent.
14. **Stale "(when the complement is also listed)" phrasing** (`README.md`, "The 30-vertex witnesses"): All 316 listed graphs form 158 complementary pairs (every row has `complement_of` populated). Replace with *"and the complement (all 316 form 158 complementary pairs)."*
15. **Truncated-stream overlap wording** (`other-conjectures/RESULTS.md`, Section 1): *"The missing tails were processed from a complete download, with a few lines of overlap. The line totals equal the census sizes exactly."* Clarify *"The deduplicated line totals (after removing the overlapping lines) equal the census sizes exactly."*
16. **Path prefix consistency in `RESULTS.md`** (`other-conjectures/RESULTS.md`, Section 1 table): Lists `per census-ft.txt, census-gd.txt` without `data/` prefix, whereas later it uses `data/n42-noham-graph.g6`. Prefix with `data/` if those files live in `other-conjectures/data/`. Also note `n = 2` ($K_2$, trivially fair) if claiming "every connected VT graph on at most 47 vertices" for FT ($|V| \ge 2$), and optionally identify the hard 45-vertex graph by census line just as the 42-vertex one is identified.
17. **Defensive guards in `other-conjectures/code/geopeel2.c`**:
    - If a disconnected graph were ever passed, `L = d0[U] == -1` would index `lsz[-1]`; add `if (L < 0)` guard.
    - `stamp` is a 32-bit signed `int` incremented once per `peel` call across all `U`; if `NODECAP` is raised on large graphs, `stamp` could overflow. Reset `mark` per `U` (or check `stamp == INT_MAX`).
18. **`verify_witnesses_n30_n36.py` filename heuristic** (line 17): `NV = 36 if "36" in TSV else 30` breaks if a parent directory contains `36` (e.g. `/tmp/run36/witnesses30.tsv`). Use `os.path.basename(TSV)` (or inspect `G.number_of_nodes()` / a CLI flag).
19. **Minor editorial nits:**
    - `CHANGELOG.md` (v1.2.0): *"rebuilds the table"* -> *"rebuilds the tables (`witnesses30.tsv`, `witnesses36.tsv`)"*; `build_witnesses.py` line 36 has an unused `canon = {}`.
    - `README.md` ("Status and novelty"): *"v1.0 gave three of the eight graphs. v1.2 adds the 30- and 36-vertex graphs."* Mentioning v1.1's five remaining 28-vertex graphs and Lean certificate smooths the gap.
    - `other-conjectures/RESULTS.md` (bottom) mentions *"Claude Fable"* while `README.md` says *"Claude (Anthropic)"* — check whether "Claude Fable" is intentional for public release.

---

## Verdict

**READY AFTER FIXES.**

The core computational and mathematical work in v1.2 is solid: `code/ehc.c` is a clean, sound, complete, genuinely independent exhaustive verifier; the non-Cayley and element-order arguments hold; the `geopeel2.c` interval-peeling algorithm and FT orbit-averaging reduction are mathematically sound; and all inspected cross-program counts agree exactly. Once the draft placeholders (`CVTFT`, `CVTGD`, `ORBBIG`, `REVIEWV12`), the omitted 36-vertex attribution in `README.md`, and the small set of wording/code fixes above are addressed (and `results-n36-A2.txt`, `CITATION.cff`, and `.zenodo.json` are verified on disk), v1.2 will be in strong shape for publication.
