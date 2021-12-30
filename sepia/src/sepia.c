/* sepia.c - dark charges: Hodge classes on Fermat varieties X_m^n : x_0^m + ... + x_{n+1}^m = 0 (n even)
 *
 * The primitive middle cohomology of X_m^n splits into lines V(a), one for each character
 * a = (a_0..a_{n+1}), every a_i in 1..m-1, sum a_i = 0 mod m. V(a) has Hodge type (n+1-|a|, |a|-1)
 * with |a| = (sum a_i)/m. The lines spanned by rational Hodge classes are those whose whole Galois
 * orbit {t*a : t a unit mod m} has |t*a| = n/2 + 1 (Shioda 1979, Ran 1980). sepia counts them and
 * sorts each by the cheapest classical construction that carries it:
 *   linear  pairs {x, m-x} only: classes of linear subspaces (Shioda, Ran)
 *   dec     splits into two smaller Hodge characters, each carried (Shioda's inductive structure)
 *   p2      splits into two odd parts with sums s, -s that complete to carried Hodge characters (Shioda)
 *   zsplit  n = 4: splits into two zero-sum triples, a divisor on a product of Fermat curves
 *   std     {x, x+d, ..., x+(p-1)d, m-px} for an odd prime p | m, d = m/p: Aoki's standard cycles
 *   dark    none of these: algebraic only by deeper arguments (Kang, level lifting, ...) or not known
 * Pieces of length 2 and 4 count as carried (points; surfaces by Lefschetz (1,1)), so every class
 * labelled linear, dec, p2, zsplit or std is algebraic by Shioda 1979, Aoki 1987 and Lefschetz.
 *
 * build: cc -O2 -o sepia sepia.c        usage: ./sepia help        output: TSV on stdout
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
static int M, L, Y, NU, U[4096];     /* degree, entries n+2, target |a| = n/2+1, units mod M */
#define NF 8
static int *TAB, TABN;               /* TAB[u*M + v] = U[u]*v mod M, when it fits */
static int *TF[NF], PF[NF][16], NFU; /* rows of TAB for the first units other than 1 and -1: cheap filters */

static void die(const char *s) { fprintf(stderr, "sepia: %s\n", s); exit(2); }
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static void setup(int m, int n) {
  if (m < 2 || m > 2000) die("degree m must be 2..2000");
  if (n < 0 || n % 2 || n > 8) die("dimension n must be even, 0..8");
  M = m; L = n + 2; Y = n / 2 + 1; NU = 0;
  for (int t = 1; t < m; t++) if (gcd(t, m) == 1) U[NU++] = t;
  if ((ll)NU * m > TABN) {
    free(TAB); TABN = NU * m; TAB = malloc(sizeof(int) * (size_t)TABN);
    if (!TAB) die("out of memory");
  }
  for (int u = 0; u < NU; u++) for (int v = 0; v < m; v++) TAB[u * m + v] = (int)((ll)U[u] * v % m);
  NFU = 0;
  for (int u = 1; u < NU && NFU < NF; u++) if (U[u] != m - 1) TF[NFU++] = TAB + u * m;
}
/* Hodge test on k entries: sum of (t*a_i mod m) equals target*m for every unit t */
static int hodge(const int *a, int k, int target) {
  for (int u = 0; u < NU; u++) {
    const int *t = TAB + u * M;
    int s = 0;
    for (int i = 0; i < k; i++) s += t[a[i]];
    if (s != target * M) return 0;
  }
  return 1;
}
static void sort(int *a, int k) {
  for (int i = 1; i < k; i++) { int x = a[i], j = i - 1; while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; j--; } a[j + 1] = x; }
}

/* ---------- classification of one sorted Hodge character of length k ---------- */
enum { LIN, DEC, P2, ZS, STD, DARK, NT };
static const char *TN[NT] = {"linear", "dec", "p2", "zsplit", "std", "dark"};
static int DEPTH, WMASK = -1;        /* witness split of the top-level call */

