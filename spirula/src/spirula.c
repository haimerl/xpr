/* spirula.c - the prime walk of an elliptic curve E/Q.
 *
 * For a minimal model E: y^2 + a1 xy + a3 y = x^3 + a2 x^2 + a4 x + a6 it
 *   - counts points mod every prime p <= X (a_p = p + 1 - #E(F_p)),
 *   - walks log prod_{p<=x} #E_ns(F_p)/p and fits its slope against log log x
 *     (Birch and Swinnerton-Dyer's 1960s experiment: the slope tends to the rank),
 *   - fits the Mestre-Nagao sum  sum_{p<=x} a_p log p / p  ~  (1/2 - r) log x,
 *   - given the conductor N: checks the functional equation, reads off the root
 *     number, finds the analytic rank r and L^(r)(E,1) (Cremona's G_r series),
 *   - measures Goldfeld's constant: prod N_p/p ~ C (log x)^r with
 *     C = sqrt(2) e^{r gamma} r! / L^(r)(E,1), and the "natural" product (prime
 *     squares cut at sqrt x) whose constant should lose the sqrt(2).
 *
 * build:  cc -O2 -o spirula spirula.c -lm        usage:  ./spirula help
 * One file, no dependencies. Output is TSV, one fact per line.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;
#define GAMMA 0.57721566490153286
#define PI 3.14159265358979324
#define XMIN 1000
#define XMAX 100000000

typedef struct { const char *label, *a[5], *N; int rank; const char *note; } Curve;

static const Curve CURVES[] = {
  {"11a1", {"0", "-1", "1", "-10", "-20"}, "11", 0, "smallest conductor of rank 0"},
  {"37a1", {"0", "0", "1", "-1", "0"}, "37", 1, "smallest conductor of rank 1"},
  {"389a1", {"0", "1", "1", "-2", "0"}, "389", 2, "smallest conductor of rank 2"},
  {"5077a1", {"0", "0", "1", "-7", "6"}, "5077", 3, "smallest conductor of rank 3"},
  {"234446a1", {"1", "-1", "0", "-79", "289"}, "234446", 4, "smallest known conductor of rank 4"},
  {"19047851a1", {"0", "0", "1", "-79", "342"}, "19047851", 5, "smallest known conductor of rank 5"},
  {"5187563742a1", {"1", "1", "0", "-2582", "48720"}, "5187563742", 6, "smallest known conductor of rank 6"},
  {"elkies28", {"1", "-1", "1", "-20067762415575526585033208209338542750930230312178956502",
    "34481611795030556467032985690390720374855944359319180361266008296291939448732243429"},
    NULL, 28, "Elkies 2006; rank 28 under GRH"},
  {"ek29", {"1", "0", "0", "-27006183241630922218434652145297453784768054621836357954737385",
    "55258058551342376475736699591118191821521067032535079608372404779149413277716173425636721497"},
    NULL, 29, "rank 29 under GRH"},
  {"jain31", {"1", "0", "0", "-39404268000900982457292816039978170606307632627450684342785",
    "2997223020358184102418272927836805009460400569254235987488402348399480349577137103225097"},
    NULL, 31, "rank at least 31"},
  {"ekl32", {"1", "0", "0", "-28623928991398919165500467001947502452240040593445344054331428726899413",
    "1636638097022027963025086119463360482368875730889253334875693440181143871885452358966522018914326964558817"},
    NULL, 32, "rank 32 assuming BSD and GRH"},
};
#define NCURVES ((int)(sizeof CURVES / sizeof CURVES[0]))

static int QUIET;
static void die(const char *m) { fprintf(stderr, "spirula: %s\n", m); exit(2); }

static int isint(const char *s) {
  if (*s == '+' || *s == '-') s++;
  if (!*s || strlen(s) > 400) return 0;
  for (; *s; s++) if (*s < '0' || *s > '9') return 0;
  return 1;
}

static ll smod(const char *s, ll p) {               /* decimal string mod p */
  int neg = 0; ll r = 0;
  if (*s == '+' || *s == '-') neg = (*s++ == '-');
  for (; *s; s++) r = (r * 10 + (*s - '0')) % p;
  return neg ? (p - r) % p : r;
}

