# gemini (297 s)

No bugs invalidate the computational negative result for the stated witness `W` on `n = 28` under the induced-subgraph reading of the conjecture. Below is the line-by-line review for (1)–(4), including edge-case defects in the code and the main mathematical/formalization risks.

---

### (1) Is WLOG `0 ∈ A` valid?

**Yes, unconditionally** (it does not even use vertex-transitivity).

For a partition $V = A \sqcup B$ of a $2h$-vertex graph with $G[A] \cong G[B]$ and both connected:
- $G[A] \cong G[B]$ forces $|A| = |B| = h$ (here $h = 14$).
- Vertex $0$ lies in exactly one of $A, B$.
- The property "$G[A]$ and $G[B]$ are connected and isomorphic" is symmetric in $(A, B)$, so swapping $A \leftrightarrow B$ puts $0 \in A$ without loss of generality.
- The number of such sets $A$ is $\binom{27}{13} = 20{,}058{,}300$, matching `ehx.c`.

---

### (2) Exhaustiveness and correctness of `ehx.c`, `g6.h`, `eh_indep.py`, and `eh.c`

#### `g6.h`
- **`parse_g6` ([g6.h:5-14](file://code/g6.h#L5-L14))**: Correctly implements standard graph6 decoding for $0 \le n \le 62$ (upper triangle ordered by column $j = 1,\dots,n-1$, row $i = 0,\dots,j-1$, 6 bits per ASCII byte minus 63, MSB first). For the witness string, `s[0] = '['` gives $n = 91 - 63 = 28$, length is $1 + \binom{28}{2}/6 = 64$ bytes with no padding, all bytes are in $[63, 126]$, and the sum of 1-bits across the 63 payload bytes is indeed $126$ ($= 28 \cdot 9 / 2$).
- **`connected_mask` ([g6.h:15-19](file://code/g6.h#L15-L19))**: Exact BFS in bitmasks over `G[S]` starting at the lowest set bit `S & (~S + 1)`. Safe for nonempty `S` with bits in $[0, n-1]$; returns `0` for `S == 0`.
- **Minor defensive gap**: `parse_g6` has no check against premature NUL termination on truncated input, and callers ([ehx.c:12](file://code/ehx.c#L12), [eh.c:18](file://code/eh.c#L18)) do not check for `parse_g6(...) < 0` (which would cause UB in `1ULL << n`). Irrelevant for the valid 28-vertex string.

#### `ehx.c`
- **Gosper loop ([ehx.c:15-20](file://code/ehx.c#L15-L20))**: Exact and exhaustive for even $n \in [2, 62]$.
  - Starts at `c = (1ULL << (h-1)) - 1` (lowest $h-1 = 13$ bits set) with `lim = 1ULL << (n-1)` ($2^{27}$).
  - For $c = \dots 0\,1^a\,0^b$ ($a \ge 1, b \ge 0$), `u = c & -c` $= 2^b$ (well-defined unsigned arithmetic), `v = c + u` $= \dots 1\,0^{a+b}$ (no overflow for $n \le 62$), `(v ^ c) / u` $= 2^{a+1} - 1$, `>> 2` gives $2^{a-1} - 1$, so `c` advances to the exact next integer of popcount $h-1$.
  - After the maximum valid mask (bits $14\dots 26$), `v = 1ULL << 27` and `c >= lim`, terminating the loop.
  - `A = (c << 1) | 1ULL` and `B = ALL & ~A` bijectively visit all $\binom{n-1}{h-1}$ sets $A$ with $0 \in A, |A| = h$.
- **Invariants ([ehx.c:8-10](file://code/ehx.c#L8-L10))**: **Genuine isomorphism invariant of `G[S]`**, with no packing overflow.
  - Because `parse_g6` never sets diagonal bits `adj[v] & (1ULL << v)`, `N = adj[v] & S` is $N_{G[S]}(v)$, `d` $= \deg_{G[S]}(v)$, `tri` $= \sum_{w \in N_{G[S]}(v)} |N_{G[S]}(w) \cap N_{G[S]}(v)| = 2 \cdot (\text{\# triangles in } G[S] \text{ containing } v)$, and `d2` $= \sum_{w \in N_{G[S]}(v)} \deg_{G[S]}(w)$. All three depend only on the isomorphism type of $(G[S], v)$.
  - Bit widths: for $n \le 62$ (and $|S| = 14$), $d \le 61$, $\text{tri} \le 61 \cdot 60 = 3660$, $d_2 \le 61^2 = 3721$, all well below $2^{20} = 1{,}048{,}576$, so `((u64)d << 40) | ((u64)tri << 20) | (u64)d2` cannot overflow or collide across fields.
  - `cmpu` ([ehx.c:7](file://code/ehx.c#L7)) avoids subtraction overflow; `qsort(out, k, 8, cmpu)` sorts all $k = h$ entries; `memcmp(ia, ib, 8*h)` ([ehx.c:18](file://code/ehx.c#L18)) is exact because `u64` arrays have no padding.
- **Minor edge-case bugs (not triggered for $n = 28$)**:
  - `ehx.c` does not guard against odd $n$ or $n = 0$ ([ehx.c:12](file://code/ehx.c#L12)): for odd $n$, $|B| = h+1$ while `memcmp` only compares the first $h$ entries of `ib`; for $n = 0$, `1ULL << (h-1)` is UB.

#### `eh_indep.py`
- **Combinations range ([eh_indep.py:27-30, 42](file://code/eh_indep.py#L27-L30))**: Exact and exhaustive for even $n \ge 4$.
  - Every $(h-1)$-subset of $\{1,\dots,n-1\}$ has a unique minimum element `first` $\in \{1,\dots,n-h+1\}$. `range(1, n-h+2)` covers `1..15` for $n=28, h=14$; `rest = range(first+1, n)` supplies the remaining $h-2 = 12$ elements.
  - By the hockey-stick identity, $\sum_{f=1}^{n-h+1} \binom{n-1-f}{h-2} = \binom{n-1}{h-1} = 20{,}058{,}300$, with pairwise-disjoint worker slices.
- **Connectivity, degree sequence, isomorphism ([eh_indep.py:11-23, 32-37](file://code/eh_indep.py#L11-L23))**:
  - `conn` is exact for nonempty `S` (`low.bit_length() - 1` is exact for $2^v$; note the minor edge case that `conn(adj, 0)` would return `True`, never hit since $|A| = |B| = 14$).
  - `degseq` is a genuine isomorphism invariant of `G[S]`.
  - In `A>>v&1` ([eh_indep.py:36](file://code/eh_indep.py#L36)), `>>` binds tighter than `&`, so `SA, SB` are the exact vertex sets.
  - `G.subgraph(SA)` returns the induced subgraph in NetworkX, and `nx.is_isomorphic` runs exact VF2.
  - The independent agreement on `bothconnected = 19,817,724` between `ehx.c` and `eh_indep.py` strongly confirms both decoded the same graph and enumerated the same subsets.
- **Minor edge case**: For $n = 2$ ($h = 1$), `itertools.combinations(rest, -1)` raises `ValueError`.

#### `eh.c`
- **Backtracking ([eh.c:7-16](file://code/eh.c#L7-L16))**: Exhaustive and sound whenever it reports `NOINV` (i.e., returns `0` without hitting `LIMIT`). Picking the least unassigned `v` guarantees every unassigned partner satisfies `w > v`; checking `adjb(v,x) == adjb(w,sx)` and `adjb(w,x) == adjb(v,sx)` against all already-assigned `x` enforces the full automorphism condition (since `adj` is symmetric and loopless).

---

### (3) Could `W` fail vertex-transitivity, or could the statement be misread?

#### Vertex-transitivity of `W`
The algebraic structure cited in [witness_equal_halves.md](file://code/witness_equal_halves.md) is **internally consistent**:
- $\mathrm{AGL}(1, 8)$ has order $56$ and acts sharply 2-transitively on $\mathbb{F}_8$, hence transitively on the $\binom{8}{2} = 28$ two-subsets of $\mathbb{F}_8$ with point stabilizer $H = \{\mathrm{id},\, x \mapsto x+1\} \cong C_2$ for $\{0,1\}$.
- Decomposing the remaining 27 two-subsets under $H$:
  - The 3 other pairs $\{u, u+1\}$ of difference $1$ are fixed by $H$ and self-paired via $x \mapsto x+u$, giving **three 1-regular orbital graphs**.
  - The remaining 24 pairs ($u+v = d \neq 1$) form 12 orbits of size 2, **none self-paired** (swapping $\{0,1\}$ with $\{u,v\}$ would force $a^2 = 1 \Rightarrow a = 1 \Rightarrow d = 1$), so they pair into **six 4-regular symmetrized orbital graphs**.
  - Thus a union of one 1-regular and two 4-regular symmetrized orbital graphs is **9-regular** ($1 + 4 + 4 = 9$) and guaranteed vertex-transitive. (And degrees $10 = 2\cdot 1 + 2\cdot 4$, $17 = 1 + 4\cdot 4$, $18 = 2\cdot 1 + 4\cdot 4$ match the other zero-candidate degrees in the note.)
- Furthermore, every involution in $\mathrm{AGL}(1, 8)$ is a translation $x \mapsto x + b$ ($b \neq 0$), which fixes the 4 pairs $\{u, u+b\}$, and the Sylow 2-subgroup $\mathbb{Z}_2^3$ has exponent 2. Thus $\mathrm{AGL}(1, 8)$ has **no** fixed-point-free involution (and no element with all even-length cycles), confirming non-Cayleyness whenever $|\mathrm{Aut}(W)| = 56$.
- Note also why the two `|Aut| = 504` graphs appear on 28 vertices: $\mathrm{PSL}(2, 8)$ (order $504$, Sylow 2-subgroup $\mathbb{Z}_2^3$) acting on the 28 cosets of $D_{18}$ has rank 4 with three self-paired suborbits of size 9 (all conjugate under $\mathrm{P\Gamma L}(2, 8)$), yielding a **9-regular arc-transitive (symmetric)** graph and its 18-regular complement, both with $|\mathrm{Aut}| = 504$ and every involution fixing 4 points.
- **Concrete verification risk**: We have not mechanically checked from the raw graph6 string alone that `[saCkZ@gj?...` is isomorphic to that $\mathrm{AGL}(1, 8)$ orbital union (only that it has 28 vertices and 126 edges). For Lean, define `W` directly from $\mathrm{AGL}(1, 8)$ (or from explicit generators on `Fin 28`) and re-run `ehx.c`/`eh_indep.py` on the exact adjacency matrix exported from Lean so there is zero chance of a census-line or transcription mismatch.

#### Potential statement misreadings (check `equal_halves_conjecture.tex` directly)
Since `equal_halves_conjecture.tex` is not included here, verify four points against the original source:
1. **Induced vs. non-induced subgraphs**: Both scripts test **induced** subgraphs $G[A] \cong G[B]$. (A non-induced spanning version would follow immediately from a Hamiltonian path, so induced is almost certainly intended, but verify the exact wording in the `.tex` and Lean formalization.)
2. **Connectivity requirement on $G[A], G[B]$**: Both scripts skip the $20{,}058{,}300 - 19{,}817{,}724 = 240{,}576$ splits where at least one side is disconnected. The mention of Gillibert's lemma in [eh.c:1](file://code/eh.c#L1) strongly corroborates that connectivity of both halves is part of the conjecture (a fixed-point-free involution trivially gives disconnected isomorphic halves without any lemma, whereas the greedy extension lemma exists specifically to produce *connected* halves). Still, checking those remaining 240,576 splits is cheap and tells you whether $W$ even has *disconnected* isomorphic halves.
3. **Extra hypotheses on $G$**: Verify the source does not assume **Cayley** (which is already proved by the fixed-point-free involution lemma), **bipartite** ($W$ cannot be bipartite: $\mathrm{AGL}(1,8) \cong \mathbb{Z}_2^3 \rtimes \mathbb{Z}_7$ has no index-2 subgroup), **cubic / planar / small degree**, or **arc-transitive** (note: $W$ is *not* edge-transitive since $|\mathrm{Aut}(W)| = 56 < 126 = |E(W)|$; if Method B confirms the 9-regular `|Aut| = 504` $\mathrm{PSL}(2,8)$ graph, that counterexample would even be **arc-transitive** and 9-connected, which also gives an 18× larger point stabilizer $D_{18}$ if you later need symmetry reduction in Lean).
4. **Axiom / Lean formalization note**: Because only `propext`, `Classical.choice`, `Quot.sound` are permitted (so `native_decide` is disallowed), checking $20\text{M}$ subsets directly in the Lean kernel is infeasible, and `W` only gives a $2\times$ point-stabilizer symmetry reduction ($|H| = 2$). Even though `ehx.c` shows the local invariant `inv` alone already rules out all $19.8\text{M}$ connected splits with `candidates = 0`, you will likely want either the `|Aut| = 504` graph (18× stabilizer reduction, plus cleaner $\mathrm{PSL}(2,8)$ structure) or a branch-and-bound / structural certificate rather than flat enumeration in Lean.

---

### (4) Literature status and known 28-vertex non-Cayley graphs

- **Gillibert's Equal Halves conjecture (2026)**: I do not have reliable knowledge of 2026 literature on this conjecture or whether a counterexample has already been published; you should check the original 2026 source/preprint and recent arXiv postings directly.
- **28-vertex non-Cayley vertex-transitive graphs without fixed-point-free involutions**: The underlying graphs *are* well-known in the algebraic graph theory literature on non-Cayley vertex-transitive graphs and semiregular automorphisms (e.g., McKay & Praeger 1994/1996, Holt & Royle 2020 census):
  - At order 10, the **Petersen graph** ($\mathrm{Aut} = S_5$) already has no fixed-point-free involution, yet still admits a connected equal-halves split ($C_5 \sqcup C_5$, swapped by an element of order 4 in $S_5$).
  - At order 28, the **Coxeter graph** (3-regular, $\mathrm{Aut} = \mathrm{PGL}(2, 7)$ of order 336) likewise has no fixed-point-free involution (every involution fixes 4 vertices), though your note indicates it still admits a split.
  - Order $28 = 4 \cdot 7$ is the smallest even order at which a rigid vertex-transitive graph arises from a transitive group with **elementary abelian Sylow 2-subgroup** ($\mathbb{Z}_2^3$, exponent 2) and nontrivial 2-point stabilizer ($C_2$), namely $\mathrm{AGL}(1,8)$, $\mathrm{A\Gamma L}(1,8)$, $\mathrm{PSL}(2,8)$, and $\mathrm{P\Gamma L}(2,8)$ — where not only are there no fixed-point-free involutions, there is **no automorphism at all** whose cycles all have even length (so no automorphism can swap $A$ and $B$). I am not aware of prior literature specifically proving that these 28-vertex $\mathrm{AGL}(1,8)$ / $\mathrm{PSL}(2,8)$ orbital graphs lack connected isomorphic induced halves (even via a non-automorphism isomorphism).

