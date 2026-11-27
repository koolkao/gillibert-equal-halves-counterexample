# gemini (427 s)

### Referee Report — `gillibert-equal-halves-counterexample` v1.1

---

### Assessment by Review Area

1. **Faithfulness (`.tex` ↔ PR #337 ↔ `OMA.disproof` ↔ `Check.lean`).**
   - `lean/OMAStatements/S_gillibert_equal_halves.lean` faithfully translates `equal_halves_conjecture.tex`: finite (`[Fintype V]`), simple undirected (`SimpleGraph V`), connected (`G.Connected`, which includes singletons and excludes empty graphs), vertex-transitive (`∀ u v, ∃ φ : G ≃g G, φ u = v`), even order (`Even (Fintype.card V)`), and a partition into two nonempty parts (`A` and `Aᶜ`) with connected isomorphic induced subgraphs (`G.induce A`, `G.induce Aᶜ`). Quantifying over `V : Type` (universe 0) is faithful for finite graphs and poses no issue for a disproof (`Fin 28 : Type`).
   - `OMA.disproof : ¬ (type_of% @OMA.S_gillibert_equal_halves.main)` instantiates the universally quantified conjecture at `EH.W` (`SimpleGraph (Fin 28)`), `EH.W_connected`, `EH.W_vt`, and `⟨14, rfl⟩`, and discards the nonemptiness and half-connectivity hypotheses (proving the stronger claim that `W` has no isomorphic induced 14/14 split at all). Because `type_of%` extracts only the type of `main`, the proof does not depend on the `sorry` stub, consistent with `#print axioms OMA.disproof` reporting only `[propext, Classical.choice, Quot.sound]`.
   - `lean/Check.lean` is a genuine standalone restatement: it spells out `IsVertexTransitive` and every hypothesis using only standard Mathlib definitions, and closes `equal_halves_false` directly with `OMA.disproof`, confirming definitional equality of the types.
   - Spot-checking the graph6 string of census 2659 (`[}aKKQacQ...oq_S`, 63 payload chars = 378 bits = $\binom{28}{2}$) against `EH.nbL` matches on the vertices checked (0–7 and 27); `VERIFICATION.txt` confirms full vertex-by-vertex agreement, and in any event soundness of `OMA.disproof` does not depend on the graph6 encoding.

2. **Correctness of the Lean certificate (`lean/GillibertDisproof.lean`).**
   - **Involution `τ` and WLOG `c 0 = true`:** `swapFun` uses `φ` on `A` and `φ.symm` on `Aᶜ`, proved involutive (`swapFun_invol`), side-swapping (`swapFun_mem`), and adjacency-preserving on same-side pairs (`swapFun_adj`). The colouring `c n := decide (n ∈ A) == decide (0 ∈ A)` handles `0 ∉ A` cleanly by taking the indicator of `Aᶜ` instead of `A`, guaranteeing `c 0 = true` without using vertex-transitivity, while keeping `c u = c w ↔ (u ∈ A ↔ w ∈ A)` and `c (τ v) = !c v`.
   - **Same-side statistics and `d2C`:** `triL` and `d2L` are verified against `nb` by `decide +kernel` (`triL_eq`, `d2L_eq`, `d2L_snd`, `*_nodup`, `*_lt`). Crucially, `d2C_card'` counts vertices `w` with `w ≠ v`, `¬ W.Adj v w`, `c v = c w`, and `∃ u, W.Adj v u ∧ W.Adj w u ∧ c v = c u`. Because `W[A]` and `W[Aᶜ]` are *induced* subgraphs, `¬ W.Adj v w` coincides with non-adjacency in `v`'s side, so `d2C` genuinely counts vertices at distance exactly 2 *within the vertex's own side*, and `d2C_inv` uses `hτa` strictly on same-side pairs. Although `cnt o 4` truncates to 4 bits (`toBits 4`), `toBits 4 (stat (τ v)) = toBits 4 (stat v)` remains `τ`-invariant regardless (and on `|A| = 14`, all three stats are $\le 13 < 16$ anyway).
   - **Equal counts and `|A| = 14`:** `sides_eq` uses `Finset.card_equiv τ` to equate the counts of any `τ`-invariant predicate on the two sides; `count14` applies this to `fun _ => true` to get `|A| = 14`; `test_false` shows `mode = 0` tests evaluate to `false` (even total count) and `mode > 0` tests evaluate to `false` (`orAll_zip_self` on equal `toBits` lists). Thus `circuit_false` holds whenever `φ` exists.
   - **Stabiliser reduction:** `stabWordsD` has 18 words (dihedral $D_9$, order $504/28 = 18$); `stab_ok` verifies each fixes `0` and maps `{1..9}` into `{1..9}`; `coverage_data` verifies all 512 9-bit patterns map into the 46 elements of `repsD` (matching Burnside's lemma for $D_9$ on $2^9$: $(512 + 6\cdot 2 + 2\cdot 8 + 9\cdot 32)/18 = 46$). Conjugating `τ` by `g = autWord w` preserves `hτc` and `hτa`, and `pattern c' = permPat w (pattern c) ∈ repsD`.
   - **Bit-plane transfer:** `natHom` proves `testBit j` (for `j < N`) is a homomorphism from `natOps N` to `boolOps`; `IsHom.circuit'` transfers the whole circuit structurally; `planes_bit` and `chunk_bit` establish exact correspondence between the `2^18` bit positions and all `2^18` colourings of vertices `10..27`; `allChunks` covers all 46 entries of `repsD`.
   - **Vertex-transitivity & connectivity:** `goodPerm_spec` and `autOf` correctly build `W ≃g W` from the 3 verified involution tables in `gensD`; `words_ok` gives automorphisms mapping `0 ↦ v` for all `v`, so `φu.symm.trans φv` maps `u ↦ v` (`W_vt`). `W_near` checks every vertex is at distance $\le 2$ from `0`, yielding `W_connected`.
   - **No soundness gaps found** in any `decide +kernel` call or proof step.

3. **Data consistency.**
   - All 8 graph6 strings match identically across `witnesses.tsv`, `results-ehx.txt`, and `results-independent.txt` (and `1935`/`2659`/`4091` match v1.0).
   - Degrees, edge counts ($14k$), complementary degree sums ($k + k' = 27$), complementary edge sums ($E + E' = 378$), and automorphism group orders (`56` and `504`) are all consistent.
   - The `(census_index, file, line)` offsets are internally consistent and respect complement symmetry of the Holt–Royle census: `k=09` offset is `1473` for both 1935 and 2659; `k=10` offset is `2675` (giving 1,202 graphs of degree 9); `k=17` offset is `21372`; `k=18` offset is `23175` (leaving `25850 - 1473 - 23175 = 1202` graphs of degree 18).
   - The `AGL(1,8)` orbital decomposition for `1935` checks out ($3$ self-paired orbitals of degree $1$ and $6$ undirected orbitals of degree $4$, so $1 + 4 + 4 = 9$ is indeed a union of three undirected orbital graphs; `p` and `q` have the right cycle structures and preserve the edges checked).

---

### Findings

#### Blocker

1. **Uncommitted review files referenced in `README.md`**
   - **Where:** `README.md`, "How it was checked", bullet **Reviews** (diff lines 86–87).
   - **Problem:** `README.md` refers to `reviews/v1.1/` and `REVIEW-RESPONSES.md`, neither of which exists in the v1.1 diff yet. Tagging v1.1 before adding them will publish dead references.
   - **Fix:** Ensure `reviews/v1.1/` and `REVIEW-RESPONSES.md` are committed at the exact paths named in `README.md` before tagging/releasing v1.1 (or remove the reference if they are not shipped in v1.1).

#### Should-fix

2. **Missing `lean/lake-manifest.json` and untested clean-clone `lake exe cache get`**
   - **Where:** `lean/` (absent file), `README.md` ("Build"), `VERIFICATION.txt` item 3.
   - **Problem:** `lean/lakefile.toml` pins `mathlib` to `0df444a…`, but no `lean/lake-manifest.json` is committed, and `VERIFICATION.txt` notes that the standalone `lean/` build was only tested by *reusing* a precompiled Mathlib rather than running the documented commands from a clean clone. Without `lake-manifest.json`, transitive dependencies (`batteries`, `aesop`, `Qq`, etc.) are unpinned, `lake exe cache get` on a fresh checkout can fail or require `lake update` first, and Lake will dirty the working tree by generating `lake-manifest.json`.
   - **Fix:** Commit `lean/lake-manifest.json` generated under Lean `v4.33.1` / Mathlib `0df444a`, and actually run `cd lean && lake exe cache get && lake build && lake env lean Check.lean` in a fresh clone to confirm the commands, wall-clock time, and ~8 GB disk / ~10 GB RAM estimates.

3. **Ambiguous / potentially false claim about Method B degree-sequence counts agreeing across complements**
   - **Where:** `README.md`, "How it was checked", table and item 2 ("The degree-sequence candidate counts agree within each complementary pair, as they must.").
   - **Problem:** For each complementary pair, `bothconnected` differs dramatically (e.g., 19,817,724 for `1935` vs 20,058,300 for `23293`), yet `degseq_candidates` is identical (`363,834` for both; similarly for the other three pairs). Because `README.md` describes `bothconnected` immediately before degree-sequence filtering, a reader naturally infers that `degseq_candidates` is a subset of `bothconnected` — under which reading "as they must" is **mathematically false** (connectivity of halves is not preserved by complements, as the README itself notes 15 lines earlier). Conversely, if `code/eh_indep.py` checks degree sequences and VF2 over **all** 20,058,300 splits regardless of connectivity, then "as they must" is true (since $d_{\overline{G}[A]}(v) = 13 - d_{G[A]}(v)$), and Method B actually rules out *all* isomorphic splits (connected or not).
   - **Fix:** Verify `code/eh_indep.py`'s exact logic. If it checks degree sequences over all 20,058,300 splits (not only `bothconnected`), state that explicitly ("For every split (whether or not both halves are connected) with equal induced degree sequences…"). If it filters by `bothconnected` first, drop "as they must" and explain why the counts happen to coincide (nearly all disconnected splits have an isolated vertex, and diameter 2 prevents isolated vertices on both sides).

4. **Redundant / erroneous appeal to vertex-transitivity for `0 ∈ A`**
   - **Where:** `README.md`, "How it was checked", opening sentence ("By vertex-transitivity we may assume vertex 0 ∈ A, after swapping A and B if necessary.").
   - **Problem:** Vertex-transitivity is not used to assume `0 ∈ A`! For *any* graph and *any* partition $V = A \sqcup B$, vertex `0` belongs to either $A$ or $B$, so swapping $A$ and $B$ puts `0 ∈ A` purely by symmetry of the problem in $(A, B)$ (just as `GillibertDisproof.lean` does without invoking `W_vt`). Mentioning vertex-transitivity here is a mathematical slip that a careful referee will catch immediately.
   - **Fix:** Change to: `By symmetry between A and B we may assume vertex 0 ∈ A, leaving C(27,13) = 20,058,300 candidate sets A per graph.`

5. **Wrong translation side in `verify_witnesses.py` non-Cayley justification**
   - **Where:** `verify_witnesses.py`, module docstring, line 6 ("a Cayley graph of even order has one, the right translation by an element of order 2").
   - **Problem:** Under Gillibert's `.tex` convention (edges `{h, hs}`), **left** translation $h \mapsto th$ is always a graph automorphism, whereas **right** translation $h \mapsto ht$ is *not* an automorphism in general unless $t$ normalizes $S$ (e.g. $t \in Z(H)$). Right translation only works under the opposite left-multiplication Cayley convention `{h, sh}`. Stating "the right translation" without specifying the convention directly contradicts `equal_halves_conjecture.tex` and reads as a group-theory mistake.
   - **Fix:** Change to "left translation by an element of order 2 (for right-multiplication Cayley graphs $\operatorname{Cay}(H, S)$ with edges $\{h, hs\}$)".

6. **Hedge "census index" as a repository convention, especially in `.zenodo.json`, and pin PR #337 commit in `.zenodo.json`**
   - **Where:** `README.md` (top banner and "The witnesses"), `.zenodo.json` (`description`), `lean/GillibertDisproof.lean` (lines 7–8).
   - **Problem:** Holt and Royle's `alltrans28.tar` splits the 28-vertex graphs into 28 files `alltrans28_k=00.gz` … `alltrans28_k=27.gz` and assigns no official global index column.
     - While `README.md` ("The witnesses") and `CHANGELOG.md` properly define the concatenation convention, the README top banner ("not a census index. The census index of that graph is 1935") and `GillibertDisproof.lean` ("number 2659 of the Holt–Royle census") read as if 1935/2659 were official Holt–Royle IDs.
     - Worse, `.zenodo.json` — which is **immutable** once a Zenodo DOI is minted — writes `(Holt-Royle census indices 1935, 2659, ...)` without defining the concatenation convention at all, and references `Left to Solve PR #337` without pinning commit `e99f9f1` (if PR #337 is later edited or closed, the Zenodo description becomes misleading).
   - **Fix:**
     - In the README banner, frame the v1.0 error accurately as mixing two conventions: v1.0 used concatenated positions for `2659` and `4091` but the per-file line number `462` (in `alltrans28_k=09.gz`) for the graph at concatenated position `1935`.
     - In `README.md` ("The witnesses") and `GillibertDisproof.lean`, explicitly note that Holt–Royle's `alltrans28.tar` is split by degree $k$, so "census index" is this repository's convention for the 1-based position across `k=00`…`k=27` concatenated in order, with `(file, line)` as the direct locator in `alltrans28.tar`.
     - In `.zenodo.json`, briefly define the convention ("1-based positions across `alltrans28_k=00.gz`..`k=27.gz` concatenated in order") and pin PR #337 (`commit e99f9f1, open as of Nov 2026`).

7. **Missing "connected" qualifier in the ≤ 26 sanity-check claim**
   - **Where:** `README.md`, "How it was checked", bullet **Sanity check** (diff line 84).
   - **Problem:** "finds valid splits for every even-order vertex-transitive graph on ≤ 26 vertices" is false without the word **connected** (e.g., $3 K_2$ on 6 vertices is even-order vertex-transitive and admits no partition into two connected induced halves).
   - **Fix:** Change to "every **connected** even-order vertex-transitive graph on ≤ 26 vertices". (Optionally also note that the ≤ 26 sweep logs are not archived in this repo.)

8. **Third-party licensing clarity for the reproduced PR #337 statement file**
   - **Where:** `README.md` (final paragraph), `CITATION.cff`, `.zenodo.json`.
   - **Problem:** `CITATION.cff` and `.zenodo.json` declare `Apache-2.0` for the entire record, while `README.md` says "License: Apache-2.0 (code and text). The Lean statement file is Gillibert's, from Left to Solve PR #337, reproduced unchanged so the certificate can be checked." This leaves unclear what license applies to `lean/OMAStatements/S_gillibert_equal_halves.lean` (especially since PR #337 is unmerged).
   - **Fix:** State explicitly the license of `open-math-agents` (or that `lean/OMAStatements/S_gillibert_equal_halves.lean` is third-party material authored by Luc Gillibert from `open-math-agents` PR #337, noting its upstream license / exclusion from Kao's Apache-2.0 copyright), so there is no ambiguity about redistributing it on GitHub and Zenodo.

#### Nits

9. **Truncated SHA-256 hash in `README.md`**
   - **Where:** `README.md`, "Lean certificate (census 2659)" (`sha256 9aed9a7d…20cfd4`).
   - **Problem:** A truncated SHA-256 cannot be verified programmatically.
   - **Fix:** Print the full 64-character hex SHA-256 digest.

10. **Unused `simp` argument warnings in `lean/GillibertDisproof.lean`**
    - **Where:** `lean/GillibertDisproof.lean` (e.g., `IsHom.litV'` where `Bool.false_eq_true, if_false, if_true` are not all used in both branches, and similar `simp` calls), noted in `README.md` and `VERIFICATION.txt`.
    - **Problem:** Harmless, but avoidable clutter in a flagship machine-checked certificate.
    - **Fix:** Prune the unused `simp` arguments so the only warning from `lake build` is the unavoidable `sorry` in `S_gillibert_equal_halves.lean`, and update the `README.md` build comment accordingly.

11. **Minor precision nits in `README.md`**
    - **Where:** `README.md`, "The witnesses", "How it was checked", and "Lean certificate (census 2659)".
    - **Problem:**
      - In "How the proof works" item 3: "(parities, and residues mod 4 of counts of vertices whose statistics have prescribed bits)" slightly compresses the two test modes; more precisely, 9 tests check parity of the *total* count (`mode = 0`) and 6 check equality of the *two sides'* counts mod 4 (`mode = 2`).
      - In item 4: "Connectivity follows from diameter 2" — `W_near` actually checks distance $\le 2$ from vertex 0, which directly gives connectivity (diameter 2 only follows after combining with `W_vt`).
      - Claims not verified by `verify_witnesses.py`: the explicit `p, q` automorphisms and `AGL(1,8)` orbital description of `1935`, `Aut ≅ PSL(2,8)` for `2659`/`24010` (only `|Aut| = 504` is checked), `nbL` matching the `2659` graph6 string, and the existence of Hamiltonian paths in all eight graphs. All are mathematically sound, but adding the `nbL`-vs-graph6 and `p, q` checks to `verify_witnesses.py` (or noting that `verify_witnesses.py` checks `|Aut|` rather than the isomorphism type `PSL(2,8)`) would tighten provenance.
      - `.tex` author line lists `Luc Gillibert, GPT 6 Astra`, whereas `README.md` credits `Luc Gillibert (2026)` (fine given PR #337's `Credit: @Gillibert`, optional to note).

12. **Minor script hardening in `verify_witnesses.py` and `code/census_index.py`**
    - **Where:** `verify_witnesses.py`, `code/census_index.py`.
    - **Problem:**
      - `verify_witnesses.py` prints `nx.diameter(G)` without asserting `diameter == 2` in `checks`, and exits with code `0` even if `ok` is `False`.
      - `code/census_index.py` does not verify that all 8 rows of `witnesses.tsv` were found or exit non-zero on mismatch, and uses `rstrip("\n")` instead of `rstrip("\r\n")`.
    - **Fix:** Add `"diameter==2": nx.diameter(G) == 2` and `sys.exit(0 if ok else 1)` in `verify_witnesses.py`; track `found` and `all_ok` and exit non-zero on failure in `code/census_index.py`.

---

### Verdict

**READY AFTER FIXES**

The mathematical results, data tables, and Lean 4 kernel certificate are sound, faithful to both `equal_halves_conjecture.tex` and PR #337, and free of axiom or verification gaps. Addressing the one pre-publication blocker (committing `reviews/v1.1/` and `REVIEW-RESPONSES.md` before release) and the should-fix items — especially committing `lean/lake-manifest.json` with a clean-clone build test, fixing the `0 ∈ A` vertex-transitivity slip, clarifying Method B's `degseq_candidates` scope, fixing "right translation" in `verify_witnesses.py`, hedging "census index" + pinning PR #337 in `.zenodo.json`, adding "connected" to the ≤ 26 sanity check, and clarifying the third-party statement license — will make v1.1 clean and publication-ready.

