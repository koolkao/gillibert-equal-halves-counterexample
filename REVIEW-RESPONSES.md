# v1.1 pre-publication review: responses

Two automated referee reviews of the v1.1 diff and the Lean certificate were run separately on 27 November 2026.
Each ran tool-free from an empty folder, and neither saw the other. Astra 6.2 ran as `codex exec … -s read-only`
and Gemini 4 Neon as `agy --mode plan`. Both had the same brief (`reviews/v1.1/brief.md`). Reports:
`reviews/v1.1/{astra,gemini}.md`.

**Verdicts:** Astra: READY AFTER FIXES. Gemini: READY AFTER FIXES.

Both reviewers walked through the certificate and found **no mathematical gap** in any of these parts:
- the involution τ;
- the WLOG `c 0 = true`, which is handled by recolouring so that it holds whether 0 ∈ A or not;
- same-side distance two, including the common neighbour of the same colour;
- the side counts and |A| = 14;
- coverage of all 512 neighbour patterns;
- the bit-plane transfer;
- vertex-transitivity and connectivity.

Both found that `OMA.disproof` negates PR #337's statement exactly, that PR #337 matches the `.tex`, and that
`lean/Check.lean` is a genuine restatement. Each raised one item that it would call a blocker; both are resolved
below (rows 1 and 2).

