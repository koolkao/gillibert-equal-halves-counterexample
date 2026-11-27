# astra (244 s)

**The WLOG step is valid, and I find no false-negative bug in either enumeration for this 28-vertex graph.** I can also give explicit permutations certifying vertex-transitivity for the supplied graph6 string. The consequential wording question is whether the halves must be **induced**. This particular graph has a Hamiltonian path, so it admits two connected isomorphic halves if edges may be omitted.

**1. WLOG and exhaustiveness.** An isomorphism forces both parts to have 14 vertices. Exactly one part contains 0, so naming that part \(A\) counts each unordered partition once. This uses no automorphism of the graph.

- **C.** `c` starts at the least mask of weight 13. With `u = c & -c` and `v = c + u`, `v` carries past the lowest run of ones, and `((v ^ c) / u) >> 2` restores the displaced ones in the lowest possible positions. This gives the next larger mask of the same weight. The bound `c < 1ULL << 27` allows precisely bits 0 through 26, which become vertices 1 through 27 after the shift. The final successor reaches bit 27 without approaching 64-bit overflow. The count is \(\binom{27}{13}=20{,}058{,}300\). One comment is wrong: `maxout` caps printing, while the search and `cand` counter continue to exhaustion. [ehx.c lines 14–21](code/ehx.c:14)
- **Python.** `first` is the least positive vertex of \(A\). It can be as large as 15, since 12 larger vertices must remain. `range(1,n-h+2)` gives exactly 1 through 15, and `combinations(range(first+1,n),12)` supplies each completion once. There is a genuine small-order bug relevant to the “≤ 26” sanity claim if it refers to this script: at \(n=2\), `h-2` is negative and `itertools.combinations` raises `ValueError`. [eh_indep.py lines 24–31](code/eh_indep.py:24) · [worker range, line 42](code/eh_indep.py:42)

**2. Parsing, connectivity, and isomorphism.** The initial `[` encodes 28. The C decoder reads pairs in graph6 order, with the larger endpoint in the outer loop and the high bit first. Both connectivity routines start from one vertex and repeatedly add exactly the unseen neighbors inside the mask. Python's `conn(adj,0)` would return `True`, but both masks here always have weight 14. [g6.h lines 5–18](code/g6.h:5) · [eh_indep.py lines 6–18](code/eh_indep.py:6)

For a vertex \(v\) of an induced half \(H\), let \(N=N_H(v)\). The C fields are \(|N|\), \(2|E(H[N])|\), and \(\sum_{w\in N}\deg_H(w)\). Each is preserved by an isomorphism carrying \(v\) to its image. The latter two fields are at most 156 and 169 respectively, so their 20-bit slots cannot overlap. Sorting the 14 packed words gives an isomorphism invariant, and `memcmp` compares exactly those 14 words. **Zero C candidates alone suffices.** Python independently compares sorted induced degrees and calls `nx.is_isomorphic` on the two induced subgraphs for every survivor. I reviewed the supplied code by reasoning and did not rerun it, so the numerical counters are reported results. [ehx.c lines 7–10](code/ehx.c:7) · [C comparison, lines 17–18](code/ehx.c:17) · [Python comparison, lines 32–37](code/eh_indep.py:32)

**3. Vertex-transitivity and the precise statement.** In the zero-based labeling of the supplied graph6 string, the following two permutations preserve adjacency. They give a short certificate for Lean independent of the census index, pynauty, and the claimed orbital description. [Witness graph6, line 7](code/witness_equal_halves.md:7)

```text
p = (0 1 12 22 18 13 3)(2 27 21 9 24 20 25)
    (4 10 15 11 6 8 23)(5 16 26 7 17 14 19)

q = (1 2)(3 4)(6 7)(8 9)(11 12)(13 14)(15 16)
    (17 18)(19 20)(21 22)(23 24)(26 27)
```

For each permutation, the finite check is `adj(i,j) = adj(p(i),p(j))` or its counterpart for `q`, for all \(i<j\). Transitivity is then immediate: the \(p\)-cycle of 0 contains 1, 3, and 18, and \(q\) sends these to 2, 4, and 17, one in each of the other three \(p\)-cycles.

Here is a Hamiltonian path in the same labeling. The line break divides it into two paths on 14 vertices each.

```text
7  4  12  1  8  13  11  2  10  17  16  5  6  0
9  14  15  18  22  25  21  20  27  24  23  26  19  3
```

Thus the graph is connected. It also shows exactly why the source wording matters. If PR #337 requires \(G[A]\cong G[B]\), the programs test the right condition, including isomorphisms that do not extend to the ambient graph. If the source asks only for vertex-disjoint isomorphic connected subgraphs covering the vertices, the displayed paths **satisfy** that requirement. The supplied witness note explicitly says \(G[A]\) and \(G[B]\). I have not independently verified the original conjecture text. [Statement as supplied, lines 3–4](code/witness_equal_halves.md:3)

**4. Non-Cayley status and prior literature.** The involution search has a meaningful distinction between `NOINV` and `LIMIT`. Branching on the least unpaired vertex and pairing it with each available larger vertex is exhaustive. Each branch checks both new vertices against every previously paired vertex. The edge between the two new vertices maps to itself. A completed `NOINV` therefore excludes a fixed-point-free involutive automorphism and proves non-Cayley status, since an even-order regular group contains an involution. A `LIMIT` result proves neither claim. The absence of such an involution alone would not exclude an induced split. [eh.c lines 7–17](code/eh.c:7) · [result handling, lines 23–27](code/eh.c:23)

I do not know a published result identifying this graph, or another order-28 graph, as a counterexample to the **induced** Equal Halves conjecture. The Holt–Royle entry supplies provenance for the graph. It does not by itself establish prior recognition of the partition property, and I cannot assess priority from the supplied material.