/* ---------- primes ---------- */
static int *PR, NPR, PRMAX;
static void sieve(int n) {
  if (n <= PRMAX) return;
  char *c = calloc((size_t)n + 1, 1);
  free(PR); PR = malloc(sizeof(int) * ((size_t)n / 2 + 16));
  if (!c || !PR) die("out of memory");
  NPR = 0;
  for (ll i = 2; i <= n; i++) {
    if (c[i]) continue;
    PR[NPR++] = (int)i;
    for (ll j = i * i; j <= n; j += i) c[j] = 1;
  }
  free(c); PRMAX = n;
}
static int idx_le(double x) {                       /* last prime index with p <= x, -1 if none */
  int lo = 0, hi = NPR - 1, k = -1;
  while (lo <= hi) { int m = (lo + hi) / 2; if (PR[m] <= x) { k = m; lo = m + 1; } else hi = m - 1; }
  return k;
}

static int idxX(double x, int nX) { int i = idx_le(x); return i >= nX ? nX - 1 : i; }

/* ---------- a_p ---------- */
/* Completing the square, (2y + a1 x + a3)^2 = 4x^3 + b2 x^2 + 2 b4 x + b6, so for p >= 5
 * a_p = -sum_x chi(4x^3 + ...). The cubic is walked by finite differences (adds only).
 * p = 2, 3 are counted directly. Counting the singular point too gives the right a_p
 * (1, -1, 0) at bad primes of a minimal model. */
static int ap_prime(const char *const a[5], ll p, int *bad, signed char *chi) {
  ll a1 = smod(a[0], p), a2 = smod(a[1], p), a3 = smod(a[2], p), a4 = smod(a[3], p), a6 = smod(a[4], p);
  ll b2 = (a1 * a1 + 4 * a2) % p, b4 = (2 * a4 + a1 * a3) % p, b6 = (a3 * a3 + 4 * a6) % p, b8 = 0, D = 0;
  b8 = (b8 + a1 * a1 % p * a6) % p;
  b8 = (b8 + 4 * a2 % p * a6) % p;
  b8 = (b8 + p - a1 * a3 % p * a4 % p) % p;
  b8 = (b8 + a2 * a3 % p * a3) % p;
  b8 = (b8 + p - a4 * a4 % p) % p;
  D = (D + p - b2 * b2 % p * b8 % p) % p;
  D = (D + p - 8 * (b4 * b4 % p * b4 % p) % p) % p;
  D = (D + p - 27 * (b6 * b6 % p) % p) % p;
  D = (D + 9 * (b2 * b4 % p * b6 % p) % p) % p;
  *bad = (D == 0);
  if (p < 5) {
    ll cnt = 1;
    for (ll x = 0; x < p; x++)
      for (ll y = 0; y < p; y++)
        if ((y * y + a1 * x % p * y + a3 * y) % p == (x * x % p * x + a2 * x % p * x + a4 * x + a6) % p) cnt++;
    return (int)(p + 1 - cnt);
  }
  memset(chi, -1, (size_t)p);
  chi[0] = 0;
  for (ll y = 1; y <= (p - 1) / 2; y++) chi[y * y % p] = 1;
  ll f = b6, d1 = (4 + b2 + 2 * b4) % p, d2 = (24 + 2 * b2) % p, d3 = 24 % p, s = 0;
  for (ll x = 0; x < p; x++) {
    s += chi[f];
    f += d1;  if (f >= p) f -= p;
    d1 += d2; if (d1 >= p) d1 -= p;
    d2 += d3; if (d2 >= p) d2 -= p;
  }
  return (int)(-s);
}