static int is_linear(const int *a, int k) {          /* sorted multiset made of pairs {x, m-x} */
  for (int i = 0; i < k / 2; i++) if (a[i] + a[k - 1 - i] != M) return 0;
  return 1;
}
static int is_prime(int p) { if (p < 2) return 0; for (int q = 2; q * q <= p; q++) if (p % q == 0) return 0; return 1; }
static int is_standard(const int *a, int k) {       /* Aoki's standard character for the odd prime p = k - 1 */
  int p = k - 1, d, b[16];
  if (p < 3 || !is_prime(p) || M % p) return 0;
  d = M / p;                                        /* {x, x+d, ..., x+(p-1)d, m-px}, x of order > 2 mod d */
  for (int i = 0; i < k; i++) {
    int x = a[i] % d;
    if (!x || d / gcd(x, d) <= 2) continue;
    for (int j = 0; j < p; j++) b[j] = x + j * d;
    b[p] = M - p * x;
    sort(b, k);
    if (!memcmp(a, b, sizeof(int) * (size_t)k)) return 1;
  }
  return 0;
}
static void split(const int *a, int k, int mask, int *b, int *kb, int *c, int *kc) {
  *kb = *kc = 0;
  for (int i = 0; i < k; i++) { if (mask >> i & 1) b[(*kb)++] = a[i]; else c[(*kc)++] = a[i]; }
}
static int classify_k(const int *a, int k);
static int KANG;                     /* 1: count every fourfold piece as carried (Kang 2016) */
static int lit(const int *a, int k) { return k <= 4 || (KANG && k == 6) || classify_k(a, k) != DARK; }
static int found(int mask, int type) { if (DEPTH == 1) WMASK = mask; DEPTH--; return type; }
static int classify_k(const int *a, int k) {
  int b[16], c[16], kb, kc, full = (1 << k) - 1;
  DEPTH++;
  if (is_linear(a, k)) return found(-1, LIN);
  for (int mask = 1; mask < full; mask += 2) {        /* even split, entry 0 always in the first part */
    int pc = __builtin_popcount(mask), s = 0;
    if (pc % 2 || pc < 2 || pc > k - 2) continue;
    split(a, k, mask, b, &kb, c, &kc);
    for (int i = 0; i < kb; i++) s += b[i];
    if (s % M) continue;
    if (hodge(b, kb, kb / 2) && lit(b, kb) && lit(c, kc)) return found(mask, DEC);
  }
  for (int mask = 1; mask < full; mask += 2) {        /* odd split completed by -s and s */
    int pc = __builtin_popcount(mask), s = 0;
    if (pc % 2 == 0 || pc < 3 || pc > k - 3) continue;
    split(a, k, mask, b, &kb, c, &kc);
    for (int i = 0; i < kb; i++) s += b[i];
    s %= M;
    if (!s) continue;
    b[kb++] = M - s; c[kc++] = s; sort(b, kb); sort(c, kc);
    if (hodge(b, kb, kb / 2) && lit(b, kb) && lit(c, kc)) return found(mask, P2);
  }
  if (k == 6) for (int mask = 1; mask < full; mask += 2) {   /* two zero-sum triples */
    int s = 0;
    if (__builtin_popcount(mask) != 3) continue;
    for (int i = 0; i < 6; i++) if (mask >> i & 1) s += a[i];
    if (s % M == 0) return found(mask, ZS);
  }
  if (is_standard(a, k)) return found(-1, STD);
  return found(-1, DARK);
}
static int classify(const int *a) { DEPTH = 0; WMASK = -1; return classify_k(a, L); }

