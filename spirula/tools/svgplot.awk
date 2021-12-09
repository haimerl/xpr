#!/usr/bin/awk -f
# svgplot.awk - draws the README figures from spirula's TSV output as plain SVG.
#
#   awk -v mode=walk  -f tools/svgplot.awk data/walks.tsv > figures/slope-equals-rank.svg
#   awk -v mode=ratio -f tools/svgplot.awk data/sweep.tsv > figures/root-two.svg
#
# POSIX awk, no libraries. Colors are a categorical palette checked for color-vision
# deficiency and 3:1 contrast on a pure black surface.
BEGIN {
  FS = "\t"
  split("#338ced #e76624 #00a888 #d28e05 #e24d8b #0aac23 #9887ef", COL, " ")
  INK = "#efefef"; INK2 = "#9c9c9c"; GRID = "#262626"; AXIS = "#474747"; BG = "#000000"
  FONT = "system-ui,-apple-system,Segoe UI,Helvetica,Arial,sans-serif"
  W = 960; H = 560; n = 0; ns = 0
}
function esc(s) { gsub(/&/, "\\&amp;", s); gsub(/</, "\\&lt;", s); gsub(/>/, "\\&gt;", s); return s }
function text(x, y, s, size, fill, anchor, weight) {
  printf "<text x=\"%.1f\" y=\"%.1f\" font-size=\"%d\" fill=\"%s\" text-anchor=\"%s\"%s>%s</text>\n", \
    x, y, size, fill, anchor, (weight ? " font-weight=\"" weight "\"" : ""), esc(s)
}
function hline(x1, x2, y, c) { printf "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"%s\" stroke-width=\"1\"/>\n", x1, y, x2, y, c }
function head(title, subt) {
  printf "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 %d %d\" width=\"%d\" height=\"%d\" font-family=\"%s\" role=\"img\" aria-label=\"%s\">\n", W, H, W, H, FONT, esc(title)
  printf "<rect width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", W, H, BG
  text(32, 44, title, 22, INK, "start", "600")
  text(32, 68, subt, 13, INK2, "start", "")
}
function compact(x) { return x < 1000 ? sprintf("%d", x + 0.5) : (x < 1e6 ? sprintf("%dk", x / 1000 + 0.5) : sprintf("%.1fM", x / 1e6)) }

mode == "walk" && FNR > 1 {
  if (!($1 in sid)) { sid[$1] = ++ns; name[ns] = $1; rank[ns] = $2 }
  s = sid[$1]; k = ++np[s]; tx[s, k] = $3; ty[s, k] = $5
  if ($5 > ymax) ymax = $5
}
mode == "ratio" && FNR > 1 && $1 !~ /^#/ {
  n++; rr[n] = $4; g[n] = $9; q[n] = $10; cnt[$4]++
}
END {
  if (mode == "walk") walk()
  else if (mode == "ratio") ratio()
  else { print "svgplot: set -v mode=walk or -v mode=ratio" > "/dev/stderr"; exit 2 }
}

function walk(   L, R, T, B, x0, x1, y0, y1, s, k, t, y, pts, lx, ly, wd, lab) {
  L = 64; R = 64; B = 78; x0 = 1.0; x1 = 2.6; y0 = 0; y1 = 2 * int(ymax / 2 + 1)
  head("Slope = rank", "log of ∏ N_p/p over primes p ≤ X, against log log X, primes to 500,000: Birch and Swinnerton-Dyer's 1960s experiment, rerun.")
  lx = 32; ly = 92
  for (s = 1; s <= ns; s++) {                                   # legend: line keys, text in ink, wraps
    lab = "rank " rank[s] "  " name[s]; wd = 22 + 7 * length(lab) + 22
    if (lx + wd > W - 24) { lx = 32; ly += 22 }
    printf "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"%s\" stroke-width=\"2\" stroke-linecap=\"round\"/>\n", lx, ly, lx + 16, ly, COL[s]
    text(lx + 22, ly + 4, lab, 12, INK2, "start", "")
    lx += wd
  }
  T = ly + 30
  for (y = y0; y <= y1; y += 2) {                               # recessive grid
    hline(L, W - R, T + (y1 - y) / (y1 - y0) * (H - T - B), y == 0 ? AXIS : GRID)
    text(L - 10, T + (y1 - y) / (y1 - y0) * (H - T - B) + 4, y, 12, INK2, "end", "")
  }
  for (t = x0; t <= x1 + 1e-9; t += 0.2) {
    x = L + (t - x0) / (x1 - x0) * (W - L - R)
    text(x, H - B + 20, sprintf("%.1f", t), 12, INK2, "middle", "")
    text(x, H - B + 36, "X~" compact(exp(exp(t))), 11, INK2, "middle", "")
  }
  text(L + (W - L - R) / 2, H - 14, "log log X   (the axis ends near X = 700k; one more unit would need every prime up to ~8 x 10^15)", 12, INK2, "middle", "")
  for (s = 1; s <= ns; s++) {
    pts = ""
    for (k = 1; k <= np[s]; k++)
      pts = pts sprintf("%.1f,%.1f ", L + (tx[s, k] - x0) / (x1 - x0) * (W - L - R), T + (y1 - ty[s, k]) / (y1 - y0) * (H - T - B))
    printf "<polyline fill=\"none\" stroke=\"%s\" stroke-width=\"2\" stroke-linejoin=\"round\" stroke-linecap=\"round\" points=\"%s\"/>\n", COL[s], pts
    k = np[s]
    text(L + (tx[s, k] - x0) / (x1 - x0) * (W - L - R) + 8, T + (y1 - ty[s, k]) / (y1 - y0) * (H - T - B) + 4, "r=" rank[s], 12, INK, "start", "")
  }
  print "</svg>"
}