/* ---------- L-series ---------- */
static double GLX[128], GLW[128];
static int GLN;
static void gauss_legendre(void) {                  /* 128-point nodes on [-1,1] */
  int n = 128;
  for (int i = 0; i < n; i++) {
    double z = cos(PI * (i + 0.75) / (n + 0.5)), z1, pp;
    do {
      double p1 = 1, p2 = 0;
      for (int j = 1; j <= n; j++) { double p3 = p2; p2 = p1; p1 = ((2.0 * j - 1) * z * p2 - (j - 1.0) * p3) / j; }
      pp = n * (z * p1 - p2) / (z * z - 1);
      z1 = z; z = z1 - p1 / pp;
    } while (fabs(z - z1) > 1e-15);
    GLX[i] = z; GLW[i] = 2 / ((1 - z * z) * pp * pp);
  }
  GLN = n;
}
/* G_r(x) = 1/(r-1)! int_1^inf e^{-xt} (log t)^{r-1} dt/t = 1/(r-1)! int_0^inf u^{r-1} exp(-x e^u) du */
static double Gr(int r, double x) {
  double U = log(60.0 / x), s = 0;
  if (U <= 0) return 0;
  for (int i = 0; i < GLN; i++) {
    double u = (GLX[i] + 1) * 0.5 * U;
    s += GLW[i] * pow(u, r - 1) * exp(-x * exp(u));
  }
  return s * 0.5 * U / tgamma(r);
}
/* L^(r)(E,1) = 2 r! sum a_n/n G_r(2 pi n / sqrt N), valid when the root number is (-1)^r */
static double Lderiv(const double *an, int M, double N, int r) {
  double s = 0, c = 2 * PI / sqrt(N);
  for (int n = 1; n <= M; n++) {
    if (an[n] == 0) continue;
    s += an[n] / n * (r == 0 ? exp(-c * n) : Gr(r, c * n));
  }
  return 2 * tgamma(r + 1) * s;
}
/* Phi(t) = sum a_n e^{-2 pi n t / sqrt N} satisfies Phi(1/t) = w t^2 Phi(t) */
static double Phi(const double *an, int M, double N, double t) {
  double s = 0, c = 2 * PI * t / sqrt(N);
  for (int n = 1; n <= M; n++) if (an[n] != 0) s += an[n] * exp(-c * n);
  return s;
}
static double *an_table(const int *ap, const char *bad, int M) {
  int *spf = calloc((size_t)M + 1, sizeof(int)), *apv = calloc((size_t)M + 1, sizeof(int));
  char *bv = calloc((size_t)M + 1, 1);
  double *a = calloc((size_t)M + 1, sizeof(double));
  if (!spf || !apv || !bv || !a) die("out of memory");
  for (int i = 0; i < NPR && PR[i] <= M; i++) {
    int p = PR[i];
    apv[p] = ap[i]; bv[p] = bad[i];
    for (int j = p; j <= M; j += p) if (!spf[j]) spf[j] = p;
  }
  a[1] = 1;
  for (int n = 2; n <= M; n++) {
    int p = spf[n], m = n, k = 0;
    while (m % p == 0) { m /= p; k++; }
    if (m > 1) a[n] = a[n / m] * a[m];
    else if (k == 1) a[n] = apv[p];
    else if (bv[p]) a[n] = a[n / p] * apv[p];
    else a[n] = apv[p] * a[n / p] - (double)p * a[n / p / p];
  }
  free(spf); free(apv); free(bv);
  return a;
}

/* ---------- one curve ---------- */
typedef struct {
  int nprimes, nbad, bad[6], arank, haveL;
  double walk_slope, nagao_rank, w, Lr, gratio, nratio;
} Res;

static double slope(const double *x, const double *y, int n) {
  double sx = 0, sy = 0, sxx = 0, sxy = 0;
  for (int i = 0; i < n; i++) { sx += x[i]; sy += y[i]; sxx += x[i] * x[i]; sxy += x[i] * y[i]; }
  return (n * sxy - sx * sy) / (n * sxx - sx * sx);
}

