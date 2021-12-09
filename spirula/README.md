# Spirula

**Rational points as Goldstone modes.** A spectral program for the Birch and Swinnerton-Dyer conjecture: a conditional proof, its function-field model, and experiments you can rerun on a laptop.

> **This is not a proof of BSD.** It proves that BSD follows from five precisely stated axioms about an arithmetic cohomology with a flow, which nobody yet knows how to build over $`\mathbb{Q}`$ ([PROOF.md](PROOF.md)). Over function fields the corresponding statements are theorems, up to the Tate conjecture, which is exactly the hard axiom. The experiments test classical predictions and one new reading of Goldfeld's $`\sqrt2`$; they prove nothing.

![Slope = rank: Birch and Swinnerton-Dyer's experiment, rerun to 500,000 primes](figures/slope-equals-rank.svg)

## The idea

Count the points of an elliptic curve $`E`$ modulo each prime, multiply $`N_p/p`$, and plot the logarithm against $`\log\log X`$. Birch and Swinnerton-Dyer did this on EDSAC-2 around 1960 and saw the line climb at a slope equal to the rank. The figure above is the same experiment for the smallest-conductor curves of ranks 0 to 6.

Translation by a rational point is a symmetry of $`E`$ defined over $`\mathbb{Q}`$. In physics, each continuous symmetry that moves a configuration puts a zero mode into the determinant around it, and the leftover factor (the collective-coordinate measure) is a Gram determinant times volumes divided by discrete redundancies. Read the BSD formula that way and every factor has a job:

| BSD formula | zero-mode reading |
|---|---|
| order of vanishing at $`s=1`$ = rank | one zero mode per independent rational point |
| regulator $`\operatorname{Reg}_E`$ | Gram determinant of the zero modes, with heights as lengths |
| $`\#E(\mathbb{Q})_{\rm tors}^2`$ | discrete redundancies of the curve and its dual |
| $`\#`$Ш | twisted sectors: locally trivial, globally twisted torsors |
| $`\Omega_E\prod c_p`$ | classical volume |
| Goldfeld's $`\sqrt2`$ in the 1960s product | an anomaly from where the product is cut |

Over function fields this reading is literal: rational points are divisors on the elliptic surface, zero modes are Tate classes, and "no accidental zero modes" is the Tate conjecture.

## What is in here

| path | what it is |
|---|---|
| [PROOF.md](PROOF.md) | Axioms D1–D5. Theorem A (rank), Theorem B (formula), Theorem F (function-field model), Proposition G (the $`\sqrt2`$), and what it would take |
| [PAPER.md](PAPER.md) | The program in full: the experiment, the dictionary, the anomaly, the rank records, related work, references |
| [EXPERIMENTS.md](EXPERIMENTS.md) | Methods, every table, validation, how to reproduce |
| [spirula.html](spirula.html) | One-file browser app: draw the walk for any curve, offline, with a built-in selftest |
| [src/spirula.c](src/spirula.c) | One-file C program: $`a_p`$, the walk, slopes, root number, analytic rank, $`L^{(r)}(E,1)`$, both constants, sweeps |
| [tools/svgplot.awk](tools/svgplot.awk) | Draws the figures from the TSV data, in POSIX awk |
| [data/](data) | `results.tsv` (ranks 0–6 and the records), `sweep.tsv` (40 curves), `walks.tsv` (the figure's data) |

## Results at a glance

**Slope = rank** (primes to 500,000):

| rank | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| curve | 11a1 | 37a1 | 389a1 | 5077a1 | 234446a1 | 19047851a1 | 5187563742a1 |
| walk slope | −0.02 | 1.10 | 2.06 | 2.94 | 4.22 | 5.27 | 6.20 |
| analytic rank (numerical) | 0 | 1 | 2 | 3 | 4 | 5 | 6 |

**Goldfeld's $`\sqrt2`$ is a truncation artifact** (40 semistable curves, analytic rank 0–3, primes to 200,000). The observed constant, divided by $`e^{r\gamma}r!/L^{(r)}(E,1)`$:

| truncation | mean ± sd | prediction |
|---|---:|---:|
| every Euler factor with $`p\le x`$ (as in 1965) | 1.410 ± 0.027 | $`\sqrt2 = 1.414`$ (Goldfeld) |
| prime-square terms kept only for $`p\le\sqrt x`$ | 0.998 ± 0.018 | 1 (Proposition G) |

![Goldfeld's √2 is a truncation artifact](figures/root-two.svg)

## Quick start

```sh
make && make test                  # one C file, no dependencies; 43 checks
./spirula rank 389a1 X=500000
./spirula help
```

```
curve	389a1
coeffs	0,1,1,-2,0
X	500000
primes	41538
bad_primes_le_X	389
walk_slope	2.055
nagao_rank	1.99
conductor	389
root_number	+1
analytic_rank	2
L_r	1.51863300058
goldfeld_ratio	1.3805
natural_ratio	0.9777
```

Any curve works: pass `a1,a2,a3,a4,a6` for a minimal model, with integers of any size, and add `N=` for $`L`$-values. A wrong conductor fails the functional-equation check and is refused. Output is TSV, one fact per line, so it pipes into `awk` and `cut`.

## The browser app

Open `spirula.html`. There is nothing to install and no network access; it counts in a Web Worker and draws as it goes. It opens on ranks 0–3 and finishes in about two seconds. Pick a preset (ranks 0–6, or the records of rank 28, 29, 31 and 32) or enter your own curve, switch between the walk and the Nagao view, and drag across the chart to read every curve at once. Keys: F1 help, F2 curve, F3 add, F4 view, `t` theme, `y` copy report, `s` CSV, `x` clear, `k` selftest, Esc back. The address bar keeps the setup (`?c=389a1&c=5077a1&X=100000&view=nagao&theme=green`). For scripts and agents, `?out=text` prints a TSV report and `window.spirula.run([...], X)` returns one.

## Status ledger

| statement | status |
|---|---|
| BSD (rank part and finite Ш) when $`r_{\rm an}\le1`$ | theorem [GZ86, Kol90] |
| BSD rank part and finite Ш for at least 66.48% of curves, ordered by height | theorem [BSZ14] |
| Axioms D1–D4 imply $`r=r_{\rm an}`$; D1–D5 imply the full formula | proved here (Theorems A and B), conditionally |
| A Goldstone realization over $`\mathbb{Q}`$ | open: nobody knows how to build one |
| The function-field analogues of D1 and D3 | theorems [Tat66, Shi90] |
| The function-field analogue of D5 | theorem whenever Ш is finite [Mil75, Gor79, KT03] |
| The function-field analogue of D2 and D4 | the Tate conjecture for divisors, equivalent there to finite Ш |
| Walk slope tends to the rank | heuristic; observed here for ranks 0–6 |
| Goldfeld's $`\sqrt2`$ vanishes under natural truncation | heuristic derivation; observed on 43 curves |

Reference tags point to the list in [PAPER.md](PAPER.md#references).

## Cite

See [CITATION.cff](CITATION.cff). Code and text are MIT licensed ([LICENSE](LICENSE)).

## Acknowledgments

Every number in this repository is produced by the code in it.
