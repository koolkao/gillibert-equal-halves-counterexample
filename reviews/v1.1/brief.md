PRE-PUBLICATION REFEREE REVIEW of version 1.1 of a public GitHub repository + Zenodo record (you are one of two independent
referees; you will not see the other report).

The repository github.com/koolkao/gillibert-equal-halves-counterexample v1.0 (published 27 Nov 2026) gave three
counterexamples to Gillibert's Equal Halves conjecture (every finite connected vertex-transitive graph of even order has
a partition V = A ⊔ B, A, B nonempty, with G[A], G[B] connected and isomorphic). v1.1 (embedded below as the git diff
plus the full new README, CHANGELOG and Lean certificate) (a) corrects an index: v1.0 listed a witness as census "462",
which is the line number inside alltrans28_k=09.gz; its index in the concatenated convention is 1935; (b) adds five more
witnesses (eight in all, four complementary pairs), each checked by two independent exhaustive programs; (c) adds a
Lean 4 / Mathlib certificate (lean/GillibertDisproof.lean, split in two parts only for embedding) proving
OMA.disproof : ¬ (type_of% @OMA.S_gillibert_equal_halves.main) for the statement of Left to Solve PR #337 (embedded,
byte-identical), using census graph 2659; (d) bumps the citation metadata to 1.1.0. The conjecture source (Gillibert's
.tex) and a log of the checks we ran (VERIFICATION.txt) are embedded too. The search programs code/ehx.c, code/eh_indep.py
are unchanged from v1.0 and were reviewed then.

Please review as a skeptical referee:
1. Faithfulness: does PR #337's Lean statement match the .tex conjecture? Does the certificate's final theorem prove
   exactly the negation of that statement (no weakened hypothesis, no different graph than census 2659, no reliance on
   the sorry'd `main`)? Is lean/Check.lean a genuine restatement?
2. Correctness of the invariant-based argument in the certificate: the involution tau built from φ on A and φ⁻¹ on Aᶜ;
   tau-invariance of same-side degree, triangle count and distance-two count (is "distance two" computed within the side,
   and is it really invariant?); equal counts of each predicate on the two sides; |A| = 14; the WLOG "vertex 0 coloured
   true" (how is 0 ∉ A handled?); the stabiliser reduction to 46 representatives (coverage); the bit-plane transfer
   (IsHom.circuit', natHom); vertex-transitivity and connectivity proofs. Look for any gap where a kernel `decide`
   proves something weaker than what is used.
3. Index correction wording (README banner, table, CHANGELOG, .zenodo.json): is it clear, accurate and prominent? Is
   calling the concatenated position a "census index" justified, or should the wording be hedged (it is our convention
   for the Holt–Royle files)?
4. Every factual claim in README/CHANGELOG/CITATION.cff/.zenodo.json vs the data and code (counts, |Aut|, complement
   pairs, non-Cayley argument, build instructions, RAM/disk, PR status, novelty wording, credits/licensing of the
   reproduced statement file).
5. Anything that would embarrass the author after publication.

For each finding give: severity (blocker / should-fix / nit), file and line or section, the problem, and a concrete fix.
End with an overall verdict: READY TO PUBLISH, READY AFTER FIXES, or NOT READY.