/* Returns 0 on success; on a singular model or a bad conductor prints one line and returns 1. */
static int analyze(const char *const a[5], const char *Nstr, int X, int want_L, FILE *walk_out, Res *R) {
  memset(R, 0, sizeof *R);
  R->arank = -1;
  double N = Nstr ? strtod(Nstr, NULL) : 0;
  int M = 0;
  if (want_L && N >= 11) {
    M = (int)(7.2 * sqrt(N)) + 10;
    if (M > 20000000) M = 0;                         /* conductor too large: skip L-values */
  }
  int Xall = X > M ? X : M;
  sieve(Xall > 1000 ? Xall : 1000);
  int nall = idx_le(Xall) + 1, nX = idx_le(X) + 1;
  int *ap = malloc(sizeof(int) * (size_t)nall);
  char *bad = malloc((size_t)nall);
  signed char *chi = malloc((size_t)PR[nall - 1] + 1);
  if (!ap || !bad || !chi) die("out of memory");
  for (int i = 0; i < nall; i++) { int b; ap[i] = ap_prime(a, PR[i], &b, chi); bad[i] = (char)b; }
  free(chi);
  int sing = 1;
  for (int i = 0; i < nall && PR[i] <= 1000; i++) if (!bad[i]) { sing = 0; break; }
  if (sing) { if (!QUIET) fprintf(stderr, "spirula: singular model (discriminant 0); check the coefficients\n"); free(ap); free(bad); return 1; }

  double *lp = malloc(sizeof(double) * (size_t)nX), *nag = malloc(sizeof(double) * (size_t)nX),
         *s2 = malloc(sizeof(double) * (size_t)nX);
  if (!lp || !nag || !s2) die("out of memory");
  double L = 0, S = 0, T = 0;
  for (int i = 0; i < nX; i++) {
    double p = PR[i], A = ap[i];
    if (bad[i]) { if (R->nbad < 6) R->bad[R->nbad] = PR[i]; R->nbad++; }
    L += log((bad[i] ? p - A : p + 1 - A) / p);      /* #E_ns(F_p)/p = 1 / local factor at s = 1 */
    S += A * log(p) / p;
    if (!bad[i]) T += (A * A / (2 * p) - 1) / p;      /* cos(2 theta_p) / p */
    lp[i] = L; nag[i] = S; s2[i] = T;
  }
  R->nprimes = nX;

  double tmax = log(log((double)X)), xs[4096], ys[4096];
  int n = 0;
  for (double t = 1.8; t <= tmax && n < 4096; t += 0.01, n++) { xs[n] = t; ys[n] = lp[idxX(exp(exp(t)), nX)]; }
  R->walk_slope = slope(xs, ys, n);
  n = 0;
  for (double l = 6; l <= log((double)X) && n < 4096; l += 0.05, n++) { xs[n] = l; ys[n] = nag[idxX(exp(l), nX)]; }
  R->nagao_rank = 0.5 - slope(xs, ys, n);

  if (M) {
    double *an = an_table(ap, bad, M);
    double t0 = 1.1, ph = Phi(an, M, N, t0);
    if (fabs(ph) < 1e-6) { t0 = 1.3; ph = Phi(an, M, N, t0); }
    R->w = Phi(an, M, N, 1 / t0) / (t0 * t0 * ph);
    if (fabs(fabs(R->w) - 1) > 1e-6) {
      if (!QUIET) fprintf(stderr, "spirula: N=%s fails the functional equation (w=%.6f); check the conductor\n", Nstr, R->w);
      free(an); free(ap); free(bad); free(lp); free(nag); free(s2);
      return 1;
    }
    for (int r = R->w > 0 ? 0 : 1; r <= 24; r += 2) {
      double v = Lderiv(an, M, N, r);
      if (fabs(v) > 1e-6) { R->arank = r; R->Lr = v; break; }
    }
    free(an);
    if (R->arank >= 0) {
      double g = 0, h = 0, c = 0, k = tgamma(R->arank + 1) * exp(R->arank * GAMMA);
      for (int i = 0; i < nX; i++) {
        if (PR[i] < X / 100.0) continue;
        double llp = log(log((double)PR[i]));
        int j = idx_le(sqrt((double)PR[i]));
        g += lp[i] - R->arank * llp;
        h += lp[i] + s2[i] - (j >= 0 ? s2[j] : 0) - R->arank * llp;
        c++;
      }
      R->gratio = exp(g / c) * R->Lr / k;
      R->nratio = exp(h / c) * R->Lr / k;
      R->haveL = 1;
    }
  }
  if (walk_out) {
    fprintf(walk_out, "t\tx\tlogP\tnagao\tlogP_natural\n");
    for (double t = 1.0; t <= tmax + 1e-9; t += 0.02) {
      int i = idxX(exp(exp(t)), nX);
      if (i < 0) continue;
      int j = idx_le(sqrt((double)PR[i]));
      fprintf(walk_out, "%.2f\t%d\t%.4f\t%.4f\t%.4f\n", t, PR[i], lp[i], nag[i], lp[i] + s2[i] - (j >= 0 ? s2[j] : 0));
    }
  }
  free(ap); free(bad); free(lp); free(nag); free(s2);
  return 0;
}

/* ---------- command line ---------- */
typedef struct { const char *label, *a[5], *N; int rank; char buf[5][420], lab[64]; } Spec;

/* CURVE is a built-in label or "a1,a2,a3,a4,a6" with integers of any size */
static int parse_curve(const char *s, Spec *c) {
  memset(c, 0, sizeof *c);
  c->rank = -1;
  for (int i = 0; i < NCURVES; i++)
    if (!strcmp(s, CURVES[i].label)) {
      c->label = CURVES[i].label; c->N = CURVES[i].N; c->rank = CURVES[i].rank;
      for (int k = 0; k < 5; k++) c->a[k] = CURVES[i].a[k];
      return 0;
    }
  const char *p = s;
  for (int k = 0; k < 5; k++) {
    const char *e = strchr(p, ',');
    size_t len = e ? (size_t)(e - p) : strlen(p);
    if ((k < 4 && !e) || (k == 4 && e) || len == 0 || len >= sizeof c->buf[k]) return 1;
    memcpy(c->buf[k], p, len);
    c->buf[k][len] = 0;
    if (!isint(c->buf[k])) return 1;
    c->a[k] = c->buf[k];
    p = e ? e + 1 : p + len;
  }
  snprintf(c->lab, sizeof c->lab, "[%.48s]", s);
  c->label = c->lab;
  return 0;
}

