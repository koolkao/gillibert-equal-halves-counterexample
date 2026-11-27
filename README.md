# Counterexamples to Gillibert's Equal Halves conjecture

> **New in v1.2.**
> - **320 more counterexamples: 316 on 30 vertices and 4 on 36 vertices.** Each was confirmed by two independently implemented
>   exhaustive programs; see [The 30-vertex witnesses](#the-30-vertex-witnesses) and
>   [The 36-vertex witnesses](#the-36-vertex-witnesses).
> - **Left to Solve.** The statement (PR #337) was merged unchanged, with the same sha256. Our Lean disproof was
>   merged as PR [#5576](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/5576) on 27 November 2026.
> - **Gillibert's other two conjectures**, Geodesic Deletion and Fair Traversal. We checked every connected
>   vertex-transitive graph on at most 47 vertices and found no counterexample. Partial checks of cubic
>   vertex-transitive graphs (to 1280 vertices) and of orbital graphs (48 to 400 vertices) found none either. Coverage
>   and the numerical nature of the Fair Traversal checks are stated in [other-conjectures/](other-conjectures/RESULTS.md).
>
> See [CHANGELOG.md](CHANGELOG.md).

> **Index correction in v1.1.** v1.0 mixed two ways of numbering graphs in the Holt–Royle census files. For census
> 2659 and 4091 it gave the position in the concatenation of all the files. For the first witness it gave **462**,
> which is that graph's line number inside the file `alltrans28_k=09.gz`. In the concatenated numbering used for the
> other two, that graph is **1935**. The graph, its graph6 string and every result about it are unchanged. v1.1 uses
> the concatenated index throughout, defined below, and gives the (file, line) pair next to each index. See
> [CHANGELOG.md](CHANGELOG.md).

**Conjecture** (Luc Gillibert and GPT 6 Astra, note dated 17 November 2026;
[source](https://github.com/Gillibert/ConjecturesGillibert/blob/main/equal_halves_conjecture.tex)). Every connected
vertex-transitive graph G of even order admits a partition V = A ⊔ B, with A and B nonempty, such that the induced
subgraphs G[A] and G[B] are connected and isomorphic. The note proves the conclusion whenever G has a fixed-point-free
involutive automorphism, hence for all connected Cayley graphs of even order. It leaves the remaining case open. A
formal statement, by Gillibert, is in Left to Solve PR
[#337](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/337). We use the same reading: the halves are
**induced** subgraphs, so |A| = |B| = n/2.

**Result.** The conjecture is false. We give eight connected vertex-transitive graphs on 28 vertices that admit no
such partition. None of them is a Cayley graph, and they form four complementary pairs. For one of them (census 2659)
the Lean 4 kernel also checks that no partition exists, against the statement of PR #337. v1.2 adds 316 such graphs
on 30 vertices and 4 on 36 vertices. None of them is a Cayley graph either. The 30-vertex graphs have automorphism
groups of order 60 with the element orders of A5, and the 36-vertex graphs groups of order 504 with the element
orders of PSL(2,8) (checked by `verify_witnesses_n30_n36.py`).

## The witnesses

The Holt–Royle census of vertex-transitive graphs on 28 vertices (`alltrans28.tar`, doi:10.5281/zenodo.4010122) comes
as 28 files, `alltrans28_k=00.gz`, …, `alltrans28_k=27.gz`. File k=kk holds the kk-regular graphs, 25,850 graphs in
all, one graph6 string per line. The census itself has no global numbering. **"Census index" here is our
convention**: the 1-based line number in the concatenation of the files k=00, k=01, …, k=27, in that order. The
(file, line) pair locates each graph directly. `code/census_index.py` recomputes both from the census files.

| Census index (ours) | File, line | Degree | Edges | \|Aut\| | Complement of | In v1.0 |
|---|---|---|---|---|---|---|
| 1935 | `k=09`, line 462 | 9 | 126 | 56 | 23293 | yes, listed as "462" |
| 2659 | `k=09`, line 1186 | 9 | 126 | 504 | 24010 | yes |
| 4091 | `k=10`, line 1416 | 10 | 140 | 56 | 21479 | yes |
| 4355 | `k=10`, line 1680 | 10 | 140 | 56 | 21933 | new |
| 21479 | `k=17`, line 107 | 17 | 238 | 56 | 4091 | new |
| 21933 | `k=17`, line 561 | 17 | 238 | 56 | 4355 | new |
| 23293 | `k=18`, line 118 | 18 | 252 | 56 | 1935 | new |
| 24010 | `k=18`, line 835 | 18 | 252 | 504 | 2659 | new |

The graph6 strings are in [`witnesses.tsv`](witnesses.tsv), one per row, with the data above. Some contain
backslashes and backticks, so read them with `read -r` in a shell, or with a CSV reader.

- **Basic properties.** All eight are connected, have diameter 2, form a single vertex orbit, and have a Hamiltonian
  path.
- **Complements.** Complementation maps induced subgraphs to induced subgraphs, so an isomorphic split of one graph
  of a pair is also an isomorphic split of the other. Connectivity of the halves is not preserved, however, so each
  graph was checked on its own.
- **Not Cayley.** None of the eight has a fixed-point-free involutive automorphism. With the source's convention
  (edges {h, hs} of Cay(H, S)), a Cayley graph of even order always has one: left multiplication by an element of
  order 2. That is exactly why Gillibert's argument does not apply.
- **1935.** Two automorphisms that generate a vertex-transitive group (checked by `verify_witnesses.py`):
  - p = (0 1 12 22 18 13 3)(2 27 21 9 24 20 25)(4 10 15 11 6 8 23)(5 16 26 7 17 14 19);
  - q = (1 2)(3 4)(6 7)(8 9)(11 12)(13 14)(15 16)(17 18)(19 20)(21 22)(23 24)(26 27).
- **2659 and 24010.** |Aut| = 504, the order of PSL(2,8). The isomorphism type of the group was not machine-checked.

## How it was checked

By the symmetry between A and B we may assume vertex 0 ∈ A. That leaves C(27,13) = 20,058,300 candidate sets A per
graph. Two programs that share no code checked every candidate, for each of the eight graphs.

| Census index | Method A (`code/ehx.c`): splits with both halves connected / surviving the invariant filter | Method B (`code/eh_indep.py`): of those, splits with equal induced degree sequences / isomorphic |
|---|---|---|
| 1935 | 19,817,724 / 0 | 363,834 / **0** |
| 2659 | 19,818,396 / 0 | 1,235,502 / **0** |
| 4091 | 19,991,646 / 0 | 315,814 / **0** |
| 4355 | 19,991,590 / 0 | 610,374 / **0** |
| 21479 | 20,058,300 (all) / 0 | 315,814 / **0** |
| 21933 | 20,058,300 (all) / 0 | 610,374 / **0** |
| 23293 | 20,058,300 (all) / 0 | 363,834 / **0** |
| 24010 | 20,058,300 (all) / 0 | 1,235,502 / **0** |

1. **Method A (C).** For each candidate with both halves connected, compare the sorted per-vertex triples of the two
   halves: induced degree, triangle count and neighbour-degree sum. These are isomorphism invariants, and no
   candidate passes. Output: `results-ehx.txt`.
2. **Method B (Python).** Independently recount the splits with both halves connected. For each of these with equal
   induced degree sequences, run an exact isomorphism test (networkx VF2). Output: `results-independent.txt`.
   - The two programs agree on the number of splits with both halves connected for every graph.
   - The degree-sequence counts also coincide within each complementary pair. Complementation maps equal degree
     sequences to equal degree sequences, and the coincidence shows that every such split of the sparser graph has
     both halves connected. It is a consistency check, not a logical necessity.
3. **Witness properties.** `verify_witnesses.py` (networkx) independently checks the following, and exits non-zero
   on any failure:
   - order, regularity, edge count, connectivity and diameter;
   - the whole automorphism group (vertex-transitivity, |Aut|, no fixed-point-free involution);
   - the complement pairing;
   - a Hamiltonian path;
   - the generators p, q above.
4. **Lean certificate for census 2659** (next section).
5. **Run history.** Method A was run on all eight graphs before v1.0. Method B was run for 1935, 2659 and 4091 for
   v1.0, for 4355 and 23293 just after the v1.0 release, and for 21479, 21933 and 24010 on 27 November 2026 (an
   earlier attempt failed on a shell-quoting bug with backslashes).

- **Sanity check of the pipeline.** On 10 to 26 vertices, every connected even-order vertex-transitive graph in the
  census has a valid split. Graphs with a fixed-point-free involutive automorphism are covered by Gillibert's lemma.
  For each of the others (2 on 10, 4 on 18 and 132 on 26 vertices), the search found an explicit split.
  - On 28 vertices the invariant filter left candidates for ten further graphs. The exact test found a split for each
    of them.
  - `code/sanity-splits.txt` lists the splits for these ten 28-vertex graphs and for the one 26-vertex graph that
    needed the exact test. Each was re-checked with networkx: connected, isomorphic halves.
- **Reviews.** Automated referee reviews (Astra 6.2 and Gemini 4 Neon) of v1.0 are in `reviews/`. Reviews of the v1.1
  changes and the Lean certificate are in `reviews/v1.1/`, answered in `REVIEW-RESPONSES.md`. These are not human
  peer review.
- **Non-induced reading.** If "halves" were not required to be induced, each of the eight 28-vertex graphs would
  split: each has a Hamiltonian path, and its two 14-vertex halves are isomorphic paths. The source and PR #337 both use induced
  subgraphs.

## The 30-vertex witnesses

**Where they are.** The Holt–Royle census on 30 vertices (`alltrans30.tar`) has 30 files, `alltrans30_k=00.gz`, …,
`alltrans30_k=29.gz`, with 46,308 graphs in all. As for 28 vertices, the census index is our convention: the 1-based
line number in the concatenation of the files k=00, …, k=29, in that order.

[`witnesses30.tsv`](witnesses30.tsv) gives, for each of the 316 graphs:

- the census index, file and line, degree, edges, |Aut|, and the complement (all 316 form 158 complementary pairs);
- the counts from both exhaustive programs;
- the graph6 string.

**How the candidates were found.** We searched all 46,236 connected graphs in the census.

1. A graph with a fixed-point-free involutive automorphism splits by Gillibert's lemma. We found such an involution
   for all but 806 graphs (`code/eh.c`).
2. For the 806 others, two heuristic split finders (`code/ehs.c`, `code/ehsa.c`) found a valid split for 489.
3. The remaining 317 graphs all have an automorphism group of order 60. Both exhaustive programs below ran on all
   317. For 316 of them neither program found a split, and the two programs agree exactly on the number of splits
   with both halves connected. The other graph, census 44212, does split (positive control): A2 stopped at its first
   isomorphic split, and C found 60 isomorphic splits out of 984,796 candidates.

**The two exhaustive programs.** By the symmetry between A and B, both assume 0 ∈ A. That leaves C(29,14) = 77,558,760
sets A per graph.

- **Method A2 (`code/ehx2.c`, C + nauty).** For each candidate with both halves connected, compare the sorted triples
  (induced degree, 2 × triangles, sum of neighbour degrees). Test any survivor by nauty canonical forms.
- **Method C (`code/ehc.c`, plain C, new in v1.2).** It is written from scratch, independently of A2: its own
  graph6 parser, a recursive subset enumeration, connectivity by flooding, and a filter on equal induced-degree
  histograms (method B's filter). Every candidate that passes gets an exact backtracking isomorphism test.
- **Method C reproduces earlier counts.** On census 2659 (28 vertices) it gives 19,818,396 / 1,235,502, the v1.1
  counts of methods A and B, in 4 seconds.
- **Method B too.** Census 397, 7090 and 25095 were also run through method B (`code/eh_indep.py`, Python +
  networkx VF2). For 397 all three programs report 52,720,012 splits with both halves connected and no isomorphic
  split. B and C both report 1,456,810 splits with equal degree sequences; A2's stronger filter leaves none. For 7090
  and 25095, B and C agree (77,466,900 / 920,978 and 77,558,730 / 588,814), and so does A2's both-connected count.

Raw outputs: `results-n30-A2.txt`, `results-n30-C.txt`, `results-n30-B.txt` (all 317 graphs; B for census 397).
`code/build_witnesses.py` rebuilds both tables from them and the census files, and exits non-zero on any disagreement:

    python3 code/build_witnesses.py <dir of alltrans30_k=*.gz> results-n30-A2.txt results-n30-C.txt results-n30-B.txt 30 > witnesses30.tsv
    python3 code/build_witnesses.py <dir of alltrans36_k=*.gz> results-n36-A2.txt results-n36-C.txt /dev/null 36 > witnesses36.tsv
    python3 verify_witnesses_n30_n36.py witnesses30.tsv 30; python3 verify_witnesses_n30_n36.py witnesses36.tsv 36

The C programs need a 64-bit `long` (LP64, as on macOS and Linux).

**Properties** (`verify_witnesses_n30_n36.py`, networkx only). For every listed graph it checks:

- order 30, regularity, connectivity and vertex-transitivity;
- |Aut| = 60, from the full automorphism group enumerated by VF2;
- the element orders of A5 (1 + 15 + 20 + 24);
- no fixed-point-free involutive automorphism, so these graphs are not Cayley graphs (same argument as for 28 vertices;
  also, A5 has no subgroup of order 30).
- the complement pairing: the 316 graphs form 158 complementary pairs, with degrees d and 29 − d for d = 6, …, 14.

## The 36-vertex witnesses

The census on 36 vertices has 1,963,202 graphs. Of the connected ones, all but four were split explicitly, either by
a fixed-point-free involution or by the heuristic finders. The four exceptions are census 4390, 400687, 1693952 and
1961014. They have degrees 7, 14, 21 and 28, form two complementary pairs, and each has |Aut| = 504, with the element
orders of PSL(2,8). Each has C(35,17) = 4,537,567,650 candidate sets A with 0 ∈ A.

Both exhaustive programs ran on all four. Neither found a split, and they agree exactly on the number of splits
with both halves connected:

| Census index | File, line | Degree | Complement of | Both halves connected (A2 = C) | A2: invariant candidates | C: equal degree histograms |
|---|---|---|---|---|---|---|
| 4390 | `k=07`, line 2771 | 7 | 1961014 | 3,700,648,112 | 504 | 51,800,938 |
| 400687 | `k=14`, line 134649 | 14 | 1693952 | 4,537,352,190 | 0 | 55,699,196 |
| 1693952 | `k=21`, line 133684 | 21 | 400687 | 4,537,567,650 (all) | 0 | 55,699,196 |
| 1961014 | `k=28`, line 2209 | 28 | 4390 | 4,537,567,650 (all) | 504 | 53,001,284 |

None of them is a Cayley graph. A Cayley graph of even order always has a fixed-point-free involutive automorphism
(see `verify_witnesses.py`), and these graphs have none. Their automorphism groups have the element orders of
PSL(2,8), which has no subgroup of order 36 to act regularly; we did not machine-check the isomorphism type. Raw outputs: `results-n36-A2.txt`, `results-n36-C.txt`.

[`witnesses36.tsv`](witnesses36.tsv) lists the confirmed graphs in the same format as `witnesses30.tsv`.
`verify_witnesses_n30_n36.py witnesses36.tsv 36` checks the same properties as for 30 vertices.

## Lean certificate (census 2659)

`lean/GillibertDisproof.lean` proves

    theorem OMA.disproof : ¬ (type_of% @OMA.S_gillibert_equal_halves.main)

This is the negation of the conjecture as stated in Left to Solve PR #337:
`statements/gillibert-equal-halves.lean` at the PR's head commit `e99f9f1a0acd655514b902c3f36cd7f934cab4fb`, with
sha256 `9aed9a7df8bb9b61eeeed7e8a06a2f5d923abda0c84212822b3d08c5fb20cfd4`.

- **The statement is fetched, not copied.** That file is Gillibert's and is not redistributed here.
  `lean/fetch_statement.sh` downloads it from GitHub at that commit and checks the hash.
- **PR status.** PR #337 was merged into Left to Solve with the statement unchanged: on upstream `main`,
  `statements/gillibert-equal-halves.lean` has the same sha256. The certificate was accepted and merged as PR
  [#5576](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/5576) (27 November 2026).
- **Check file.** `lean/Check.lean` restates the negation from the source text, with vertex-transitivity written out,
  and prints the axioms:

      'OMA.disproof' depends on axioms: [propext, Classical.choice, Quot.sound]
      'equal_halves_false' depends on axioms: [propext, Classical.choice, Quot.sound]

The certificate uses only Mathlib and contains no `sorry`, no `native_decide` and no added axioms. The statement
file's own `main` is a `sorry` stub, because it is the conjecture. The certificate proves its negation and uses only
its type.

**How the proof works.**
1. **An involution.** An isomorphism φ : W[A] ≃ W[Aᶜ] gives an involution τ of the 28 vertices: φ on A, φ⁻¹ on Aᶜ.
   τ swaps the sides and preserves adjacency within each side. Connectivity of the halves is not used.
2. **Invariant statistics.** Three per-vertex statistics are therefore τ-invariant, each taken within the vertex's own
   side: degree, triangle count, and the number of vertices at distance exactly 2. So every predicate of these
   statistics has equal counts on the two sides, and |A| = 14.
3. **Kernel computation.** The certificate uses fifteen tests. Nine say that the total number of vertices whose
   statistics have prescribed low bits is even. Six say that these counts agree mod 4 on the two sides. The kernel
   checks (`decide +kernel`) that every 2-colouring of the vertices, with vertex 0 coloured `true` (the colour of its
   own side), has unequal sides or fails a test.
   - The stabiliser of vertex 0 (order 18) reduces the colourings of its 9 neighbours to 46 representatives.
   - For each representative, all 2^18 colourings of the remaining vertices are evaluated at once, on 2^18-bit
     integers (bit planes). A generic lemma transfers this to the Boolean statement bit by bit.
4. **Properties of the graph.** Vertex-transitivity is proved from three explicit automorphisms and 28 words in them.
   Connectivity follows because every vertex is within distance 2 of vertex 0. The adjacency lists in the file equal
   the graph6 string of census 2659 under the same vertex labels.

The tests were found by a greedy search, but the proof does not depend on that: the kernel checks that they suffice.

**Build.** Requirements: [elan](https://github.com/leanprover/elan), curl, and disk for the prebuilt Mathlib (Mathlib
and its dependencies took 7.5 GB in our environment). Compiling the certificate took about 50 s and close to 10 GB
of memory on our machine. Our runs reused an already compiled Mathlib at the same commit.

    cd lean
    ./fetch_statement.sh      # the PR #337 statement, checked by sha256
    lake exe cache get        # prebuilt Mathlib at commit 0df444a (Lean v4.33.1, as in the Left to Solve CI)
    lake build                # warnings: the statement's `sorry` stub and unused simp arguments
    lake env lean Check.lean

We also ran the Left to Solve checker (`tools/check.sh` of open-math-agents) locally on Lean v4.33.1 / Mathlib
0df444a, on upstream main with PR #337's statement in place. It accepts the same file. The identical file (same
sha256, `539a00eb…a5014`) was then submitted and merged as `proofs/gillibert-equal-halves.lean` in Left to Solve PR
[#5576](https://github.com/GuillaumeBAUD-coder/open-math-agents/pull/5576).

## Status and novelty

Before v1.0 (27 November 2026) we found no counterexample to the conjecture, either in the source repository (which
had no issues) or in the discussion of PR #337. v1.0 gave three of the eight graphs. v1.2 adds the 30- and 36-vertex graphs.

- **10 to 26 vertices.** Every connected vertex-transitive graph of even order splits (see the sanity check above).
- **2 to 8 vertices.** Method C checked K2 and the 17 connected VT graphs on 4, 6 and 8 vertices: all
  split.
- **32, 34 and 38 vertices.** Every connected graph either has a fixed-point-free involution, so it is covered by
  Gillibert's lemma, or got an explicit split from the heuristic finders. These splits were not re-verified
  independently.

So, as far as our pipeline shows, the even orders up to 38 that have counterexamples are exactly 28, 30 and 36.

## Data and credit

- **Census.** D. Holt and G. Royle, *A census of small transitive groups and vertex-transitive graphs*, J. Symbolic
  Comput. 101 (2020) 51–60, doi:10.1016/j.jsc.2019.06.006. Data: doi:10.5281/zenodo.4010122 ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)). Only the
  eight 28-vertex, 316 30-vertex and four 36-vertex witness graph6 strings and their positions are reproduced here, with the eleven
  graph6 strings in `code/sanity-splits.txt` and one 42-vertex graph6 string in `other-conjectures/data/`.
- **Cubic census** (used only in `other-conjectures/`). P. Potočnik, P. Spiga and G. Verret, *Cubic vertex-transitive
  graphs on up to 1280 vertices*, J. Symbolic Comput. 50 (2013) 465–477, doi:10.1016/j.jsc.2012.09.002. Data:
  doi:10.5281/zenodo.6576526 (Azarija et al., CC BY 4.0). No census data is reproduced.
- **Conjecture:** Luc Gillibert and GPT 6 Astra (the note's byline). **Formal statement:** Luc Gillibert (Left to
  Solve PR #337).
- **Author:** Ming-Chih Kao (Stanford University). The computations and the Lean certificate were developed with Claude
  (Anthropic). v1.0 and v1.1 were reviewed by Astra 6.2 and Gemini 4 Neon; the v1.2 additions were reviewed by Astra 6.2 and Gemini 4 Neon before release (`reviews/v1.2/`). The author reviewed the work
  and takes responsibility for it.

License: Apache-2.0, for the code and text in this repository. The census data and the PR #337 statement are not
covered by it: the census strings remain under CC BY 4.0, and the statement is downloaded from its source.
