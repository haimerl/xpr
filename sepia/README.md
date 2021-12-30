# Sepia: dark charges on Fermat varieties

**The Hodge conjecture read as a completeness hypothesis, with a census that finds where the simple branes run out.**

> **Status, plainly.** This repository does not prove the Hodge conjecture. It contains a conditional theorem (a completeness axiom for branes implies the conjecture, and is equivalent to it), a dictionary between the known failures of stronger Hodge conjectures and the known failures of completeness in physics, and a computation. The computation is checked against published tables and a brute force, and it settles ten Fermat sixfolds that we found in no paper.

![Where the dark classes are](figures/dark-map.svg)

## The idea

String theory expects quantum gravity to be **complete**: every charge the theory allows is carried by some object [Pol03]. For B-branes the allowed charges are Hodge classes, the objects are complexes of coherent sheaves, and a brane carries its Chern character. Completeness for B-branes then says every Hodge class is a combination of algebraic cycles. That is the Hodge conjecture ([PROOF.md](PROOF.md), Theorem A).

The reading makes predictions about the structure of the problem, and they hold up:

| completeness in physics | the Hodge conjecture |
|---|---|
| lattice weak gravity fails, the sublattice version survives | the integral conjecture fails (Kollár), the rational one is still standing |
| brane charge lives in K-theory (Freed–Witten) | torsion classes obstructed by $`d_3 = \mathrm{Sq}^3`$ are not algebraic (Atiyah–Hirzebruch) |
| a field theory without gravity can be incomplete | the conjecture fails on non-projective Kähler tori (Voisin) |
| no global symmetries implies completeness | Hodge group = Lefschetz group implies the conjecture for abelian varieties |
| BPS bound states exist for every charge with $`v^2 \ge -2`$ on K3 | stable sheaves exist for every such Mukai vector (Mukai, Yoshioka) |
| Gepner models: permutation branes miss some RR charges | Fermat varieties: linear subspaces miss some Hodge classes |

The classes that no simple construction carries are the **dark charges**. `sepia` counts them.

## What the census found

- **Ten new cases.** The Hodge conjecture holds for the Fermat sixfolds of degree **51, 65, 69, 77, 85, 87, 91, 93, 95 and 143**: linear subspaces, Shioda's joins and Aoki's standard cycles carry every Hodge class there. None is covered by the results we cite, and we found no statement of them in print.
- **The darkest charge.** At degree 51, which remains uncovered by prior results, the classical constructions carry everything in dimensions 2, 4 and 6. In dimension 8 exactly one Galois orbit is left: `1,4,7,19,24,34,37,40,43,46`, spanning 116,121,600 of the 374,110,789,500 Hodge classes.
- **An exact reproduction.** At every degree we compared, the census matches the published fourfold census in every column, and over all odd degrees up to 199 it finds the same seven orbits beyond the classical machinery, starting with its degree-33 witness `1,4,16,22,25,31`.
- **A small-prime rule.** When every prime factor of $`m`$ exceeds $`n+1`$, linear subspaces carry every Hodge class of $`X^n_m`$ in all our data (a theorem of Shioda for surfaces). So dark charges need small primes.
- **A typo.** The degree-12 Fermat surface has 643 Hodge characters and Picard number 644; the paper's text says 642, while its own table sums to 643.

![Dark classes need a small prime](figures/small-primes.svg)

## Quick start

```sh
make                                  # builds ./sepia from one C file, no dependencies
make test                             # 209 checks against the literature and a brute force
./sepia census 51 6                   # one TSV row: Hodge classes of X^6_51 by carrier
./sepia dark 8 51                     # the dark orbit of the degree-51 eightfold
./sepia check 33 1,4,16,22,25,31      # is this character Hodge, what carries it, |t*a| table
./sepia help
```

```
$ ./sepia dark 8 51
m	n	character	from	new	deep	uncovered	eigenlines
51	8	1,4,7,19,24,34,37,40,43,46	51	1	1	1	116121600
```

`make data` regenerates every table in `data/` (about fifteen minutes), `make figures` redraws the two figures with awk, and `node tools/crosscheck.js` checks the browser engine against the C program column by column.

## The browser app

Open `sepia.html`: one file, offline, no dependencies. Pick a dimension and a degree and it shows the Hodge numbers, the Hodge classes split by what carries them, where the conjecture is known for that variety, the dark orbits, and a chart of dark orbits across degrees. Tap a dark orbit to inspect it. Keys: ← → degree, ↑ ↓ dimension, I inspect, V table, T theme, S selftest, C copy report, F1 help. Link options such as `?m=51&n=8` work when the file is opened directly or hosted; `?out=text` returns a plain-text report for agents, and `window.sepia` exposes the engine.

## Files

| file | what it is |
|---|---|
| [PROOF.md](PROOF.md) | the axiom, Theorem A, the model cases (K3, abelian varieties), the failures (Kollár, Atiyah–Hirzebruch, Voisin), and the Fermat computation (Theorem F) |
| [PAPER.md](PAPER.md) | the write-up: dictionary, census, results, predictions, references |
| [EXPERIMENTS.md](EXPERIMENTS.md) | methods, every table, the comparison with published counts, validation, caveats |
| `src/sepia.c` | the census engine and command-line tool |
| `sepia.html` | the same engine as a single-file browser app |
| `tools/svgplot.awk` | draws `figures/*.svg` from the data |
| `tools/crosscheck.js` | runs both engines on 18 varieties and compares them |
| `data/*.tsv` | census tables for dimensions 2, 4, 6, 8 and the dark-orbit lists |

## What is proved, assumed and computed

| statement | status |
|---|---|
| Axiom C (completeness on a cone) implies the Hodge conjecture, and conversely | proved (PROOF.md, Theorem A); the equivalence is elementary |
| Axiom B holds for K3 surfaces | proved, from Mukai, Kuleshov and Yoshioka |
| integral completeness fails; charges must live in K-theory; Kähler fails | known results (Kollár, Atiyah–Hirzebruch, Voisin), read through the dictionary |
| Hodge conjecture for $`X^6_m`$, $`m`$ = 51, 65, 69, 77, 85, 87, 91, 93, 95, 143 | proved from classical theorems plus a computer census; independent checking welcome |
| the single dark orbit on $`X^8_{51}`$ | computed; whether it is algebraic is open as far as we know |
| small-prime rule beyond surfaces | observed, not proved |
| Axiom C in general | equivalent to the Hodge conjecture: open |

## Cite

See [CITATION.cff](CITATION.cff). MIT license.