static int ARGC; static char **ARGV;
static const char *kv(const char *key) {
  size_t n = strlen(key);
  for (int i = 2; i < ARGC; i++) if (!strncmp(ARGV[i], key, n) && ARGV[i][n] == '=') return ARGV[i] + n + 1;
  return NULL;
}
static const char *positional(int k) {                /* k-th argument without '=' */
  for (int i = 2; i < ARGC; i++) if (!strchr(ARGV[i], '=') && k-- == 0) return ARGV[i];
  return NULL;
}
static int getX(int dflt) {
  const char *s = kv("X");
  double x = s ? atof(s) : dflt;
  if (!(x >= XMIN && x <= XMAX)) die("X must be between 1000 and 100000000");
  return (int)x;
}
static Spec need_curve(void) {
  Spec c;
  const char *s = positional(0);
  if (!s) die("missing CURVE: a built-in label (spirula curves) or a1,a2,a3,a4,a6");
  if (parse_curve(s, &c)) die("bad CURVE: use a built-in label or five integers a1,a2,a3,a4,a6");
  const char *n = kv("N");
  if (n) { if (!isint(n) || n[0] == '-') die("N must be a positive integer"); c.N = n; }
  return c;
}
static void fmt(double v, int ok, const char *f) { if (ok) printf(f, v); else printf("-"); }

static void print_res(const Spec *c, int X, const Res *R) {
  printf("curve\t%s\ncoeffs\t%s,%s,%s,%s,%s\nX\t%d\nprimes\t%d\n", c->label, c->a[0], c->a[1], c->a[2], c->a[3], c->a[4], X, R->nprimes);
  printf("bad_primes_le_X\t");
  for (int k = 0; k < R->nbad && k < 6; k++) printf(k ? ",%d" : "%d", R->bad[k]);
  if (R->nbad > 6) printf(",+%d more", R->nbad - 6);
  printf("%s\nwalk_slope\t%.3f\nnagao_rank\t%.2f\nconductor\t%s\n", R->nbad ? "" : "-", R->walk_slope, R->nagao_rank, c->N ? c->N : "-");
  printf("root_number\t%s\n", R->haveL ? (R->w > 0 ? "+1" : "-1") : "-");
  printf("analytic_rank\t"); fmt(R->arank, R->haveL, "%.0f");
  printf("\nL_r\t"); fmt(R->Lr, R->haveL, "%.12g");
  printf("\ngoldfeld_ratio\t"); fmt(R->gratio, R->haveL, "%.4f");
  printf("\nnatural_ratio\t"); fmt(R->nratio, R->haveL, "%.4f");
  printf("\n");
}

static void row(const char *label, const char *N, int rank, int X, const Res *R) {
  printf("%s\t%s\t", label, N ? N : "-");
  fmt(rank, rank >= 0, "%.0f");
  printf("\t%d\t%.3f\t%.2f\t%s\t", X, R->walk_slope, R->nagao_rank, R->haveL ? (R->w > 0 ? "+1" : "-1") : "-");
  fmt(R->arank, R->haveL, "%.0f"); printf("\t");
  fmt(R->Lr, R->haveL, "%.10g"); printf("\t");
  fmt(R->gratio, R->haveL, "%.4f"); printf("\t");
  fmt(R->nratio, R->haveL, "%.4f"); printf("\n");
}
#define TABLE_HEAD "curve\tN\trank\tX\twalk_slope\tnagao_rank\troot_number\tanalytic_rank\tL_r\tgoldfeld_ratio\tnatural_ratio\n"

/* ---------- sweep: an unbiased sample of semistable curves ---------- */
typedef struct { int c[5], sig[25], r; ll N; double w, L; } Cand;
static ll gcdll(ll a, ll b) { a = a < 0 ? -a : a; b = b < 0 ? -b : b; while (b) { ll t = a % b; a = b; b = t; } return a; }
static int by_N(const void *x, const void *y) { const Cand *a = x, *b = y; return (a->N > b->N) - (a->N < b->N); }

