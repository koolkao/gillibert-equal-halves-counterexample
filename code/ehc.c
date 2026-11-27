// Equal Halves exhaustive check, method C (Lane D, 27 Nov 2026). Written from scratch; shares no code with ehx.c /
// ehx2.c (no nauty, no shared invariants): own graph6 parser, recursive subset enumeration, connectivity by
// fixpoint flooding, filter = equal induced degree histograms (the filter of method B, eh_indep.py), exact isomorphism
// by backtracking search with degree classes and adjacency-consistency checks.
// Input: "idx g6" lines (connected VT graph, even n <= 62). WLOG 0 in A, |A| = n/2 (Aut transitive, A/B swap).
// Output: "NOSPLIT idx bothconnected=.. degcand=.. iso=0" or "SPLIT idx maskA" (first found; continues counting).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long W;
static int N, H; static W G[64]; static W FULL;
static int readg6(const char *s){
  int nn = (unsigned char)s[0] - 63; if (nn < 1 || nn > 62) return 0; N = nn;
  for (int i = 0; i < N; i++) G[i] = 0;
  int k = 0; const char *c = s + 1; int cur = 0, left = 0;
  for (int j = 1; j < N; j++) for (int i = 0; i < j; i++) {
    if (left == 0) { if (!*c) return 0; cur = (unsigned char)(*c++) - 63; left = 6; }
    left--; if (cur & (1 << left)) { G[i] |= (W)1 << j; G[j] |= (W)1 << i; } k++;
  }
  return 1;
}
static int flood(W S){ // is G[S] connected (S nonempty)?
  W r = S & (~S + 1);
  for (;;) { W nr = r; W x = r; while (x) { int v = __builtin_ctzll(x); x &= x - 1; nr |= G[v] & S; } if (nr == r) break; r = nr; }
  return r == S;
}
// ---- exact isomorphism G[A] -> G[B] by backtracking
static int va[64], vb[64], na, nb2, da[64], db[64], mapab[64], usedb[64]; static W adjA[64], adjB[64]; // local indexing
static int order_[64];
static int bt(int k){
  if (k == na) return 1;
  int x = order_[k];
  for (int y = 0; y < nb2; y++) {
    if (usedb[y] || db[y] != da[x]) continue;
    int ok = 1;
    for (int j = 0; j < k && ok; j++) { int x2 = order_[j]; int y2 = mapab[x2];
      int ea = (adjA[x] >> x2) & 1, eb = (adjB[y] >> y2) & 1; if (ea != eb) ok = 0; }
    if (!ok) continue;
    mapab[x] = y; usedb[y] = 1; if (bt(k + 1)) return 1; usedb[y] = 0;
  }
  return 0;
}
static int iso(W A, W B){
  na = 0; nb2 = 0; for (int v = 0; v < N; v++) { if ((A >> v) & 1) va[na++] = v; else if ((B >> v) & 1) vb[nb2++] = v; }
  for (int i = 0; i < na; i++) { adjA[i] = 0; for (int j = 0; j < na; j++) if ((G[va[i]] >> va[j]) & 1) adjA[i] |= (W)1 << j; da[i] = __builtin_popcountll(adjA[i]); }
  for (int i = 0; i < nb2; i++) { adjB[i] = 0; for (int j = 0; j < nb2; j++) if ((G[vb[i]] >> vb[j]) & 1) adjB[i] |= (W)1 << j; db[i] = __builtin_popcountll(adjB[i]); usedb[i] = 0; }
  // order: BFS-like, each next vertex maximizing adjacency to already ordered ones (connected-first)
  int in[64] = {0}; order_[0] = 0; in[0] = 1;
  for (int k = 1; k < na; k++) { int best = -1, bs = -1;
    for (int x = 0; x < na; x++) if (!in[x]) { int s = 0; for (int j = 0; j < k; j++) s += (adjA[x] >> order_[j]) & 1; s = s * 64 + da[x]; if (s > bs) { bs = s; best = x; } }
    order_[k] = best; in[best] = 1; }
  return bt(0);
}
static long nboth, ncand, niso; static W firstsplit;
static void leaf(W A){
  W B = FULL & ~A;
  if (!flood(A) || !flood(B)) return;
  nboth++;
  int ha[64] = {0}, hb[64] = {0};
  for (int v = 0; v < N; v++) { if ((A >> v) & 1) ha[__builtin_popcountll(G[v] & A)]++; else hb[__builtin_popcountll(G[v] & B)]++; }
  if (memcmp(ha, hb, sizeof ha)) return;
  ncand++;
  if (iso(A, B)) { if (!niso) firstsplit = A; niso++; }
}
static void rec(int v, int need, W A){
  if (need == 0) { leaf(A); return; }
  if (N - v < need) return;
  rec(v + 1, need - 1, A | ((W)1 << v));
  rec(v + 1, need, A);
}
int main(void){
  static char line[1 << 16], idx[256], s[1 << 16];
  while (fgets(line, sizeof line, stdin)) {
    if (sscanf(line, "%255s %65535s", idx, s) != 2) continue;
    if (!readg6(s) || N % 2) { printf("BAD %s\n", idx); continue; }
    H = N / 2; FULL = (N == 64) ? ~(W)0 : (((W)1 << N) - 1); nboth = ncand = niso = 0;
    rec(1, H - 1, 1);
    if (niso) printf("SPLIT %s %llx bothconnected=%ld degcand=%ld iso=%ld\n", idx, firstsplit, nboth, ncand, niso);
    else printf("NOSPLIT %s bothconnected=%ld degcand=%ld iso=0\n", idx, nboth, ncand);
    fflush(stdout);
  }
}
