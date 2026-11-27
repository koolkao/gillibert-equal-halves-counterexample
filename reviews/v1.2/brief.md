PRE-PUBLICATION REFEREE REVIEW of version 1.2 (draft) of the repository github.com/koolkao/gillibert-equal-halves-counterexample
(you are one of two independent referees; you will not see the other report). The draft is the folder you were given
(read-only). `git diff` against the v1.1 commit shows the changes; new files are untracked.

v1.1 (published) gave eight counterexamples on 28 vertices to Gillibert's Equal Halves conjecture (every finite connected
vertex-transitive graph of even order has a partition V = A ⊔ B, A, B nonempty, with G[A], G[B] connected and isomorphic
induced subgraphs) and a Lean certificate, since merged on Left to Solve (PR #5576). v1.2 adds:
 (a) 316 counterexamples on 30 vertices (witnesses30.tsv) and 4 on 36 vertices (witnesses36.tsv), each confirmed by two
     exhaustive programs: method A2 code/ehx2.c (C + nauty) and the NEW method C code/ehc.c (plain C, own isomorphism
     test); raw outputs results-n30-*.txt, results-n36-*.txt; table builder code/build_witnesses.py; property checker
     verify_witnesses_n30_n36.py;
 (b) other-conjectures/: computational checks (no counterexample) of Gillibert's Geodesic Deletion and Fair Traversal
     conjectures (RESULTS.md, code/, data/). Placeholders CVTFT, CVTGD, ORBBIG, REVIEWV12 mark numbers still being computed.

Please review as a skeptical referee:
1. Correctness of code/ehc.c as an exhaustive search: does it enumerate every A with 0 ∈ A and |A| = n/2 exactly once; is
   the connectivity test right; is the degree-histogram filter a valid necessary condition; is the backtracking
   isomorphism test sound and complete (could it miss an isomorphism, or accept a non-isomorphism)? Is it really
   independent of ehx2.c? Is the WLOG 0 ∈ A justified?
2. The claim "the two programs agree exactly on the number of splits with both halves connected" — check against
   results-n30-A2.txt / results-n30-C.txt / results-n36-*.txt and witnesses30/36.tsv (spot-check rows, counts 316, 158 pairs,
   degrees, census index/file/line convention, the SPLIT control 44212).
3. verify_witnesses_n30_n36.py: does it check what README says (VT, |Aut|, element orders, no FPF involution, complement
   pairs)? Is the non-Cayley argument right? Are the A5 / PSL(2,8) element-order claims worded correctly (we did not
   machine-check the isomorphism type)?
4. other-conjectures/: are the reductions right (GD: geodesics from vertex 0 suffice by vertex-transitivity; FT: averaging over
   Aut gives the convex-hull criterion; LP re-verification)? Is the soundness argument of code/geopeel2.c (interval
   peeling, SAFE rules incl. the "unique common neighbour" rule) correct? Any overclaim in RESULTS.md?
5. Every factual claim in README/CHANGELOG/CITATION.cff/.zenodo.json vs data and code; wording; credits/licences
   (Holt–Royle CC BY 4.0, Potočnik–Spiga–Verret census CC BY 4.0); anything that would embarrass the author.
For each finding: severity (blocker / should-fix / nit), file and section, problem, concrete fix. End with a verdict:
READY TO PUBLISH, READY AFTER FIXES, or NOT READY.