static int cmd_sweep(void) {
  int B = kv("B") ? atoi(kv("B")) : 20, PER = kv("PER") ? atoi(kv("PER")) : 10, X = getX(200000);
  ll NMAX = kv("NMAX") ? atoll(kv("NMAX")) : 30000;
  if (B < 1 || B > 200 || PER < 1 || NMAX < 11 || NMAX > 100000000) die("need 1<=B<=200, PER>=1, 11<=NMAX<=1e8");
  sieve(X > 100000 ? X : 100000);
  int cap = 1024, n = 0;
  Cand *C = malloc(sizeof(Cand) * (size_t)cap);
  signed char chi[128];
  for (int a1 = 0; a1 <= 1; a1++) for (int a2 = -1; a2 <= 1; a2++) for (int a3 = 0; a3 <= 1; a3++)
  for (int a4 = -B; a4 <= B; a4++) for (int a6 = -B; a6 <= B; a6++) {
    ll b2 = a1 * a1 + 4 * a2, b4 = 2 * a4 + a1 * a3, b6 = a3 * a3 + 4 * a6;
    ll b8 = (ll)a1 * a1 * a6 + 4LL * a2 * a6 - (ll)a1 * a3 * a4 + (ll)a2 * a3 * a3 - (ll)a4 * a4;
    ll D = -b2 * b2 * b8 - 8 * b4 * b4 * b4 - 27 * b6 * b6 + 9 * b2 * b4 * b6, c4 = b2 * b2 - 24 * b4;
    if (D == 0 || gcdll(c4, D) != 1) continue;      /* semistable, hence minimal and N = rad(D) */
    ll m = D < 0 ? -D : D, N = 1;
    for (int i = 0; i < NPR && (ll)PR[i] * PR[i] <= m && N <= NMAX; i++)
      if (m % PR[i] == 0) { N *= PR[i]; while (m % PR[i] == 0) m /= PR[i]; }
    if (m > 1) N *= m;
    if (N > NMAX) continue;
    Cand c = {{a1, a2, a3, a4, a6}, {0}, -1, N, 0, 0};
    char b[5][24]; const char *a[5];
    for (int k = 0; k < 5; k++) { snprintf(b[k], 24, "%d", c.c[k]); a[k] = b[k]; }
    for (int k = 0; k < 25; k++) { int bd; c.sig[k] = ap_prime(a, PR[k], &bd, chi); }
    int dup = 0;
    for (int i = 0; i < n && !dup; i++) dup = C[i].N == N && !memcmp(C[i].sig, c.sig, sizeof c.sig);
    if (dup) continue;
    if (n == cap) { cap *= 2; C = realloc(C, sizeof(Cand) * (size_t)cap); if (!C) die("out of memory"); }
    C[n++] = c;
  }
  qsort(C, (size_t)n, sizeof(Cand), by_N);
  int got[4] = {0}, sel = 0;
  double sg[4] = {0}, sg2[4] = {0}, sn[4] = {0}, sn2[4] = {0};
  printf("curve\tN\troot_number\tanalytic_rank\tL_r\tX\twalk_slope\tnagao_rank\tgoldfeld_ratio\tnatural_ratio\n");
  for (int i = 0; i < n && sel < 4 * PER; i++) {
    char b[5][24], Ns[24]; const char *a[5]; Res R;
    for (int k = 0; k < 5; k++) { snprintf(b[k], 24, "%d", C[i].c[k]); a[k] = b[k]; }
    snprintf(Ns, sizeof Ns, "%lld", C[i].N);
    if (analyze(a, Ns, XMIN, 1, NULL, &R) || R.arank < 0 || R.arank > 3 || got[R.arank] >= PER) continue;
    if (analyze(a, Ns, X, 1, NULL, &R)) continue;
    int r = R.arank;
    got[r]++; sel++;
    sg[r] += R.gratio; sg2[r] += R.gratio * R.gratio; sn[r] += R.nratio; sn2[r] += R.nratio * R.nratio;
    printf("[%s,%s,%s,%s,%s]\t%s\t%s\t%d\t%.10g\t%d\t%.3f\t%.2f\t%.4f\t%.4f\n", b[0], b[1], b[2], b[3], b[4], Ns,
           R.w > 0 ? "+1" : "-1", r, R.Lr, X, R.walk_slope, R.nagao_rank, R.gratio, R.nratio);
    fflush(stdout);
  }
  double G = 0, G2 = 0, Q = 0, Q2 = 0; int T = 0;
  for (int r = 0; r < 4; r++) {
    if (!got[r]) continue;
    double k = got[r], mg = sg[r] / k, mn = sn[r] / k;
    printf("# rank %d\tn=%d\tgoldfeld_mean=%.4f\tgoldfeld_sd=%.4f\tnatural_mean=%.4f\tnatural_sd=%.4f\n", r, got[r], mg,
           sqrt(fmax(0, sg2[r] / k - mg * mg)), mn, sqrt(fmax(0, sn2[r] / k - mn * mn)));
    G += sg[r]; G2 += sg2[r]; Q += sn[r]; Q2 += sn2[r]; T += got[r];
  }
  if (T) printf("# all\tn=%d\tgoldfeld_mean=%.4f\tgoldfeld_sd=%.4f\tnatural_mean=%.4f\tnatural_sd=%.4f\tsqrt2=%.4f\n", T, G / T,
                sqrt(fmax(0, G2 / T - (G / T) * (G / T))), Q / T, sqrt(fmax(0, Q2 / T - (Q / T) * (Q / T))), sqrt(2.0));
  free(C);
  return 0;
}