function ratio(   L, R, T, B, y0, y1, i, r, slots, k, x, y, px, gx, mg, mq, title) {
  L = 64; R = 120; T = 118; B = 70; y0 = 0.9; y1 = 1.55
  for (i = 1; i <= n; i++) { mg += g[i]; mq += q[i] }
  head("Goldfeld's √2 is a truncation artifact", sprintf("Constant of the partial Euler product divided by r! e^(rγ) / L^(r)(E,1), for %d semistable curves of analytic rank 0-3, primes to 200,000.", n))
  printf "<circle cx=\"38\" cy=\"92\" r=\"4.5\" fill=\"%s\"/>\n", COL[1]
  text(50, 96, sprintf("every Euler factor with p ≤ x, as Birch and Swinnerton-Dyer did (mean %.3f)", mg / n), 12, INK2, "start", "")
  printf "<circle cx=\"508\" cy=\"92\" r=\"4.5\" fill=\"%s\"/>\n", COL[2]
  text(520, 96, sprintf("prime-square terms kept only for p ≤ √x (mean %.3f)", mq / n), 12, INK2, "start", "")
  for (y = 0.9; y <= 1.55 + 1e-9; y += 0.1) {
    py = T + (y1 - y) / (y1 - y0) * (H - T - B)
    hline(L, W - R, py, GRID); text(L - 10, py + 4, sprintf("%.1f", y), 12, INK2, "end", "")
  }
  py = T + (y1 - sqrt(2)) / (y1 - y0) * (H - T - B); hline(L, W - R, py, AXIS); text(W - R + 8, py + 4, "√2 = 1.414", 12, INK, "start", "")
  py = T + (y1 - 1) / (y1 - y0) * (H - T - B); hline(L, W - R, py, AXIS); text(W - R + 8, py + 4, "1", 12, INK, "start", "")
  slots = n + 3                                                 # one empty slot between rank groups
  k = 0; prev = rr[1]; gx = L + (W - L - R) * 0.5 / slots
  for (i = 1; i <= n; i++) {
    if (rr[i] != prev) { text((gx + px) / 2, H - B + 22, "rank " prev " (" cnt[prev] ")", 12, INK2, "middle", ""); k++; prev = rr[i]; gx = L + (W - L - R) * (i + k - 0.5) / slots }
    px = L + (W - L - R) * (i + k - 0.5) / slots
    printf "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"4.5\" fill=\"%s\" stroke=\"%s\" stroke-width=\"2\"/>\n", px, T + (y1 - g[i]) / (y1 - y0) * (H - T - B), COL[1], BG
    printf "<circle cx=\"%.1f\" cy=\"%.1f\" r=\"4.5\" fill=\"%s\" stroke=\"%s\" stroke-width=\"2\"/>\n", px, T + (y1 - q[i]) / (y1 - y0) * (H - T - B), COL[2], BG
  }
  text((gx + px) / 2, H - B + 22, "rank " prev " (" cnt[prev] ")", 12, INK2, "middle", "")
  text(L + (W - L - R) / 2, H - 16, "curves, sorted by analytic rank then conductor", 12, INK2, "middle", "")
  print "</svg>"
}
