# Counterexamples to Gillibert's Equal Halves conjecture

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
the Lean 4 kernel also checks that no partition exists, against the statement of PR #337.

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
- **Non-induced reading.** If "halves" were not required to be induced, every graph here would split: each has a
  Hamiltonian path, and its two 14-vertex halves are isomorphic paths. The source and PR #337 both use induced
  subgraphs.

## Lean certificate (census 2659)

`lean/GillibertDisproof.lean` proves

    theorem OMA.disproof : ¬ (type_of% @OMA.S_gillibert_equal_halves.main)

This is the negation of the conjecture as stated in Left to Solve PR #337:
`statements/gillibert-equal-halves.lean` at the PR's head commit `e99f9f1a0acd655514b902c3f36cd7f934cab4fb`, with
sha256 `9aed9a7df8bb9b61eeeed7e8a06a2f5d923abda0c84212822b3d08c5fb20cfd4`.

- **The statement is fetched, not copied.** That file is Gillibert's and is not redistributed here.
  `lean/fetch_statement.sh` downloads it from GitHub at that commit and checks the hash.
- **PR status.** As of 27 November 2026, PR #337 is open and not merged. If the merged statement changes, the
  certificate must be checked again.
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
0df444a, on upstream main with PR #337's statement in place. It accepts the same file. This was not the hosted CI,
and the file was not submitted, because the statement PR is still open.

## Status and novelty

Before v1.0 (27 November 2026) we found no counterexample to the conjecture, either in the source repository (which
had no issues) or in the discussion of PR #337. v1.0 gave three of the eight graphs.

## Data and credit

- **Census.** D. Holt and G. Royle, *A census of small transitive groups and vertex-transitive graphs*, J. Symbolic
  Comput. 101 (2020) 51–60, doi:10.1016/j.jsc.2019.06.006. Data: doi:10.5281/zenodo.4010122 (CC BY 4.0). Only the
  eight graph6 strings and their positions are reproduced here, and the eleven graph6 strings in
  `code/sanity-splits.txt`.
- **Conjecture:** Luc Gillibert and GPT 6 Astra (the note's byline). **Formal statement:** Luc Gillibert (Left to
  Solve PR #337).
- **Author:** Ming-Chih Kao (Stanford University). The computations and the Lean certificate were developed with Claude
  (Anthropic) and reviewed by Astra 6.2 and Gemini 4 Neon. The author reviewed the work and takes responsibility for
  it.

License: Apache-2.0, for the code and text in this repository. The census data and the PR #337 statement are not
covered by it: the census strings remain under CC BY 4.0, and the statement is downloaded from its source.