static int canon_is_self(const int *a) {            /* is a the least sorted element of its Galois orbit? */
  int b[16];
  for (int u = 1; u < NU; u++) {
    for (int i = 0; i < L; i++) b[i] = (int)((ll)U[u] * a[i] % M);
    sort(b, L);
    for (int i = 0; i < L; i++) { if (b[i] < a[i]) return 0; if (b[i] > a[i]) break; }
  }
  return 1;
}
static ll perms(const int *a) {                     /* ordered characters behind a sorted multiset */
  static const ll F[] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880, 3628800};
  ll p = F[L];
  for (int i = 0; i < L;) { int j = i; while (j < L && a[j] == a[i]) j++; p /= F[j - i]; i = j; }
  return p;
}
static int is_new(const int *a) {                   /* not pulled back from a Fermat variety of smaller degree */
  int g = M;
  for (int i = 0; i < L; i++) g = gcd(g, a[i]);
  return g == 1;
}
static ll orbit_chars(const int *a) {               /* eigenlines in the Galois orbit of a */
  static int seen[4096][10];
  int ns = 0; ll tot = 0;
  for (int u = 0; u < NU; u++) {
    int b[16], dup = 0;
    for (int i = 0; i < L; i++) b[i] = (int)((ll)U[u] * a[i] % M);
    sort(b, L);
    for (int j = 0; j < ns && !dup; j++) dup = !memcmp(seen[j], b, sizeof(int) * L);
    if (!dup) { memcpy(seen[ns++], b, sizeof(int) * L); tot += perms(b); }
  }
  return tot;
}

/* ---------- census ---------- */
typedef struct { ll chars[NT], orbits[NT], hodge, hodge_orbits, dark_new, deep, uncovered; } Census;
static Census C;
static int A[16], LIST;                             /* LIST: print dark orbit representatives */
static int known_lit(int d, int n);
static int lifted_from(const int *a) {          /* degree this character is pulled back from (m if new) */
  int g = M;
  for (int i = 0; i < L; i++) g = gcd(g, a[i]);
  return M / g;
}
static int deep(const int *a) {               /* dark even when Kang 2016 carries every fourfold piece */
  if (L <= 6) return 0;                         /* surfaces: Lefschetz; fourfolds: Kang itself */
  KANG = 1; int k = classify(a); KANG = 0;
  return k == DARK;
}
static void visit(void) {
  if (!hodge(A, L, Y)) return;
  int k = classify(A), self = canon_is_self(A);
  ll p = perms(A);
  C.chars[k] += p; C.hodge += p;
  if (!self) return;
  C.orbits[k]++; C.hodge_orbits++;
  if (k != DARK) return;
  int nw = is_new(A), dp = deep(A), from = lifted_from(A), un = dp && (nw || !known_lit(from, L - 2));
  if (nw) C.dark_new++;
  if (dp) C.deep++;
  if (un) C.uncovered++;                        /* deep, and not pulled back from a degree where HC is known */
  if (LIST) {
    printf("%d\t%d\t%d", M, L - 2, A[0]);
    for (int i = 1; i < L; i++) printf(",%d", A[i]);
    printf("\t%d\t%d\t%d\t%d\t%lld\n", from, nw, dp, un, orbit_chars(A));
  }
}
static void rec(int i, int lo, int rest) {          /* sorted entries lo..m-1 summing exactly to rest */
  int left = L - i, vmin = rest - (M - 1) * (left - 1), vmax = rest / left;
  if (vmin < lo) vmin = lo;
  if (left == 2) {                                  /* last two entries: v and rest - v */
    int w[NF];
    for (int f = 0; f < NFU; f++) w[f] = Y * M - PF[f][i];
    for (int v = vmin; v <= vmax; v++) {
      int r = rest - v, f = 0;                      /* a few units as cheap filters before the full test */
      while (f < NFU && TF[f][v] + TF[f][r] == w[f]) f++;
      if (f < NFU) continue;
      A[i] = v; A[i + 1] = r; visit();
    }
    return;
  }
  for (int v = vmin; v <= vmax; v++) {
    A[i] = v;
    for (int f = 0; f < NFU; f++) PF[f][i + 1] = PF[f][i] + TF[f][v];
    rec(i + 1, v, rest - v);
  }
}
static void census(int m, int n, int list) {
  setup(m, n); memset(&C, 0, sizeof C); LIST = list;
  for (int f = 0; f < NF; f++) PF[f][0] = 0;
  rec(0, 1, Y * M);
}

