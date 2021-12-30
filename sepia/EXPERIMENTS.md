# Experiments

Everything here is produced by `src/sepia.c` and can be regenerated with `make data` (about fifteen minutes on one core) and `make figures` (under a second). The browser app `sepia.html` runs the same algorithm and the same selftest.

## What the census computes

For the Fermat variety $`X^n_m : x_0^m + \dots + x_{n+1}^m = 0`$ with $`n`$ even, `sepia` enumerates the characters $`a = (a_0,\dots,a_{n+1})`$, $`1 \le a_i \le m-1`$, $`\sum a_i \equiv 0 \pmod m`$, keeps those with $`|ta| = n/2 + 1`$ for every unit $`t`$ (the Hodge characters [Shi79, Ran81]), groups them into Galois orbits, and labels each orbit with the first construction that carries it:

| label | meaning | theorem behind it |
|---|---|---|
| `linear` | entries pair up as $`x, m-x`$ | linear subspaces [Shi79, Ran81] |
| `dec` | splits into two smaller Hodge characters, each carried | Shioda's inductive structure, first form |
| `p2` | splits into odd parts with sums $`s, -s`$ that complete to carried characters | Shioda's inductive structure, second form |
| `zsplit` | $`n = 4`$ only: two triples, each summing to $`0 \bmod m`$ | Shioda's map from a product of Fermat curves, plus Lefschetz (1,1) |
| `std` | $`x, x+d, \dots, x+(p-1)d, m-px`$ with $`p = n+1`$ an odd prime dividing $`m`$, $`d = m/p`$, $`x`$ of order above 2 mod $`d`$ | Aoki's standard cycles [Aok87] |
| `dark` | none of the above | |

Pieces of length 2 and 4 count as carried (points; surfaces, by Lefschetz). Two further flags apply in dimension 6 and 8:

- **deep**: still dark when every fourfold piece counts as carried, as Kang's theorem [Kan16] allows;
- **uncovered**: deep, and either new at its degree or pulled back from a degree that no cited result covers.

The **status** of a variety is the first that applies of: `lefschetz` ($`n = 2`$), `classical` (no dark orbits), `shioda79` ($`m \le 20`$), `aoki87` (prime power), `aoki00` ($`2^a3^b5^c7^d`$ with $`c=0`$ or $`d=0`$, or $`2p^e`$), `kang16` ($`n = 4`$, or no deep orbits), `prior` ($`m < 65`$ except 44, 51, 52), `lifted` (every deep orbit is pulled back from a covered degree), `uncovered`. It records what the cited results plus the census give, not a survey of everything ever proved.

```sh
make                       # builds ./sepia
./sepia selftest           # 209 checks, exit 0 if all pass
./sepia census 33 4        # one TSV row for the degree-33 fourfold
./sepia dark 8 51          # the dark orbit of the degree-51 eightfold
./sepia check 51 1,4,7,19,24,34,37,40,43,46
./sepia table 4 2 60       # rows for m = 2..60
```

## Data files

| file | contents |
|---|---|
| `data/surfaces.tsv` | $`n = 2`$, $`m = 2..300`$ |
| `data/fourfolds.tsv` | $`n = 4`$, $`m = 2..250`$ |
| `data/sixfolds.tsv` | $`n = 6`$, $`m = 2..100`$ |
| `data/eightfolds.tsv` | $`n = 8`$, $`m = 2..52`$ |
| `data/spot6.tsv` | $`n = 6`$, $`m = 121`$ and $`143`$ |
| `data/dark4.tsv`, `dark6.tsv`, `dark8.tsv` | one line per dark Galois orbit |

Table columns: `m`, `n`; `primitive` (dimension of the primitive middle cohomology); `hodge` (rank of the primitive rational Hodge classes, which for $`n = 2`$ is the Picard number minus 1); `linear` … `dark` (Hodge classes by carrier, counted as eigenlines); `orbits` and `linear_o` … `dark_o` (the same, counted as Galois orbits); `dark_new_o` (dark orbits not pulled back from a smaller degree); `deep_o`; `uncovered_o`; `status`.

Dark-orbit columns: `m`, `n`, `character` (the least element of the orbit, sorted), `from` (the degree it is pulled back from, $`m`$ if new), `new`, `deep`, `uncovered`, `eigenlines` (Hodge classes the orbit spans).

## E1. Surfaces

