"""Locate the witnesses in the Holt-Royle census of vertex-transitive graphs on 28 vertices.

Usage: python3 code/census_index.py <dir with alltrans28_k=00.gz ... alltrans28_k=27.gz> [witnesses.tsv]
(the files come from alltrans28.tar in doi:10.5281/zenodo.4010122; file k=kk holds the kk-regular graphs).
Prints, for each witness, its index in our convention, the 1-based line number in the concatenation of the files
k=00, k=01, ..., k=27 in that order, and its (file, line) pair, and checks them against witnesses.tsv.
Exits with status 1 unless every witness is found exactly once with matching coordinates and the census has
25,850 graphs."""
import csv, gzip, os, sys
d = sys.argv[1]
tsv = sys.argv[2] if len(sys.argv) > 2 else "witnesses.tsv"
rows = list(csv.DictReader(open(tsv, newline=""), delimiter="\t", quoting=csv.QUOTE_NONE))
want = {r["graph6"]: r for r in rows}
hits = {s: [] for s in want}
g = 0
for k in range(28):
    with gzip.open(os.path.join(d, f"alltrans28_k={k:02d}.gz"), "rt") as f:
        for line_no, s in enumerate(f, 1):
            g += 1
            s = s.rstrip("\r\n")
            if s in hits:
                hits[s].append((g, f"alltrans28_k={k:02d}.gz", line_no))
ok = len(rows) == 8 and len(want) == 8 and g == 25850
for s, r in want.items():
    expect = (int(r["census_index"]), r["file"], int(r["line"]))
    good = hits[s] == [expect]
    ok &= good
    print(f"witness {r['census_index']}: found at {hits[s]}  (matches witnesses.tsv: {good})")
print(f"total graphs in the census for n = 28: {g}")
print("ALL OK" if ok else "MISMATCH")
sys.exit(0 if ok else 1)