/* ---------- where the Hodge conjecture for X_m^n is known (see PAPER.md for the references) ---------- */
static int strip(int m, int p) { while (m % p == 0) m /= p; return m; }
static int prime_power(int m) { int p = 2; while (m % p) p++; return strip(m, p) == 1; }
static int aoki_form(int m) {                       /* Aoki 2000, Thm 0.1: 2^a 3^b 5^c 7^d with c = 0 or d = 0, or 2p^e */
  int r = strip(strip(m, 2), 3);
  if (strip(strip(r, 5), 7) == 1 && (r % 5 || r % 7)) return 1;
  return m % 2 == 0 && m % 4 && prime_power(m / 2);
}
static int known_lit(int d, int n) {               /* a result we cite covers X_d^n (not counting this census) */
  if (n <= 4 || d <= 20 || prime_power(d) || aoki_form(d)) return 1;
  return d < 65 && d != 44 && d != 51 && d != 52;
}
static const char *status(int m, int n, ll dark, ll deep, ll uncovered) {
  if (n <= 2) return "lefschetz";
  if (dark == 0) return "classical";
  if (m <= 20) return "shioda79";
  if (prime_power(m)) return "aoki87";
  if (aoki_form(m)) return "aoki00";
  if (n == 4 || deep == 0) return "kang16";
  if (known_lit(m, n)) return "prior";
  if (uncovered == 0) return "lifted";
  return "uncovered";
}

/* ---------- Hodge numbers of the primitive middle cohomology (128-bit: they outgrow 64 bits) ---------- */
typedef unsigned __int128 u128;
static void put128(u128 x) {                        /* decimal print */
  char b[48]; int i = 47; b[i] = 0;
  do { b[--i] = (char)('0' + (int)(x % 10)); x /= 10; } while (x);
  fputs(b + i, stdout);
}
static void diamond(int m, int n, u128 *h) {        /* h[q] = #{a : |a| = q + 1}, q = 0..n */
  setup(m, n);
  int S = L * (m - 1);
  u128 *d = calloc((size_t)S + 1, sizeof(u128)), *e = calloc((size_t)S + 1, sizeof(u128));
  if (!d || !e) die("out of memory");
  d[0] = 1;
  for (int i = 0; i < L; i++) {                     /* e[s] = d[s-1] + ... + d[s-m+1], as a sliding sum */
    u128 w = 0;
    for (int s = 0; s <= S; s++) { e[s] = w; w += d[s]; if (s - m + 1 >= 0) w -= d[s - m + 1]; }
    u128 *t = d; d = e; e = t;
  }
  for (int q = 0; q <= n; q++) h[q] = (q + 1) * m <= S ? d[(q + 1) * m] : 0;
  free(d); free(e);
}
static u128 prim_dim(int m, int n) {                /* ((m-1)^(n+2) + (-1)^n (m-1)) / m */
  u128 p = 1;
  for (int i = 0; i < n + 2; i++) p *= (u128)(m - 1);
  return n % 2 ? (p - (u128)(m - 1)) / m : (p + (u128)(m - 1)) / m;
}

/* ---------- output ---------- */
#define HEAD "m\tn\tprimitive\thodge\tlinear\tdec\tp2\tzsplit\tstd\tdark\torbits\tlinear_o\tdec_o\tp2_o\tzsplit_o\tstd_o\tdark_o\tdark_new_o\tdeep_o\tuncovered_o\tstatus\n"
static void row(int m, int n) {
  census(m, n, 0);
  printf("%d\t%d\t", m, n); put128(prim_dim(m, n)); printf("\t%lld", C.hodge);
  for (int k = 0; k < NT; k++) printf("\t%lld", C.chars[k]);
  printf("\t%lld", C.hodge_orbits);
  for (int k = 0; k < NT; k++) printf("\t%lld", C.orbits[k]);
  printf("\t%lld\t%lld\t%lld\t%s\n", C.dark_new, C.deep, C.uncovered, status(m, n, C.chars[DARK], C.deep, C.uncovered));
  fflush(stdout);
}
static int arg(int argc, char **argv, int i, int dflt) { return argc > i ? atoi(argv[i]) : dflt; }