Every Hodge class on a surface is algebraic, so here the census only measures what lines and Aoki's 3-standard curves miss. Dark orbits occur at 164 of the 299 degrees, always with 2 or 3 dividing $`m`$.

| m | Picard number | lines (orbits) | standard (orbits) | dark (orbits) |
|---:|---:|---:|---:|---:|
| 4 | 20 | 3 | 0 | 0 |
| 5 | 37 | 2 | 0 | 0 |
| 6 | 86 | 6 | 0 | 1 |
| 12 | 644 | 16 | 1 | 5 |
| 15 | 835 | 10 | 1 | 1 |
| 30 | 5,630 | 42 | 2 | 21 |
| 60 | 20,036 | 104 | 4 | 56 |
| 120 | 56,792 | 223 | 6 | 78 |
| 210 | 143,690 | 341 | 6 | 47 |
| 300 | 284,756 | 492 | 7 | 64 |

At $`m = 12`$ the census and the brute force find 643 Hodge characters, so $`\rho = 644`$. The published per-type table also sums to 643; its text says 642.

## E2. Fourfolds

Of the 249 fourfolds with $`m \le 250`$, 163 have no dark orbits. Dark orbits occur at 86 degrees, 1,358 orbits in all, 774 of them new at their degree. Every one of the 86 degrees is divisible by 2 or 3. The largest dark share is 5.4% of the Hodge classes, at $`m = 54`$.

Degrees with dark orbits: 32, 33, 36, 42, 44, 45, 48, 50, 52, 54, 56, 60, 62, 64, 66, 68, 70, 72, 76, 78, 80, 84, 88, 90, 92, 96, 99, 100, 102, 104, 105, 108, 110, 112, 114, 116, 120, 124, 126, 128, 132, 135, 136, 138, 140, 144, 148, 150, 152, 156, 160, 162, 164, 165, 168, 172, 174, 176, 180, 184, 186, 188, 190, 192, 196, 198, 200, 204, 208, 210, 212, 216, 220, 222, 224, 225, 228, 231, 232, 234, 236, 240, 244, 246, 248, 250.

| m | Hodge classes | orbits | dark orbits | new | status |
|---:|---:|---:|---:|---:|---|
| 32 | 727,201 | 196 | 1 | 1 | aoki87 |
| 33 | 557,600 | 104 | 1 | 1 | kang16 |
| 36 | 1,923,971 | 574 | 8 | 8 | aoki00 |
| 42 | 5,661,851 | 1030 | 1 | 1 | aoki00 |
| 44 | 1,843,141 | 342 | 1 | 1 | kang16 |
| 45 | 1,543,040 | 245 | 1 | 1 | aoki00 |
| 48 | 3,911,651 | 959 | 12 | 12 | aoki00 |
| 50 | 2,639,041 | 397 | 2 | 2 | aoki00 |
| 52 | 2,925,981 | 444 | 1 | 1 | kang16 |
| 54 | 4,314,491 | 719 | 18 | 18 | aoki00 |
| 56 | 3,902,701 | 651 | 7 | 7 | aoki00 |
| 60 | 16,107,791 | 2794 | 8 | 8 | aoki00 |

**Comparison with the published census.** The published table gives fourfold orbits for odd $`m \le 199`$. Its "decomposable" is our `linear` plus `dec`, "quasi-decomposable" is `p2`, "star-split" is `zsplit`, "Aoki standard" is `std`, and the rest is `dark`. Every cell matches:

| m | orbits | decomposable | quasi-dec. | star-split | standard | beyond |
|---:|---:|---:|---:|---:|---:|---:|
| 33 | 104 | 102 | 1 | 0 | 0 | 1 |
| 39 | 140 | 137 | 1 | 2 | 0 | 0 |
| 45 | 245 | 237 | 6 | 0 | 1 | 1 |
| 99 | 825 | 822 | 2 | 0 | 0 | 1 |
| 105 | 1286 | 1276 | 6 | 0 | 2 | 2 |
| 135 | 1767 | 1756 | 8 | 0 | 2 | 1 |
| 165 | 2743 | 2736 | 4 | 0 | 2 | 1 |
| 195 | 3715 | 3707 | 4 | 2 | 2 | 0 |

Over all odd $`m \le 199`$ the census finds 7 orbits beyond the classical constructions, matching the published count. Three of them are pullbacks:

| m | character | from | Hodge classes |
|---:|---|---:|---:|
| 33 | 1,4,16,22,25,31 | 33 | 2,880 |
| 45 | 1,19,20,28,30,37 | 45 | 4,320 |
| 99 | 3,12,48,66,75,93 | 33 | 2,880 |
| 105 | 1,22,43,64,90,95 | 105 | 8,640 |
| 105 | 3,24,50,66,85,87 | 105 | 4,320 |
| 135 | 3,57,60,84,90,111 | 45 | 4,320 |
| 165 | 5,20,80,110,125,155 | 33 | 2,880 |

## E3. Sixfolds

Of the 99 sixfolds with $`m \le 100`$, 68 have no dark orbits. Nine of those degrees are covered by none of the results we cite, and the spot checks add one more (degree 121 is a prime power, so Aoki already covers it):

| m | Hodge classes | orbits | linear orbits | std orbits | status |
|---:|---:|---:|---:|---:|---|
| 51 | 766,595,830 | 1553 | 1339 | 0 | classical |
| 65 | 1,616,292,160 | 2260 | 2247 | 0 | classical |
| 69 | 2,536,853,620 | 3483 | 3107 | 0 | classical |
| 77 | 3,235,077,580 | 3427 | 3426 | 1 | classical |
| 85 | 4,889,433,780 | 4770 | 4753 | 0 | classical |
| 87 | 6,350,420,650 | 6588 | 6005 | 0 | classical |
| 91 | 6,441,783,390 | 5475 | 5474 | 1 | classical |
| 93 | 8,270,000,620 | 7928 | 7266 | 0 | classical |
| 95 | 7,719,100,690 | 6517 | 6498 | 0 | classical |
| 121 | 20,704,685,400 | 10843 | 10843 | 0 | classical |
| 143 | 40,916,523,970 | 19270 | 19270 | 0 | classical |

The orbits that are neither linear nor standard in these rows are joins and completed joins.

Uncovered and lifted sixfolds up to $`m = 100`$:

| m | dark orbits | new | deep | uncovered | status |
|---:|---:|---:|---:|---:|---|
| 44 | 24 | 24 | 7 | 7 | uncovered |
| 52 | 28 | 28 | 8 | 8 | uncovered |
| 66 | 920 | 914 | 127 | 126 | uncovered |
| 68 | 24 | 24 | 1 | 1 | uncovered |
| 70 | 262 | 261 | 118 | 117 | uncovered |
| 76 | 30 | 30 | 1 | 1 | uncovered |
| 78 | 1875 | 1875 | 201 | 201 | uncovered |
| 88 | 63 | 39 | 14 | 14 | uncovered |
| 92 | 36 | 36 | 1 | 1 | uncovered |
| 99 | 11 | 5 | 1 | 0 | lifted |

At $`m = 99`$ the one deep orbit, `3,12,39,45,57,66,84,90`, is pulled back from degree 33.

## E4. Eightfolds and degree 51

Of the 51 eightfolds with $`m \le 52`$, 39 have no dark orbits. The dark ones:

| m | Hodge classes | dark orbits | new | deep | uncovered | status |
|---:|---:|---:|---:|---:|---:|---|
| 32 | 91,647,462,361 | 33 | 33 | 0 | 0 | aoki87 |
| 33 | 45,774,997,632 | 63 | 63 | 13 | 13 | prior |
| 35 | 35,208,537,084 | 18 | 18 | 18 | 18 | prior |
| 36 | 626,128,503,085 | 744 | 744 | 0 | 0 | aoki00 |
| 40 | 574,100,020,009 | 149 | 149 | 149 | 149 | aoki00 |
| 42 | 3,581,748,040,321 | 24 | 24 | 0 | 0 | aoki00 |
| 44 | 489,923,843,593 | 343 | 343 | 187 | 187 | uncovered |
| 45 | 276,106,615,344 | 186 | 186 | 71 | 71 | aoki00 |
| 48 | 2,271,360,843,697 | 2824 | 2824 | 219 | 219 | aoki00 |
| 50 | 987,850,629,649 | 2325 | 2325 | 816 | 816 | aoki00 |
| 51 | 374,110,789,500 | 1 | 1 | 1 | 1 | uncovered |
| 52 | 1,059,983,073,241 | 500 | 500 | 272 | 272 | uncovered |

Degree 51 in every dimension the census reaches:

| n | primitive classes | Hodge classes | orbits | dark orbits | status |
|---:|---:|---:|---:|---:|---|
| 2 | 122,550 | 7,734 | 26 | 0 | lefschetz |
| 4 | 306,372,550 | 2,040,980 | 217 | 0 | classical |
| 6 | 765,931,372,550 | 766,595,830 | 1553 | 0 | classical |
| 8 | 1,914,828,431,372,550 | 374,110,789,500 | 9529 | 1 | uncovered |

The single dark orbit on $`X^8_{51}`$ is `1,4,7,19,24,34,37,40,43,46`. It spans 116,121,600 Hodge classes, is new at degree 51, and stays dark when Kang's theorem carries the fourfold pieces. `./sepia check 51 1,4,7,19,24,34,37,40,43,46` prints its $`|ta|`$ table.

## E5. The small-prime rule

For every degree in the tables whose prime factors all exceed $`n+1`$, linear subspaces carry every Hodge class: 99 surface degrees (Shioda's theorem), 65 fourfold degrees up to 250 (49, 77, 91, 119, 121, 133, 143, 161, 169, 187, 203, 209, 217, 221, 247 and the primes), 21 sixfold degrees up to 100 (all prime) and 11 eightfold degrees up to 52 (all prime). The sixfold spot checks at 121 and 143 test composite degrees and pass: there every Hodge class is linear. `figures/small-primes.svg` draws the comparison and counts the overlaps, which is 0.

## Validation

`./sepia selftest` and the app's selftest (key S) run the same 209 checks:

- brute force over all ordered characters equals the census for $`3 \le m \le 9`$, $`n = 2, 4`$ (14 checks);
- $`h^{1,1}_{\mathrm{prim}} = 19`$ and $`h^{2,0} = 1`$ for the quartic K3, $`h^{3,1} = 426`$ and $`h^{2,2}_{\mathrm{prim}} = 1751`$ for the sextic fourfold;
- the Hodge numbers add up to $`((m-1)^{n+2} + (m-1))/m`$ for $`m \le 12`$, $`n = 2, 4`$ and for $`X^8_{1999}`$ (in 128-bit arithmetic);
- Picard numbers 2, 7, 20, 37, 86, 176 for $`m = 2,3,4,5,6,8`$;
- the totals of the published per-type table for $`m = 6, 8, 10, 12, 14, 15, 18, 20, 21, 24`$;
- for every $`m \le 60`$: lines span rank $`3(m-1)(m-2) + 1 + [m \text{ even}]`$, and they span the whole Néron–Severi group exactly when $`\gcd(m,6) = 1`$ or $`m \le 4`$ [Shi81];
- the published census at $`m = 33, 39, 45, 99, 105`$, all six columns;
- the sixfold of degree 33 has 6 dark orbits, one of them deep;
- the witness 1,4,16,22,25,31 is a Hodge character and dark.

`node tools/crosscheck.js` runs the JavaScript engine from `sepia.html` and the C program on 18 varieties, $`(m,n)`$ = (12,2), (30,2), (33,4), (36,4), (45,4), (60,4), (105,4), (120,4), (33,6), (40,6), (44,6), (51,6), (65,6), (77,6), (99,6), (24,8), (35,8) and (51,8), and they agree in all 21 columns.

**Timing** (one core, C): $`X^4_{200}`$ takes about 1 second, $`X^6_{100}`$ about 8, $`X^6_{143}`$ about 70, $`X^8_{51}`$ about 3. The browser engine is roughly four times slower; the app caps the degree per dimension so a single variety stays under about 20 seconds.

## Caveats

- **"Dark" depends on the constructions implemented.** It means "not carried by linear subspaces, Shioda's joins or Aoki's standard cycles", not "not known to be algebraic". Kang's theorem makes every fourfold class algebraic; deeper methods such as level lifting, Aoki's lattice calculus, explicit sheaves and published length bounds carry many dark orbits.
- **"Uncovered" is relative to the results we cite.** We may have missed a paper, and methods we did not implement may settle some uncovered degrees.
- **The literature disagrees on fourfolds.** Kang states the Hodge conjecture for all Fermat fourfolds [Kan16]; separate results establish individual degrees, while other results rely on Kang's theorem. The census does not depend on Kang except for the `deep` flag and the `kang16` status.
- **Computer-assisted.** The new sixfold cases rest on this code being right. The selftest and the agreement with published tables are the evidence; an independent implementation would be the real check.