/* ---------- selftest: proof travels with the code ---------- */
static int OK, BAD;
static void check(const char *name, int pass, double got, double want) {
  printf("%s\t%s\tgot=%.10g\twant=%.10g\n", pass ? "ok" : "FAIL", name, got, want);
  pass ? OK++ : BAD++;
}
static int cmd_selftest(void) {
  static const int w11[8] = {-2, -1, 1, -2, 1, 4, -2, 0}, w37[8] = {-2, -3, -2, -1, -5, -2, 0, 0};
  static const struct { const char *lab; int r, w; double L; } K[4] = {
    {"11a1", 0, 1, 0.2538418608559107}, {"37a1", 1, -1, 0.3059997738340523},
    {"389a1", 2, 1, 1.518633000576853}, {"5077a1", 3, -1, 10.39109940071573}};
  Spec c; Res R; signed char chi[32]; char name[64]; int bd;
  sieve(100000);
  parse_curve("11a1", &c);
  for (int k = 0; k < 8; k++) { snprintf(name, sizeof name, "a_%d(11a1)", PR[k]); check(name, ap_prime(c.a, PR[k], &bd, chi) == w11[k], ap_prime(c.a, PR[k], &bd, chi), w11[k]); }
  parse_curve("37a1", &c);
  for (int k = 0; k < 8; k++) { snprintf(name, sizeof name, "a_%d(37a1)", PR[k]); check(name, ap_prime(c.a, PR[k], &bd, chi) == w37[k], ap_prime(c.a, PR[k], &bd, chi), w37[k]); }
  for (int i = 0; i < 4; i++) {
    parse_curve(K[i].lab, &c);
    if (analyze(c.a, c.N, 20000, 1, NULL, &R)) { check(K[i].lab, 0, 0, 0); continue; }
    snprintf(name, sizeof name, "root_number(%s)", K[i].lab); check(name, (R.w > 0) == (K[i].w > 0), R.w, K[i].w);
    snprintf(name, sizeof name, "analytic_rank(%s)", K[i].lab); check(name, R.arank == K[i].r, R.arank, K[i].r);
    snprintf(name, sizeof name, "L^(%d)(%s,1)", K[i].r, K[i].lab); check(name, fabs(R.Lr / K[i].L - 1) < 1e-9, R.Lr, K[i].L);
    snprintf(name, sizeof name, "walk_slope(%s)~rank", K[i].lab); check(name, fabs(R.walk_slope - K[i].r) < 0.35, R.walk_slope, K[i].r);
    snprintf(name, sizeof name, "goldfeld_ratio(%s)~sqrt2", K[i].lab); check(name, fabs(R.gratio - sqrt(2.0)) < 0.08, R.gratio, sqrt(2.0));
    snprintf(name, sizeof name, "natural_ratio(%s)~1", K[i].lab); check(name, fabs(R.nratio - 1) < 0.08, R.nratio, 1);
  }
  parse_curve("elkies28", &c);
  analyze(c.a, NULL, 20000, 0, NULL, &R);
  check("nagao_rank(elkies28)>20", R.nagao_rank > 20, R.nagao_rank, 28);
  QUIET = 1;
  parse_curve("0,0,0,0,0", &c);
  check("singular model refused", analyze(c.a, NULL, 2000, 0, NULL, &R) == 1, 1, 1);
  parse_curve("11a1", &c);
  check("wrong conductor refused", analyze(c.a, "13", 2000, 1, NULL, &R) == 1, 1, 1);
  QUIET = 0;
  printf("selftest\t%d/%d passed\n", OK, OK + BAD);
  return BAD ? 1 : 0;
}