/* ---------- selftest: values from the literature and an independent brute force ---------- */
static int OK, BAD;
static void check(const char *name, ll got, ll want) {
  printf("%s\t%s\tgot=%lld\twant=%lld\n", got == want ? "ok" : "FAIL", name, got, want);
  got == want ? OK++ : BAD++;
}
static void check128(const char *name, u128 got, u128 want) {
  printf("%s\t%s\tgot=", got == want ? "ok" : "FAIL", name); put128(got);
  printf("\twant="); put128(want); printf("\n");
  got == want ? OK++ : BAD++;
}
static ll brute(int m, int n) {                     /* every ordered character, no sorting or orbits */
  int a[16], k; ll cnt = 0;
  setup(m, n); k = L;
  for (int i = 0; i < k - 1; i++) a[i] = 1;
  for (;;) {
    int s = 0;
    for (int i = 0; i < k - 1; i++) s += a[i];
    a[k - 1] = (M - s % M) % M;
    if (a[k - 1] && hodge(a, k, Y)) cnt++;
    int i = 0;
    while (i < k - 1 && ++a[i] == M) a[i++] = 1;
    if (i == k - 1) break;
  }
  return cnt;
}
static int selftest(void) {
  u128 h[16]; char nm[96];
  diamond(4, 2, h); check("h11_prim(quartic K3)", (ll)h[1], 19); check("h20(quartic K3)", (ll)h[0], 1);
  diamond(6, 4, h); check("h31(sextic fourfold)", (ll)h[1], 426); check("h22_prim(sextic fourfold)", (ll)h[2], 1751);
  for (int m = 2; m <= 12; m++) for (int n = 2; n <= 4; n += 2) {
    u128 s = 0; diamond(m, n, h); for (int q = 0; q <= n; q++) s += h[q];
    snprintf(nm, sizeof nm, "sum of Hodge numbers = dim H_prim(X_%d^%d)", m, n); check128(nm, s, prim_dim(m, n));
  }
  diamond(1999, 8, h); { u128 s = 0; for (int q = 0; q <= 8; q++) s += h[q]; check128("sum of Hodge numbers = dim H_prim(X_1999^8)", s, prim_dim(1999, 8)); }
  for (int m = 3; m <= 9; m++) for (int n = 2; n <= 4; n += 2) {
    census(m, n, 0); ll c = C.hodge;
    snprintf(nm, sizeof nm, "census = brute force on X_%d^%d", m, n); check(nm, c, brute(m, n));
  }
  /* Picard numbers of Fermat surfaces: rho = 1 + #Hodge characters (Shioda 1981, Aoki-Shioda) */
  static const int rho[][2] = {{2, 2}, {3, 7}, {4, 20}, {5, 37}, {6, 86}, {8, 176}};
  for (int i = 0; i < 6; i++) { census(rho[i][0], 2, 0); snprintf(nm, sizeof nm, "rho(X_%d)", rho[i][0]); check(nm, 1 + C.hodge, rho[i][1]); }
  /* totals of the published per-type table */
  static const int mmrv[][2] = {{6, 85}, {8, 175}, {10, 361}, {12, 643}, {14, 805}, {15, 834}, {18, 1657}, {20, 1987}, {21, 1572}, {24, 3079}};
  for (int i = 0; i < 10; i++) { census(mmrv[i][0], 2, 0);   snprintf(nm, sizeof nm, "Hodge characters of X_%d^2 (published table)", mmrv[i][0]); check(nm, C.hodge, mmrv[i][1]); }
  /* lines span rho1 = 3(m-1)(m-2) + 1 + [m even]; they span all of NS iff gcd(m,6) = 1 or m <= 4 (Shioda) */
  for (int m = 2; m <= 60; m++) {
    census(m, 2, 0);
    snprintf(nm, sizeof nm, "lines: rho1(X_%d)", m); check(nm, 1 + C.chars[LIN], 3LL * (m - 1) * (m - 2) + 1 + (m % 2 == 0));
    snprintf(nm, sizeof nm, "lines span NS(X_%d) iff gcd(m,6)=1 or m<=4", m); check(nm, C.hodge == C.chars[LIN], gcd(m, 6) == 1 || m <= 4);
  }
  /* published fourfold orbit census: orbits, decomposable (with linear), quasi-decomposable,
     star-split, Aoki standard, beyond these */
  static const int jum[][7] = {{33, 104, 102, 1, 0, 0, 1}, {39, 140, 137, 1, 2, 0, 0}, {45, 245, 237, 6, 0, 1, 1},
                               {99, 825, 822, 2, 0, 0, 1}, {105, 1286, 1276, 6, 0, 2, 2}};
  for (int i = 0; i < 5; i++) {
    census(jum[i][0], 4, 0);
    snprintf(nm, sizeof nm, "X_%d^4 orbits", jum[i][0]); check(nm, C.hodge_orbits, jum[i][1]);
    snprintf(nm, sizeof nm, "X_%d^4 decomposable orbits", jum[i][0]); check(nm, C.orbits[LIN] + C.orbits[DEC], jum[i][2]);
    snprintf(nm, sizeof nm, "X_%d^4 quasi-decomposable orbits", jum[i][0]); check(nm, C.orbits[P2], jum[i][3]);
    snprintf(nm, sizeof nm, "X_%d^4 star-split orbits", jum[i][0]); check(nm, C.orbits[ZS], jum[i][4]);
    snprintf(nm, sizeof nm, "X_%d^4 Aoki standard orbits", jum[i][0]); check(nm, C.orbits[STD], jum[i][5]);
    snprintf(nm, sizeof nm, "X_%d^4 orbits beyond these", jum[i][0]); check(nm, C.orbits[DARK], jum[i][6]);
  }
  /* sixfold of degree 33: six dark orbits, one of them still dark when Kang 2016 carries the fourfold pieces */
  census(33, 6, 0); check("X_33^6 dark orbits", C.orbits[DARK], 6); check("X_33^6 deep orbits", C.deep, 1);
  /* the m = 33 witness: Hodge, and dark for every classical construction */
  setup(33, 4);
  int w[6] = {1, 4, 16, 22, 25, 31};
  check("m=33 witness 1,4,16,22,25,31 is Hodge", hodge(w, 6, 3), 1);
  check("m=33 witness is dark", classify(w) == DARK, 1);
  printf("selftest\t%d/%d passed\n", OK, OK + BAD);
  return BAD ? 1 : 0;
}

