# svgplot.awk - draws the two figures from the census tables (POSIX awk, no dependencies)
#   awk -v mode=map  -f tools/svgplot.awk data/surfaces.tsv data/fourfolds.tsv data/sixfolds.tsv data/eightfolds.tsv
#   awk -v mode=rule -f tools/svgplot.awk data/surfaces.tsv data/fourfolds.tsv data/sixfolds.tsv
# Columns are found by name in each file's header: m, n, dark_o, deep_o, status.

function esc(s) { gsub(/&/, "\\&amp;", s); gsub(/</, "\\&lt;", s); gsub(/>/, "\\&gt;", s); return s }
function txt(x, y, s, extra) { printf "<text x=\"%s\" y=\"%s\" %s>%s</text>\n", x, y, extra, esc(s) }
function strip(m, p) { while (m % p == 0) m = m / p; return m }
function ppow(m,   p) { p = 2; while (m % p) p++; return strip(m, p) == 1 }
function aoki(m,   r) {
  r = strip(strip(m, 2), 3)
  if (strip(strip(r, 5), 7) == 1 && (r % 5 || r % 7)) return 1
  return m % 2 == 0 && m % 4 && ppow(m / 2)
}
function in_print(m, n) {            # covered by a result we cite (see PAPER.md); n = 4 is Kang 2016
  if (n <= 4 || m <= 20 || ppow(m) || aoki(m)) return 1
  return m < 65 && m != 44 && m != 51 && m != 52
}
function smallprime(m, n,   p) {     # does a prime p <= n + 1 divide m?
  for (p = 2; p <= n + 1; p++) if (m % p == 0) return 1
  return 0
}
FNR == 1 { for (i = 1; i <= NF; i++) C[$i] = i; next }
{ n = $(C["n"]); m = $(C["m"]); D[n, m] = $(C["dark_o"]); P[n, m] = $(C["deep_o"]); S[n, m] = $(C["status"]); HAVE[n] = 1 }
END {
  bg = "#000"; ink = "#e8c79a"; dim = "#9a7f5e"; faint = "#2a2016"; acc = "#ffb454"
  cDark = "#e24d8b"; cDeep = "#9887ef"; cRule = "#00a888"
  font = "font-family=\"ui-monospace,SFMono-Regular,Menlo,Consolas,monospace\""
  if (mode == "map") {
    lo = 2; hi = 100; cw = 9; ch = 22; x0 = 62; y0 = 58; nrows = 0
    for (n = 2; n <= 8; n += 2) if (HAVE[n]) ROW[nrows++] = n
    W = x0 + (hi - lo + 1) * cw + 20; H = y0 + nrows * (ch + 6) + 96
    printf "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" height=\"%d\" %s font-size=\"12\">\n", W, H, W, H, font
    printf "<rect width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", W, H, bg
    txt(x0, 24, "Where the dark classes are: Fermat varieties Xⁿₘ, degree m = 2 to 100", "fill=\"" acc "\" font-size=\"15\"")
    txt(x0, 42, "each cell is one variety; dimension n by row", "fill=\"" dim "\"")
    for (r = 0; r < nrows; r++) {
      n = ROW[r]; y = y0 + r * (ch + 6)
      txt(8, y + ch / 2 + 4, "n = " n, "fill=\"" ink "\"")
      for (m = lo; m <= hi; m++) {
        x = x0 + (m - lo) * cw
        if (!((n, m) in D)) { printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"none\" stroke=\"%s\" stroke-dasharray=\"1 2\"/>\n", x + 1, y, cw - 2, ch, faint; continue }
        fill = faint
        if (D[n, m] > 0) fill = (P[n, m] > 0 ? cDeep : cDark)
        printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"1.5\" fill=\"%s\"><title>X^%d_%d: %d dark orbits, %d deep, %s</title></rect>\n", x + 1, y, cw - 2, ch, fill, n, m, D[n, m], P[n, m], S[n, m]
        if (n >= 6 && !in_print(m, n) && (S[n, m] == "classical" || S[n, m] == "kang16"))
          printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" rx=\"2\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>\n", x, y - 2, cw, ch + 4, acc
      }
    }
    yb = y0 + nrows * (ch + 6)
    for (m = 10; m <= hi; m += 10) txt(x0 + (m - lo) * cw + cw / 2, yb + 12, m, "fill=\"" dim "\" text-anchor=\"middle\" font-size=\"11\"")
    txt(x0 + (hi - lo + 1) * cw / 2, yb + 28, "degree m", "fill=\"" dim "\" text-anchor=\"middle\" font-size=\"11\"")
    ly = yb + 52; lx = x0
    printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" rx=\"2\" fill=\"%s\"/>\n", lx, ly - 10, faint; txt(lx + 18, ly, "no dark classes", "fill=\"" ink "\"")
    lx += 150; printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" rx=\"2\" fill=\"%s\"/>\n", lx, ly - 10, cDark; txt(lx + 18, ly, "dark: no classical carrier", "fill=\"" ink "\"")
    lx += 230; printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" rx=\"2\" fill=\"%s\"/>\n", lx, ly - 10, cDeep; txt(lx + 18, ly, "deep: dark even granting Kang 2016", "fill=\"" ink "\"")
    ly += 22; lx = x0
    printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" rx=\"2\" fill=\"none\" stroke=\"%s\" stroke-width=\"2\"/>\n", lx, ly - 10, acc; txt(lx + 18, ly, "Hodge conjecture holds here, and we found no published statement of it", "fill=\"" ink "\"")
    lx += 560; printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" fill=\"none\" stroke=\"%s\" stroke-dasharray=\"1 2\"/>\n", lx, ly - 10, dim; txt(lx + 18, ly, "not computed", "fill=\"" ink "\"")
    print "</svg>"
  }
  if (mode == "rule") {
    lo = 2; hi = 250; cw = 4; ch = 22; x0 = 70; y0 = 60; nr = 0
    for (n = 2; n <= 8; n += 2) if (HAVE[n]) nr++
    W = x0 + (hi - lo + 1) * cw + 20; H = y0 + nr * (ch * 2 + 34) + 70
    printf "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" height=\"%d\" %s font-size=\"12\">\n", W, H, W, H, font
    printf "<rect width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", W, H, bg
    txt(x0, 24, "The small-prime rule: dark classes need a prime p ≤ n + 1 dividing m", "fill=\"" acc "\" font-size=\"15\"")
    txt(x0, 42, "top strip: degrees with dark classes; bottom strip: degrees with no prime factor ≤ n + 1.", "fill=\"" dim "\"")
    r = 0; bad = 0
    for (n = 2; n <= 8; n += 2) {
      if (!HAVE[n]) continue
      y = y0 + r * (ch * 2 + 34); r++
      txt(8, y + ch / 2 + 4, "n = " n, "fill=\"" ink "\"")
      txt(8, y + ch + 6 + ch / 2 + 4, "p > " n + 1, "fill=\"" dim "\"")
      for (m = lo; m <= hi; m++) {
        x = x0 + (m - lo) * cw
        d = ((n, m) in D) ? D[n, m] : -1
        if (d < 0) printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"none\" stroke=\"%s\" stroke-width=\"0.5\"/>\n", x, y, cw - 1, ch, faint
        else printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x, y, cw - 1, ch, (d > 0 ? cDark : faint)
        if (!smallprime(m, n)) printf "<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x, y + ch + 6, cw - 1, ch, cRule
        if (d > 0 && !smallprime(m, n)) bad++
      }
    }
    yb = y0 + (r - 1) * (ch * 2 + 34) + 2 * ch + 22
    for (m = 25; m <= hi; m += 25) txt(x0 + (m - lo) * cw + cw / 2, yb, m, "fill=\"" dim "\" text-anchor=\"middle\" font-size=\"11\"")
    txt(x0 + (hi - lo + 1) * cw / 2, yb + 16, "degree m", "fill=\"" dim "\" text-anchor=\"middle\" font-size=\"11\"")
    ly = yb + 42; lx = x0
    printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" fill=\"%s\"/>\n", lx, ly - 10, cDark; txt(lx + 18, ly, "Xⁿₘ has dark classes", "fill=\"" ink "\"")
    lx += 200; printf "<rect x=\"%d\" y=\"%d\" width=\"12\" height=\"12\" fill=\"%s\"/>\n", lx, ly - 10, cRule; txt(lx + 18, ly, "every prime factor of m exceeds n + 1", "fill=\"" ink "\"")
    lx += 330; txt(lx, ly, "overlaps: " bad, "fill=\"" acc "\"")
    print "</svg>"
  }
}
