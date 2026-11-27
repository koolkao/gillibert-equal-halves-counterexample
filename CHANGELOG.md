# Changelog

## v1.1.0 (27 November 2026)

- **Index correction.** v1.0 mixed two numberings of the Holt–Royle census files. It listed one witness as "462",
  its line number inside `alltrans28_k=09.gz`, while 2659 and 4091 were positions in the concatenation of
  `alltrans28_k=00.gz` … `alltrans28_k=27.gz`. In that concatenated numbering (our convention; the census has no
  global numbering) the first witness is **1935**. The graph itself (the same graph6 string as in v1.0; first row of `witnesses.tsv`)
  and every result about it are unchanged. The other v1.0 indices, 2659 and 4091, were already census
  indices. v1.1 uses census indices throughout and gives the (file, line) pair beside each
  (`code/census_index.py` recomputes both from the census files).
- **Five more witnesses:** census 4355, 21479, 21933, 23293 and 24010. All eight witnesses were checked by both
  exhaustive programs (methods A and B; `results-ehx.txt`, `results-independent.txt`). The eight form four
  complementary pairs: 1935/23293, 2659/24010, 4091/21479, 4355/21933.
- **`witnesses.tsv`:** all eight graph6 strings with index, file and line, degree, edges, |Aut| and complement.
- **`verify_witnesses.py`** now covers all eight graphs. Besides order, regularity, connectivity and
  vertex-transitivity, it computes the full automorphism group, checks that there is no fixed-point-free involution
  (non-Cayley), checks the complement pairs, diameter 2, a Hamiltonian path and the generators p, q of census 1935, and
  exits non-zero on failure.
- **`code/sanity-splits.txt`:** explicit valid splits for the eleven sanity-check graphs that needed an exact test.
- **Lean 4 certificate** for census 2659 (`lean/`): a kernel-checked proof of the negation of the conjecture as
  stated in Left to Solve PR #337 (head `e99f9f1`, open as of 27 November 2026), using only the axioms propext,
  Classical.choice and Quot.sound. The statement file itself is not redistributed: `lean/fetch_statement.sh`
  downloads it at that commit and checks its sha256.
- **Wording:** "by symmetry between A and B" (not vertex-transitivity) for 0 ∈ A; the sanity check is stated for
  connected graphs and its scope is given; the conjecture is credited to the note's byline (Luc Gillibert, GPT 6
  Astra).
- Citation metadata: version 1.1.0.

## v1.0.0 (27 November 2026)

- Three counterexamples on 28 vertices (listed as census "462", 2659 and 4091), checked by two independent exhaustive
  searches, with vertex-transitivity confirmed independently.