static void help(void) {
  puts("sepia - dark charges: Hodge classes on Fermat varieties X_m^n, x_0^m + ... + x_{n+1}^m = 0\n"
       "\n"
       "usage\n"
       "  sepia diamond M N          Hodge numbers of the primitive middle cohomology (q, p, h_prim, h)\n"
       "  sepia census  M N          one TSV row: rational Hodge classes by the construction that carries them\n"
       "  sepia table   N MMIN MMAX  census rows for a range of degrees\n"
       "  sepia dark    N MMIN [MMAX] dark Galois orbits: m, n, character, from (degree it is pulled back from),\n"
       "                             new, deep (still dark when Kang 2016 carries every fourfold piece),\n"
       "                             uncovered (deep and not pulled back from a covered degree), eigenlines\n"
       "  sepia check   M a0,a1,...  is this character Hodge, which construction carries it, and the |t*a| table\n"
       "  sepia selftest             checks against the literature and a brute force; exit 0 if all pass\n"
       "\n"
       "N is the dimension: even, 2 to 8 (default 4). Counts are eigenlines (ordered characters); *_o columns\n"
       "count Galois orbits. Types: linear (linear subspaces), dec (join of two carried smaller characters),\n"
       "p2 (odd split completed by -s, s), zsplit (N=4: two zero-sum triples), std (Aoki standard\n"
       "character for an odd prime p = N+1 dividing m), dark (none of these).\n"
       "deep_o: dark orbits that stay dark when every fourfold piece counts as carried (Kang 2016); N >= 6 only.\n"
       "uncovered_o: deep orbits that are new, or pulled back from a degree no cited result covers.\n"
       "status: where the Hodge conjecture for X_m^N is known: lefschetz, classical (no dark classes),\n"
       "shioda79, aoki87, aoki00, kang16, prior, lifted (the rest is pulled back from\n"
       "covered degrees), uncovered (none of these). The Picard number of the Fermat\n"
       "surface is 1 + hodge for N = 2.");
}
int main(int argc, char **argv) {
  const char *cmd = argc > 1 ? argv[1] : "help";
  if (!strcmp(cmd, "selftest")) return selftest();
  if (!strcmp(cmd, "diamond")) {
    int m = arg(argc, argv, 2, 0), n = arg(argc, argv, 3, 4); u128 h[16];
    if (m < 2) die("usage: sepia diamond M N");
    diamond(m, n, h);
    printf("q\tp\th_prim\th\n");
    for (int q = 0; q <= n; q++) { printf("%d\t%d\t", q, n - q); put128(h[q]); putchar('\t'); put128(h[q] + (2 * q == n)); putchar('\n'); }
    return 0;
  }
  if (!strcmp(cmd, "census")) {
    int m = arg(argc, argv, 2, 0), n = arg(argc, argv, 3, 4);
    if (m < 2 || n < 2) die("usage: sepia census M N  (N even, 2..8)");
    printf(HEAD); row(m, n); return 0;
  }
  if (!strcmp(cmd, "table")) {
    int n = arg(argc, argv, 2, 4), a = arg(argc, argv, 3, 2), b = arg(argc, argv, 4, 30);
    if (n < 2 || a < 2 || b < a) die("usage: sepia table N MMIN MMAX");
    printf(HEAD); for (int m = a; m <= b; m++) row(m, n); return 0;
  }
  if (!strcmp(cmd, "dark")) {
    int n = arg(argc, argv, 2, 4), a = arg(argc, argv, 3, 0), b = arg(argc, argv, 4, a);
    if (n < 2 || a < 2 || b < a) die("usage: sepia dark N MMIN [MMAX]");
    printf("m\tn\tcharacter\tfrom\tnew\tdeep\tuncovered\teigenlines\n");
    for (int m = a; m <= b; m++) { census(m, n, 1); fflush(stdout); }
    return 0;
  }
  if (!strcmp(cmd, "check")) {
    if (argc < 4) die("usage: sepia check M a0,a1,...");
    int m = atoi(argv[2]), a[16], k = 0;
    char *p = argv[3];
    while (*p && k < 10) { a[k++] = (int)strtol(p, &p, 10); if (*p == ',') p++; else break; }
    if (*p) die("entries must be integers separated by commas, at most 10 of them");
    if (k < 4 || k % 2) die("give an even number of entries, 4 to 10 (n = entries - 2)");
    setup(m, k - 2);
    int s = 0;
    for (int i = 0; i < k; i++) { a[i] = ((a[i] % m) + m) % m; if (!a[i]) die("entries must be nonzero mod m"); s += a[i]; }
    sort(a, k);
    if (s % m) die("entries must sum to 0 mod m");
    int hg = hodge(a, k, Y), ty = hg ? classify(a) : -1;
    printf("m\t%d\nn\t%d\ncharacter\t", m, k - 2);
    for (int i = 0; i < k; i++) printf(i ? ",%d" : "%d", a[i]);
    printf("\nhodge\t%s\ntype\t%s\n", hg ? "yes" : "no", hg ? TN[ty] : "-");
    if (hg && WMASK >= 0) {
      printf("split\t");
      for (int i = 0, f = 1; i < k; i++) if (WMASK >> i & 1) { printf(f ? "%d" : ",%d", a[i]); f = 0; }
      printf(" | ");
      for (int i = 0, f = 1; i < k; i++) if (!(WMASK >> i & 1)) { printf(f ? "%d" : ",%d", a[i]); f = 0; }
      printf("\n");
    }
    if (hg) printf("new\t%d\n", is_new(a));
    printf("t\tt*a\t|t*a|\n");
    for (int u = 0; u < NU; u++) {
      int sum = 0, b[16];
      for (int i = 0; i < k; i++) { b[i] = (int)((ll)U[u] * a[i] % m); sum += b[i]; }
      sort(b, k);
      printf("%d\t", U[u]);
      for (int i = 0; i < k; i++) printf(i ? ",%d" : "%d", b[i]);
      printf("\t%d\n", sum / m);
    }
    return hg ? 0 : 1;
  }
  if (!strcmp(cmd, "help") || !strcmp(cmd, "-h") || !strcmp(cmd, "--help")) { help(); return 0; }
  fprintf(stderr, "sepia: unknown command '%s'; try: sepia help\n", cmd);
  return 2;
}