static void help(void) {
  puts("spirula - the prime walk of an elliptic curve (Birch and Swinnerton-Dyer's experiment, rerun)\n"
       "\n"
       "usage\n"
       "  spirula rank   CURVE [X=100000] [N=conductor]  drift, rank estimates, L^(r)(1), sqrt(2) check\n"
       "  spirula table  [X=100000] [LABEL ...]          built-in curves as one TSV table\n"
       "  spirula walk   CURVE [X=100000]                the walk itself (TSV, for plotting)\n"
       "  spirula ap     CURVE [X=1000]                  p, a_p, bad\n"
       "  spirula sweep  [B=20] [NMAX=30000] [PER=10] [X=200000]\n"
       "                 semistable curves with |a4|,|a6| <= B and N <= NMAX, PER per analytic rank 0-3\n"
       "  spirula curves                                 built-in curves\n"
       "  spirula selftest                               checks against known values, exit 0 if all pass\n"
       "\n"
       "CURVE is a built-in label or a1,a2,a3,a4,a6: a minimal model\n"
       "  y^2 + a1 xy + a3 y = x^3 + a2 x^2 + a4 x + a6 with integers of any size.\n"
       "N (the conductor) is needed for L-values; built-ins carry it. A wrong N fails the functional equation.\n"
       "\n"
       "fields\n"
       "  walk_slope      slope of log prod_{p<=x} #E_ns(F_p)/p against log log x, fitted for log log x >= 1.8\n"
       "  nagao_rank      1/2 minus the slope of sum_{p<=x} a_p log p / p against log x, fitted for log x >= 6\n"
       "  root_number     sign w of the functional equation, from Phi(1/t) = w t^2 Phi(t)\n"
       "  analytic_rank   first r of the parity of w with |L^(r)(E,1)| > 1e-6 (numerical)\n"
       "  L_r             L^(r)(E,1)\n"
       "  goldfeld_ratio  C_obs L^(r)(E,1) / (r! e^(r gamma)), C_obs averaged over primes in [X/100, X]; Goldfeld predicts sqrt 2\n"
       "  natural_ratio   the same with the prime-square Euler terms kept only for p <= sqrt x; predicted 1\n"
       "\n"
       "errors are one line on stderr; exit 2 for usage, 1 for a refused curve or a failed selftest");
}

int main(int argc, char **argv) {
  ARGC = argc; ARGV = argv;
  const char *cmd = argc > 1 ? argv[1] : "help";
  gauss_legendre();
  if (!strcmp(cmd, "help") || !strcmp(cmd, "-h") || !strcmp(cmd, "--help")) { help(); return 0; }
  if (!strcmp(cmd, "selftest")) return cmd_selftest();
  if (!strcmp(cmd, "sweep")) return cmd_sweep();
  if (!strcmp(cmd, "curves")) {
    printf("label\tN\trank\tnote\tcoeffs\n");
    for (int i = 0; i < NCURVES; i++)
      printf("%s\t%s\t%d\t%s\t%s,%s,%s,%s,%s\n", CURVES[i].label, CURVES[i].N ? CURVES[i].N : "-", CURVES[i].rank, CURVES[i].note,
             CURVES[i].a[0], CURVES[i].a[1], CURVES[i].a[2], CURVES[i].a[3], CURVES[i].a[4]);
    return 0;
  }
  if (!strcmp(cmd, "table")) {
    int X = getX(100000), nlab = 0;
    while (positional(nlab)) nlab++;
    printf(TABLE_HEAD);
    for (int i = 0; i < (nlab ? nlab : NCURVES); i++) {
      Spec c; Res R;
      if (parse_curve(nlab ? positional(i) : CURVES[i].label, &c)) die("bad curve in table: use built-in labels");
      if (!analyze(c.a, c.N, X, 1, NULL, &R)) row(c.label, c.N, c.rank, X, &R);
      fflush(stdout);
    }
    return 0;
  }
  if (!strcmp(cmd, "rank") || !strcmp(cmd, "walk")) {
    Spec c = need_curve(); Res R;
    int X = getX(100000), walk = !strcmp(cmd, "walk");
    if (analyze(c.a, c.N, X, !walk, walk ? stdout : NULL, &R)) return 1;
    if (!walk) print_res(&c, X, &R);
    return 0;
  }
  if (!strcmp(cmd, "ap")) {
    Spec c = need_curve();
    int X = getX(1000), bd;
    sieve(X);
    signed char *chi = malloc((size_t)X + 1);
    printf("p\ta_p\tbad\n");
    for (int i = 0; i < NPR && PR[i] <= X; i++) { int a = ap_prime(c.a, PR[i], &bd, chi); printf("%d\t%d\t%d\n", PR[i], a, bd); }
    free(chi);
    return 0;
  }
  fprintf(stderr, "spirula: unknown command '%s'; try: spirula help\n", cmd);
  return 2;
}
