"""Build witnesses30.tsv: the 30-vertex Equal Halves counterexamples confirmed by two independent exhaustive programs.

Inputs (Lane D working files, not part of the release): method A2 outputs (ehx2, C + nauty), method C outputs (ehc,
C without nauty), method B results (eh_indep.py, Python + networkx), and the census directory with
alltrans30_k=00.gz ... alltrans30_k=29.gz (doi:10.5281/zenodo.4010122).
A graph is listed iff A2 and C both say NOSPLIT and report the same number of splits with both halves connected.
Usage: python3 build_witnesses.py CENSUS_DIR A2_OUT_GLOB C_OUT_GLOB B_RES_GLOB [N=30] > witnesses<N>.tsv
(N = 36 for the 36-vertex witnesses; the census files are then alltrans36_k=00.gz ... alltrans36_k=35.gz)."""
import glob, gzip, os, sys
import networkx as nx
import pynauty
cdir, a2g, cg, bg = sys.argv[1:5]
NV = int(sys.argv[5]) if len(sys.argv) > 5 else 30
TOTAL = {30: 46308, 36: 1963202}[NV]
def parse(globpat):
    out = {}
    for fn in sorted(glob.glob(globpat)):
        for line in open(fn):
            p = line.split()
            if len(p) < 2 or p[0] not in ("NOSPLIT", "SPLIT"): continue
            kv = dict(x.split("=", 1) for x in p[2:] if "=" in x and x.split("=", 1)[0].isidentifier())
            if p[0] == "NOSPLIT" and p[-1] != p[2] and "=" not in p[-1]: kv["g6"] = p[-1]  # A2 prints the graph6
            if int(p[1]) in out: sys.exit(f"duplicate result for {p[1]} in {globpat}")
            out[int(p[1])] = (p[0], kv)
    return out
A2, C = parse(a2g), parse(cg)
B = {}
for fn in sorted(glob.glob(bg)):
    for line in open(fn):
        p = line.split()
        if len(p) > 3 and p[0].isdigit():
            kv = dict(x.split("=") for x in p if "=" in x and not x.startswith("]"))
            B[int(p[0])] = kv
# census coordinates
pos, g6 = {}, {}
g = 0
for k in range(NV):
    with gzip.open(os.path.join(cdir, f"alltrans{NV}_k={k:02d}.gz"), "rt") as f:
        for ln, s in enumerate(f, 1):
            g += 1
            pos[g] = (f"alltrans{NV}_k={k:02d}.gz", ln); g6[g] = s.rstrip("\r\n")
assert g == TOTAL, g
canon = {}
def cert(G):
    return pynauty.certificate(pynauty.Graph(G.number_of_nodes(), adjacency_dict={v: list(G[v]) for v in G}))
both = sorted(i for i in A2 if A2[i][0] == "NOSPLIT" and i in C and C[i][0] == "NOSPLIT"
              and A2[i][1]["bothconnected"] == C[i][1]["bothconnected"])
certs = {}
for i in both:
    certs[cert(nx.from_graph6_bytes(g6[i].encode()))] = i
print("census_index\tfile\tline\tdegree\tedges\taut_order\tcomplement_of\tbothconnected\tA2_candidates\tC_degseq_candidates\tB_degseq_candidates\tgraph6")
for i in both:
    G = nx.from_graph6_bytes(g6[i].encode())
    d = G.degree(0); m = G.number_of_edges()
    gens, grpsize1, grpsize2, orbits, numorb = pynauty.autgrp(pynauty.Graph(NV, adjacency_dict={v: list(G[v]) for v in G}))
    aut = round(grpsize1 * 10 ** grpsize2)
    comp = certs.get(cert(nx.complement(G)), "")
    print(f"{i}\t{pos[i][0]}\t{pos[i][1]}\t{d}\t{m}\t{aut}\t{comp}\t{A2[i][1]['bothconnected']}\t{A2[i][1].get('candidates','')}\t"
          f"{C[i][1]['degcand']}\t{B.get(i, {}).get('degseq_candidates', '')}\t{g6[i]}")
mism = [i for i in A2 if i in C and (A2[i][0] != C[i][0] or (A2[i][0] == "NOSPLIT" and A2[i][1]["bothconnected"] != C[i][1]["bothconnected"]))]
missing = sorted(set(A2) ^ set(C))
bad = [i for i in both if C[i][1].get("iso") != "0" or ("g6" in A2[i][1] and A2[i][1]["g6"] != g6[i])
       or ("subsets" in A2[i][1] and int(A2[i][1]["subsets"]) != __import__("math").comb(NV - 1, NV // 2 - 1))]
print(f"# A2 results {len(A2)}, C results {len(C)}, confirmed by both {len(both)}, disagreements {mism}, "
      f"missing {missing}, inconsistent {bad}", file=sys.stderr)
if mism or missing or bad: sys.exit(1)