| # | Finding (who) | Severity | Response |
|---|---|---|---|
| 1 | The redistribution terms of the copied PR #337 statement file are unclear (Astra: blocker if unresolved; Gemini: should-fix) | blocker / should-fix | **Fixed.** The statement file is no longer in the repository (`lean/.gitignore`). The new `lean/fetch_statement.sh` downloads it from GitHub at commit `e99f9f1` and checks its full sha256. README, CHANGELOG and the license line say that Apache-2.0 covers only this repository's own code and text, that the census strings stay under CC BY 4.0, and that the statement is fetched from its source. Re-built after fetching: `lake build` ok; `Check.lean` prints the three standard axioms. |
| 2 | README cites `reviews/v1.1/` and `REVIEW-RESPONSES.md`, which were not yet committed (Gemini: blocker) | blocker | **Fixed.** Both are committed in this version. |
| 3 | "Every even-order VT graph on ≤ 26 vertices" is false without "connected"; "the other hard 28-vertex cases" is undefined (both) | should-fix | **Fixed.** The claim now reads: on 10 to 26 vertices, every connected even-order VT graph in the census. Graphs with a fixed-point-free involution are covered by Gillibert's lemma, and for the 138 others (2, 4 and 132 graphs) an explicit split was found. Ten 28-vertex graphs that the invariant filter left undecided are named. `code/sanity-splits.txt` holds the 11 explicit splits that needed the exact test; we re-checked them all with networkx (connected, isomorphic halves). |
| 4 | PSL(2,8), the AGL(1,8) orbital description and the Hamiltonian paths are not checked by the scripts (both) | should-fix | **Fixed.** PSL(2,8) is now hedged: "\|Aut\| = 504, the order of PSL(2,8); the isomorphism type was not machine-checked". The AGL(1,8) sentence was removed. `verify_witnesses.py` now checks that p and q are automorphisms of 1935 generating a transitive group, and finds and verifies a Hamiltonian path for each of the eight graphs (all pass). |
| 5 | "Census index" reads as an official Holt–Royle ID; the banner should describe v1.0 as mixing two conventions; `.zenodo.json` lacks the definition and does not pin PR #337 (both) | should-fix | **Fixed.** The banner now says that v1.0 mixed two numberings. "The witnesses" says the census has no global numbering and that "census index" is our convention. The table header says "Census index (ours)". `.zenodo.json` defines the convention and pins the PR at commit `e99f9f1`, open as of 27 Nov 2026. The module header of `GillibertDisproof.lean` ("number 2659 of the Holt–Royle census … line 1186") is unchanged, to keep the checked file byte-identical; with the file and line given there, it is unambiguous. |
| 6 | `census_index.py` and `verify_witnesses.py` can exit 0 on failure; the diameter is not asserted; the count of witnesses is not checked (both) | should-fix | **Fixed.** Both scripts require 8 distinct witnesses, assert every check (including `diameter=2`, plus exactly one census hit per witness at the expected coordinates and 25,850 graphs in total), use `rstrip("\r\n")`, and exit 1 on any failure. Both were re-run: `ALL OK`, and `ALL CHECKS PASSED`. |
| 7 | "Right translation" is wrong for the source's convention of edges {h, hs} (both) | should-fix | **Fixed** to "left multiplication, with the source's convention", in both the README and `verify_witnesses.py`. |
| 8 | When were methods A and B run for 4355 and 23293? (Astra) | should-fix | **Fixed.** README §"How it was checked", item 5, gives the run history. Method A ran on all eight before v1.0. Method B ran for 1935, 2659 and 4091 for v1.0, for 4355 and 23293 just after the v1.0 release, and for 21479, 21933 and 24010 on 27 Nov, after a shell-quoting bug was fixed. |
| 9 | The Method B degree-sequence counts that "agree as they must" within complementary pairs are ambiguous, since B filters by connectivity first (Gemini) | should-fix | **Fixed.** We checked `code/eh_indep.py`: it filters by connectivity first. The README now calls the coincidence a consistency check, not a necessity: complementation preserves equality of degree sequences, and the coincidence shows that every such split of the sparser graph has both halves connected. |
| 10 | The build figures (disk, RAM, time) are not measured on a clean clone; Gemini also thought `lean/lake-manifest.json` was missing (both) | should-fix | **Partly fixed, partly answered.** `lean/lake-manifest.json` is committed. It was left out of the review bundle only because of its size, and it is the Left to Solve CI manifest, renamed, with public URLs only. The figures are now stated as measured in our environment (7.5 GB of packages, about 50 s and close to 10 GB of memory to compile the certificate), and the README says our runs reused a compiled Mathlib. **Not done:** a clean-clone `lake exe cache get`, which would download a new Mathlib and is barred here by the disk rule. Orchestrator: decide whether to run one before tagging. |
| 11 | WLOG 0 ∈ A is by A/B symmetry, not vertex-transitivity (both) | should-fix / nit | **Fixed** (README). |
| 12 | Nested CFF reference type should be `data` (Astra) | should-fix | **Fixed.** |
| 13 | "Posted 17 Nov" should be "dated"; credit the note's byline (Luc Gillibert, GPT 6 Astra); scope the priority claim (Astra) | nit | **Fixed** (README, `.zenodo.json`). The priority claim now reads "Before v1.0 … we found no counterexample in the source repository or the discussion of PR #337". |
| 14 | Statement comment "Even order excludes the empty graph" attributes this to the wrong hypothesis (Astra) | nit | **Answered.** The comment is in Gillibert's upstream file, which we no longer redistribute and do not edit. It does not affect the formal statement; the orchestrator may mention it to Gillibert. |
| 15 | Truncated sha256 (Gemini) | nit | **Fixed.** The README gives the full digest and commit, and `fetch_statement.sh` checks it. |
| 16 | Prune the unused-`simp`-argument warnings in the certificate (Gemini) | nit | **Not done.** Pruning would change the file that was accepted by the exact Left to Solve check. The warnings are linter-only and listed in the build instructions. |
| 17 | Test modes and connectivity wording in "How the proof works" (Gemini) | nit | **Fixed.** The README now says 9 parity tests and 6 mod-4 side-count tests, and that connectivity follows because every vertex is within distance 2 of vertex 0. |

## Independent verification by the packaging agent (27 Nov 2026)

- **Pinned check re-run.** The exact Left to Solve check was re-run (`tools/pinned_check.sh`, Lean v4.33.1 / Mathlib
  0df444a) on `prepared/gillibert-equal-halves.disproof.lean`. It used a fresh scratch clone of upstream main
  `d0bbdfa` with `gh pr diff 337` applied. Verdict: **accepted**, `'OMA.disproof' depends on axioms: [propext,
  Classical.choice, Quot.sound]`, lint ok (polarity disproof). `lean/GillibertDisproof.lean` is byte-identical to
  that file.
- **Statement.** PR #337's statement at head `e99f9f1`, the applied diff, and the fetched raw file are
  byte-identical.
- **Adjacency.** The certificate's adjacency table `nbL` equals the networkx decoding of the census 2659 graph6 string
  under the same labels.
- **Census positions.** All 8 (index, file, line) triples were recomputed from the 28 census files (25,850 graphs).
