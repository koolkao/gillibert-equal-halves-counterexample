# Lane D, 27 Nov 2026: vertex-transitive graphs on 48..MAXN vertices as unions of self-paired orbital classes of
# transitive coset actions G/H of (almost) simple groups. Output: adj lines "id n d nbrs..." (+ .g6 when n <= 62).
# Usage: python orbgraphs.py OUTPREFIX [MINN MAXN DMAX]
import sys, random, itertools
from collections import deque
random.seed(1)
def mul(a, b):  # apply a then b
    return tuple(b[i] for i in a)
def closure(gens, cap=200000):
    idt = tuple(range(len(gens[0]))); seen = {idt}; q = deque([idt])
    while q:
        x = q.popleft()
        for s in gens:
            y = mul(x, s)
            if y not in seen:
                seen.add(y); q.append(y)
                if len(seen) > cap: return None
    return seen
def order(g):
    idt = tuple(range(len(g))); k = 1; x = g
    while x != idt: x = mul(x, g); k += 1
    return k
# ---- finite fields GF(p^k) as ints 0..q-1 (poly over GF(p)), small tables
def gf(q):
    for p in [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31]:
        k = 0; r = q
        while r % p == 0: r //= p; k += 1
        if r == 1 and k: break
    if k == 1:
        return q, (lambda a, b: (a + b) % q), (lambda a, b: (a * b) % q)
    irr = {4: [1, 1, 1], 8: [1, 1, 0, 1], 9: [2, 2, 1], 16: [1, 1, 0, 0, 1], 25: [2, 4, 1], 27: [1, 2, 0, 1], 32: [1, 0, 1, 0, 0, 1]}[q]  # monic, low->high
    def tov(a): return [(a // p ** i) % p for i in range(k)]
    def toi(v): return sum(c * p ** i for i, c in enumerate(v))
    def add(a, b): return toi([(x + y) % p for x, y in zip(tov(a), tov(b))])
    def mulf(a, b):
        A, B = tov(a), tov(b); r = [0] * (2 * k)
        for i, x in enumerate(A):
            for j, y in enumerate(B): r[i + j] = (r[i + j] + x * y) % p
        for dgr in range(2 * k - 1, k - 1, -1):
            c = r[dgr]
            if c:
                for i in range(k + 1): r[dgr - k + i] = (r[dgr - k + i] - c * irr[i]) % p
        return toi(r[:k])
    A = [[add(a, b) for b in range(q)] for a in range(q)]; M = [[mulf(a, b) for b in range(q)] for a in range(q)]
    return q, (lambda a, b: A[a][b]), (lambda a, b: M[a][b])
def psl2(q, pgl=False):
    q, add, mu = gf(q); INF = q
    inv = {a: b for a in range(1, q) for b in range(1, q) if mu(a, b) == 1}
    neg = {a: b for a in range(q) for b in range(q) if add(a, b) == 0}
    # primitive element
    for g in range(2, q):
        x = g; s = {1}
        for _ in range(q): s.add(x); x = mu(x, g)
        if len(s) == q - 1: break
    sq = mu(g, g) if not pgl and q % 2 == 1 else g
    def mob(f): return tuple(f(x) for x in range(q + 1))
    t = mob(lambda x: INF if x == INF else add(x, 1))
    s = mob(lambda x: INF if x == INF else mu(x, sq))
    w = mob(lambda x: 0 if x == INF else (INF if x == 0 else neg[inv[x]]))
    return [t, s, w]
def sym(n, alt=False):
    if alt:
        gens = [tuple([1, 2, 0] + list(range(3, n)))]
        if n % 2: gens.append(tuple(list(range(1, n)) + [0]))
        else: gens.append(tuple([0] + list(range(2, n)) + [1]))
        return gens
    return [tuple([1, 0] + list(range(2, n))), tuple(list(range(1, n)) + [0])]
def perm_from_cycles(N, cycles):
    p = list(range(N))
    for c in cycles:
        for i in range(len(c)): p[c[i] - 1] = c[(i + 1) % len(c)] - 1
    return tuple(p)
GROUPS = {
    'PSL2_7': lambda: psl2(7), 'PGL2_7': lambda: psl2(7, True), 'PSL2_8': lambda: psl2(8), 'PSL2_9': lambda: psl2(9),
    'PSL2_11': lambda: psl2(11), 'PGL2_11': lambda: psl2(11, True), 'PSL2_13': lambda: psl2(13), 'PSL2_16': lambda: psl2(16),
    'PSL2_17': lambda: psl2(17), 'PSL2_19': lambda: psl2(19), 'PSL2_25': lambda: psl2(25), 'PSL2_27': lambda: psl2(27),
    'PGL2_9': lambda: psl2(9, True), 'PGL2_8': lambda: psl2(8, True), 'PGL2_13': lambda: psl2(13, True),
    'S5': lambda: sym(5), 'A6': lambda: sym(6, True), 'S6': lambda: sym(6), 'A7': lambda: sym(7, True), 'S7': lambda: sym(7),
    'M11': lambda: [perm_from_cycles(11, [list(range(1, 12))]), perm_from_cycles(11, [[3, 7, 11, 8], [4, 10, 5, 6]])],
    'PSL2_23': lambda: psl2(23), 'A5': lambda: sym(5, True), 'PSL2_29': lambda: psl2(29), 'PSL2_31': lambda: psl2(31), 'PSL2_32': lambda: psl2(32),
}
def subgroups(G, gens, orders, tries=4000):
    els = list(G); out = {}
    def gen_sub(gs):
        return closure(list(gs), cap=max(orders))
    cand = []
    for g in random.sample(els, min(len(els), 3000)): cand.append((g,))
    for _ in range(tries): cand.append((random.choice(els), random.choice(els)))
    seen = set()
    cand.append((tuple(range(len(gens[0]))),))
    for gs in cand:
        H = gen_sub(gs)
        if H is None or len(H) not in orders: continue
        key = frozenset(H)
        if key in seen: continue
        seen.add(key)
        # conjugacy-invariant signature: order + multiset of element orders (+ fixed point counts)
        sig = (len(H), tuple(sorted((order(h), sum(1 for i, x in enumerate(h) if i == x)) for h in H)))
        out.setdefault(sig, []).append(H)
    return out
def coset_action(G, gens, H):
    Hl = list(H)
    def key(x): return min(mul(h, x) for h in Hl)
    idt = tuple(range(len(gens[0]))); reps = {key(idt): 0}; R = [idt]; q = deque([idt]); acts = [dict() for _ in gens]
    while q:
        x = q.popleft(); i = reps[key(x)]
        for k, s in enumerate(gens):
            y = mul(x, s); ky = key(y)
            if ky not in reps: reps[ky] = len(R); R.append(y); q.append(y)
            acts[k][i] = reps[ky]
    n = len(R)
    return n, [tuple(a[i] for i in range(n)) for a in acts]
def orbitals(n, pg):
    par = list(range(n * n))
    def f(x):
        while par[x] != x: par[x] = par[par[x]]; x = par[x]
        return x
    for p in pg:
        for i in range(n):
            for j in range(n):
                a, b = f(i * n + j), f(p[i] * n + p[j])
                if a != b: par[a] = b
    # suborbits: classes of (0,j)
    cls = {}
    for j in range(1, n): cls.setdefault(f(j), []).append(j)
    sub = list(cls.values()); rootof = {f(j): k for k, j in enumerate([s[0] for s in sub])}
    # pairing: (0,j) ~ (j,0)
    sym_classes = []; used = set()
    for k, s in enumerate(sub):
        if k in used: continue
        r = f(s[0] * n + 0); kk = next(t for t, s2 in enumerate(sub) if f(s2[0]) == r)
        used.add(k); used.add(kk)
        sym_classes.append((k,) if kk == k else (k, kk))
    return sub, sym_classes, f
def main():
    pre = sys.argv[1]; MINN = int(sys.argv[2]) if len(sys.argv) > 2 else 48; MAXN = int(sys.argv[3]) if len(sys.argv) > 3 else 100
    DMAX = int(sys.argv[4]) if len(sys.argv) > 4 else 12
    DMIN = int(sys.argv[6]) if len(sys.argv) > 6 else 1
    import pynauty
    fa = open(pre + '.adj', 'w'); fg = open(pre + '.g6', 'w'); fl = open(pre + '.log', 'w'); certs = set(); cnt = 0
    names = sys.argv[5].split(',') if len(sys.argv) > 5 else list(GROUPS)
    for name in names:
        gens = GROUPS[name](); G = closure(gens)
        if G is None: print(name, 'too big', file=fl); continue
        N = len(G); orders = {N // n for n in range(MINN, MAXN + 1) if N % n == 0}
        subs = subgroups(G, gens, orders)
        print(name, '|G|=', N, 'subgroup classes', len(subs), file=fl, flush=True)
        for sig, Hs in subs.items():
            H = Hs[0]; n, pg = coset_action(G, gens, H)
            sub, sc, f = orbitals(n, pg)
            degs = [sum(len(sub[k]) for k in c) for c in sc]
            made = 0
            def combos(i, budget, cur):
                if cur: yield tuple(cur)
                for j in range(i, len(sc)):
                    if degs[j] <= budget:
                        cur.append(j); yield from combos(j + 1, budget - degs[j], cur); cur.pop()
            dmax = DMAX if len(sc) <= 40 else min(DMAX, 3)  # many classes (e.g. regular actions): cubic only
            for S in combos(0, dmax, []):
                    d = sum(degs[i] for i in S)
                    if d < DMIN: continue
                    # adjacency: j adj i iff class of (i,j) in chosen
                    chosen = set(f(sub[k][0]) for i in S for k in sc[i])
                    adj = [[j for j in range(n) if j != i and f(i * n + j) in chosen] for i in range(n)]
                    # connected?
                    seen = {0}; st = [0]
                    while st:
                        v = st.pop()
                        for w in adj[v]:
                            if w not in seen: seen.add(w); st.append(w)
                    if len(seen) < n: continue
                    c = pynauty.certificate(pynauty.Graph(n, adjacency_dict={i: adj[i] for i in range(n)}))
                    if (n, c) in certs: continue
                    certs.add((n, c)); cnt += 1; made += 1
                    gid = f"{name}_n{n}_H{len(H)}_{cnt}"
                    fa.write(f"{gid} {n} {d} " + ' '.join(str(x) for i in range(n) for x in adj[i]) + '\n')
                    if n <= 62:
                        import networkx as nx
                        Gx = nx.Graph(); Gx.add_nodes_from(range(n)); Gx.add_edges_from((i, j) for i in range(n) for j in adj[i] if i < j)
                        fg.write(gid + ' ' + nx.to_graph6_bytes(Gx, header=False).decode().strip() + '\n')
            print(' ', name, 'n', n, '|H|', len(H), 'suborbits', [len(s) for s in sub], 'classes', len(sc), 'new graphs', made, file=fl, flush=True)
            fa.flush(); fg.flush()
main()
