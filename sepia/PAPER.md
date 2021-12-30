# Dark charges: the Hodge conjecture as a completeness hypothesis

**Jason Haimerl** · December 2021 · v0.1

> **Status.** A hypothesis, a dictionary and a computation, not a proof of the Hodge conjecture. The conditional statement and its model cases are in [PROOF.md](PROOF.md). The computation is real and reproducible: `make data` regenerates every number here, and the census checks itself against published tables and a brute force before it is trusted.

## Abstract

Quantum gravity is expected to be *complete*: every charge the theory allows is carried by some physical object [Pol03, BS11]. We read the Hodge conjecture as the same statement for B-branes. The allowed charges are the rational Hodge classes, the objects are complexes of coherent sheaves, and "carried" means "is the Chern character of one". Under this reading, three classic ways the conjecture's stronger forms fail match three known ways completeness fails in physics. Kollár's integral counterexamples are the sublattice phenomenon of the weak gravity conjecture. Atiyah and Hirzebruch's torsion counterexamples are the statement that brane charge lives in K-theory. Voisin's Kähler counterexample is a field theory without gravity. To test the picture we built `sepia`, a census of Hodge classes on Fermat varieties that sorts each one by the cheapest classical construction that carries it. The classes nothing simple carries are the **dark charges**. The census reproduces published counts exactly, and it finds ten Fermat sixfolds (degrees 51, 65, 69, 77, 85, 87, 91, 93, 95 and 143) where classical constructions already prove the Hodge conjecture and which we found in no paper. On the degree-51 eightfold it finds exactly one dark orbit, the place where the classical constructions stop.

## 1. Introduction

The Hodge conjecture asks whether every rational cohomology class of Hodge type $`(p,p)`$ on a smooth projective variety is a rational combination of classes of subvarieties [Hod50, Del06]. It is known for divisors (Lefschetz), for a long list of special varieties, and in many Fermat and abelian cases [Lew99, dS21b]; it is open in general, and its integral version is false [AH62, Kol92].

String theory has a principle that sounds the same. Polchinski proposed that in a consistent theory of quantum gravity every charge consistent with Dirac quantization is realized by some state [Pol03]. The idea is now tied to the absence of global symmetries [BS11, HO21] and has been made precise in gauge theories: completeness of the spectrum is equivalent to the absence of certain generalized symmetries [RS20, HMMRRV21].

On a Calabi–Yau compactification of type II string theory the B-branes are complexes of coherent sheaves, their RR charges are Chern characters [MM97, Wit98], and supersymmetry restricts the charges to Hodge classes. Completeness for B-branes then reads: every Hodge class is (a multiple of) the Chern character of a brane. By Lemma 1 of PROOF.md that is exactly the Hodge conjecture. We do not claim string theory proves anything about general varieties. The point of the reading is what it predicts about the structure of the problem, and those predictions can be checked.

This paper does three things.

1. **Dictionary** (Section 2). Each known failure of a strengthened Hodge conjecture matches a known failure of a strengthened completeness principle.
2. **Census** (Sections 3 to 5). On Fermat varieties, the Gepner points of string theory, we count the Hodge classes and sort them by what carries them: linear subspaces (the permutation branes of the Gepner model), Shioda's joins, and Aoki's standard cycles. What is left is dark.
3. **Results** (Section 5). Ten sixfolds where the Hodge conjecture follows from classical constructions alone; the single dark orbit on the degree-51 eightfold; a small-prime pattern in where dark charges occur; and an exact reproduction of the published fourfold census.

## 2. The dictionary

| Physics | Hodge theory | Where |
|---|---|---|
| charge lattice | $`H^{\mathrm{ev}}(X,\mathbb{Z})`$, refined to K-theory | PROOF §1, §4 |
| B-brane | object of $`D^b\mathrm{Coh}(X)`$ | PROOF Lemma 1 |
| BPS brane | complex subvariety (calibrated by $`\omega^p/p!`$); semistable object | PROOF Axiom B |
| antibrane | shift $`E[1]`$, so negative coefficients are allowed | PROOF Lemma 1 |
| charge allowed by supersymmetry | Hodge class | PROOF §1 |
| completeness hypothesis | Hodge conjecture | PROOF Theorem A |
| lattice WGC fails, sublattice WGC survives [HRR16, HRR17] | integral Hodge fails, rational survives [Kol92] | PROOF Prop. Z |
| charge lives in K-theory; Freed–Witten anomaly [MM97, Wit98, FW99, MMS01] | torsion classes with $`d_3 = \mathrm{Sq}^3 \ne 0`$ are not algebraic [AH62, Tot97] | PROOF Prop. T |
| no global symmetries [BS11, HO21, HMMRRV21] | Hodge group equals Lefschetz group [Mur84, Mil99] | PROOF Theorem L |
| field theory without gravity may be incomplete | non-projective Kähler counterexample [Voi02b] | PROOF Prop. V |
| BPS bound states on K3 for every $`v^2 \ge -2`$ | stable sheaves exist for every Mukai vector with $`v^2 \ge -2`$ [Muk87, Yos01] | PROOF Theorem K |
| supersymmetric $`G_4`$ flux on a CY fourfold is $`(2,2)`$ [BB96, GVW00] | Hodge classes on the Fermat sextic fourfold | §7 |
| finitely many flux vacua [AD04] | Hodge loci are algebraic [CDK95, BKT20] | §7 |
| Gepner point; permutation branes [Gep88, Rec03, BG05, ERR06] | Fermat variety; linear subspaces | §3 |
| RR charges missed by tensor-product and permutation branes [CFG06] | dark characters | §4 |

Two rows deserve a sentence. **Sublattice.** In Kollár's examples every curve on a very general hypersurface in $`\mathbb{P}^4`$ of degree divisible by $`p^3`$ has degree divisible by $`p`$, so the degree-one integral Hodge class is carried by nothing while $`p`$ times it is carried: completeness on a finite-index sublattice, which is what Heidenreich, Reece and Rudelius found for superextremal states. **No gravity.** Voisin's complex tori are Kähler but not projective, and every coherent sheaf on them has $`c_2 = 0`$, so a nonzero Hodge class of degree 4 has no carrier at all [Voi02b]. In the dictionary the polarization plays the part of gravity, and completeness is a property of gravitational theories, not of field theories [BS11].

## 3. Fermat varieties are Gepner points

Let $`X^n_m \subset \mathbb{P}^{n+1}`$ be the Fermat variety $`x_0^m + \dots + x_{n+1}^m = 0`$, $`n`$ even. Its primitive middle cohomology splits into lines $`V(a)`$, one per character $`a = (a_0,\dots,a_{n+1})`$ with entries in $`1,\dots,m-1`$ summing to a multiple of $`m`$. With $`|a| = \frac1m \sum a_i`$, the line $`V(a)`$ has type $`(n+1-|a|,\,|a|-1)`$, and the Galois orbit of $`a`$ spans rational Hodge classes exactly when $`|ta| = n/2+1`$ for every unit $`t \bmod m`$ [Shi79, Ran81].

In physics the same polynomial $`W = \sum x_i^m`$ is a Landau–Ginzburg model, a tensor product of $`N=2`$ minimal models, and at $`m = n+2`$ its orbifold is the Gepner model of the Calabi–Yau hypersurface [Gep88]. Its B-branes are matrix factorizations of $`W`$ [KL03], which Orlov relates to $`D^b\mathrm{Coh}(X^n_m)`$ in every degree [Orl09]. The factorization $`x_i^m + x_j^m = \prod_{\eta^m=-1}(x_i - \eta x_j)`$ gives the permutation branes [Rec03, BG05]; pairing up all the variables this way gives the linear subspaces $`x_{i_1} = \eta_1 x_{j_1},\ x_{i_2} = \eta_2 x_{j_2},\ \dots`$ of $`X^n_m`$. Enger, Recknagel and Roggenkamp observed that all known rational boundary states of Gepner models can be regarded as permutation branes [ERR06]. Caviezel, Fredenhagen and Gaberdiel then showed that the RR charges of A-type Gepner models are not all carried by tensor-product and permutation branes, and that generalized permutation branes are needed for the rest [CFG06]. That is the physics version of what we count: on the math side the linear subspaces do not span the Hodge classes once $`m`$ has small prime factors [Shi81, AS83], and the classes they miss are where the work is.

## 4. The census

`sepia` enumerates the Hodge characters of $`X^n_m`$ as sorted multisets (with a few units used as cheap filters before the full test), groups them into Galois orbits, and sorts each orbit by the first construction below that carries it. Each construction comes with a theorem that its classes are algebraic (PROOF.md §6):

| carrier | what the character looks like | why it is algebraic |
|---|---|---|
| **linear** | entries pair up as $`x, m-x`$ | linear subspaces [Shi79, Ran81] |
| **join** | splits into two smaller Hodge characters, each carried | Shioda's inductive structure [Shi79, SK79] |
| **completed join** | splits into odd parts with sums $`s, -s`$; adding $`-s`$ and $`s`$ gives carried characters | the same, second form |
| **curve product** | fourfolds: two triples each summing to $`0 \bmod m`$ | divisors on a product of Fermat curves; Lefschetz (1,1) |
| **standard** | $`x, x+d, \dots, x+(p-1)d, m-px`$ for an odd prime $`p = n+1`$ dividing $`m`$, $`d = m/p`$ | Aoki's standard cycles [Aok87] |
| **dark** | none of the above | deeper arguments, or not known |

Pieces of length 2 and 4 (points and surfaces) always count as carried, by the Lefschetz (1,1) theorem. In dimension 6 and 8 a dark orbit is **deep** if it stays dark when Kang's theorem for Fermat fourfolds [Kan16] is allowed to carry its fourfold pieces, and **uncovered** if in addition it is new at its degree or pulled back from a degree no cited result covers.

**Validation.** Before any number below was used, the census passed 209 checks, run identically by the C program and by the browser app:

- an independent brute force over all ordered characters for $`3 \le m \le 9`$ and $`n = 2, 4`$;
- Hodge numbers of the quartic K3 and the sextic fourfold ($`h^{3,1} = 426`$, $`h^{2,2}_{\mathrm{prim}} = 1751`$) and the dimension formula up to $`X^8_{1999}`$;
- Picard numbers of Fermat surfaces, $`\rho = 2, 7, 20, 37, 86, 176`$ for $`m = 2,3,4,5,6,8`$ [Shi81, Bea14];
- Shioda's theorem that lines span the Néron–Severi group exactly when $`\gcd(m,6) = 1`$ or $`m \le 4`$, and his count $`3(m-1)(m-2) + 1 + [m \text{ even}]`$ of the rank they span, for every $`m \le 60`$ [Shi81, SSvL10, Deg15];
- the totals of the published per-type table for ten degrees;
- the fourfold orbit census at $`m = 33, 39, 45, 99, 105`$, in all six of its columns (orbits, decomposable, quasi-decomposable, star-split, Aoki standard, beyond).

Outside the selftest, the census also matches the published table at $`m = 135, 165, 195`$, and over all odd $`m \le 199`$ it finds exactly the 7 orbits listed as lying beyond the classical machinery. At $`m = 33`$ its single dark orbit is the witness $`(1,4,16,22,25,31)`$. At $`m = 12`$ the published per-type table sums to 643 Hodge characters, which is what the census and the brute force find; the paper's text says 642, apparently a typo, and the Picard number of the degree-12 Fermat surface is 644.

## 5. Results

### 5.1 Surfaces ($`n = 2`$, $`m \le 300`$)

Every Hodge class on a surface is algebraic, so here "dark" only means "not carried by lines or by Aoki's 3-standard curves". Dark classes occur at 164 of the 299 degrees, always with 2 or 3 dividing $`m`$, as Shioda's theorem requires. The Picard numbers run from 2 to $`\rho(X^2_{300}) = 284{,}756`$. At $`m = 30`$, 53% of the Hodge classes are dark, the largest share in the table.

### 5.2 Fourfolds ($`n = 4`$, $`m \le 250`$)

The census sorts 249 fourfolds. At 163 degrees the classical constructions carry everything. Dark classes first appear at $`m = 32`$ and $`m = 33`$ and occur at 86 degrees in all, 1,358 orbits of which 774 are new at their degree; the rest are pulled back from smaller degrees, such as the orbit at $`m = 99`$ pulled back from the witness at 33. Dark charges stay thin: the largest dark share is 5.4% of the Hodge classes, at $`m = 54`$. Every one of the 86 degrees is divisible by 2 or 3. Aoki's standard cycles account for the factor 5: without them the degrees 25, 35, 55 and so on would also be dark.

Kang's theorem states the Hodge conjecture for every Fermat fourfold [Kan16], and the census does not change that. What it adds is a map of where the cheap constructions run out, and an independent check of the published fourfold census.

### 5.3 Sixfolds and eightfolds

For $`n = 6`$ and $`m \le 100`$, 68 degrees have no dark classes. Nine of them are covered by none of the prior results (Shioda for $`m \le 20`$, Aoki's prime powers and degree forms [Aok87, Aok00], and results covering every dimension below degree 65 except 44, 51 and 52):

```math
m \in \{51,\ 65,\ 69,\ 77,\ 85,\ 87,\ 91,\ 93,\ 95\}.
```

So the Hodge conjecture holds for these nine Fermat sixfolds by Shioda's constructions, Aoki's standard cycles and the Lefschetz (1,1) theorem (PROOF.md, Theorem F). A spot check adds a tenth: on $`X^6_{143}`$ linear subspaces alone carry all 40,916,523,970 Hodge classes. We found no statement of these cases in print. Nine other degrees up to 100 are uncovered: 44, 52, 66, 68, 70, 76, 78, 88 and 92 have deep dark orbits that are new at their degree. At $`m = 99`$ the one deep orbit is pulled back from degree 33, which is covered by prior work.

For $`n = 8`$ and $`m \le 52`$, three degrees are uncovered: 44, 51 and 52, the same three left open by prior work. At 44 and 52 there are hundreds of deep orbits. At 51 there is exactly one:

```math
X^8_{51}:\quad a = (1, 4, 7, 19, 24, 34, 37, 40, 43, 46),
```

which spans 116,121,600 of the 374,110,789,500 Hodge classes. For $`n = 2, 4, 6`$ the degree-51 Fermat variety has no dark classes at all. So the obstruction at degree 51 first appears in dimension 8, in a single Galois orbit. The progressions $`1, 4, 7`$ and $`34, 37, 40, 43, 46`$ have step $`3 = 51/17`$, pieces of a 17-standard character, which suggests where to look for a carrier.

### 5.4 Where dark charges live

![Where the dark classes are](figures/dark-map.svg)

*Figure 1. Each cell is a Fermat variety $`X^n_m`$. Pink: dark classes. Purple: deep classes. Outlined: the Hodge conjecture holds there and we found no published statement of it.*

![Dark classes need a small prime](figures/small-primes.svg)

*Figure 2. Top strip of each pair: degrees whose Fermat variety has dark classes. Bottom strip: degrees with no prime factor at most $`n+1`$. The figure counts the degrees where the two coincide; the count is 0.*

The data suggest a sharper statement (Observation S in PROOF.md): **if every prime factor of $`m`$ exceeds $`n+1`$, linear subspaces carry every Hodge class of $`X^n_m`$.** For surfaces this is Shioda's theorem. It holds for all 65 such fourfold degrees up to 250, including composites like 49, 77, 91, 121, 143 and 247, and for the sixfolds of degree 121 and 143, which we computed to test it. So dark classes need a prime $`p \le n+1`$ dividing $`m`$. For $`n = 2`$ and $`n = 4`$ the primes 2 and 3 already suffice; for $`n = 6`$ and $`n = 8`$ the degree $`35 = 5\cdot 7`$ has dark classes too. A plausible mechanism: Aoki's $`p`$-standard characters have length $`p+1`$, so the prime $`p`$ first contributes building blocks in dimension $`p-1`$, and the classes that resist the elementary joins are made from such blocks. We did not find the general statement in the sources we read; it may well be known.

## 6. The failures line up

The integral Hodge conjecture fails in three different ways, and each has a physics twin.

- **Finite index.** Kollár's hypersurfaces carry the integral class $`p\alpha`$ but not $`\alpha`$ [Kol92], and later examples include threefolds of Kodaira dimension zero [BO20] and the unramified-cohomology obstructions of Colliot-Thélène and Voisin [CTV12]. The weak gravity conjecture went through the same correction: the lattice version is false, the sublattice version is the one in use [HRR16, HRR17].
- **K-theory.** Algebraic classes lift to K-theory, so torsion classes with a nonzero Atiyah–Hirzebruch differential are not algebraic [AH62, Tot97, SV05]. Brane charge is K-theoretic, and wrapping a cycle whose class does not lift is anomalous [MM97, Wit98, FW99, MMS01, ES06]. The integral Hodge conjecture for categories is naturally stated in topological K-theory for this reason [Bla16].
- **No polarization.** On non-projective Kähler tori the conjecture fails outright [Voi02b]: no gravity, no completeness.

A useful consequence: any proof strategy that would also apply to compact Kähler manifolds, or that would give integral classes in cohomology rather than in K-theory up to finite index, proves something false.

## 7. Where completeness is already a theorem: building branes

Most of the recent proofs we looked at work by building an object whose charge is the class in question, which is what Axiom C asks for.

- **K3 and abelian surfaces.** Stable sheaves exist for every Mukai vector with $`v^2 \ge -2`$ [Muk87, Kul90, Yos99, Yos01], the D0-D2-D4 bound states. The integral K-theoretic statement also holds for two-dimensional Calabi–Yau categories, including Kuznetsov components of cubic fourfolds, using stability conditions in families [BLMNPS21]; the integral Hodge conjecture for cubic fourfolds was first proved by Voisin [Voi07].
- **Abelian varieties.** When the Hodge group equals the Lefschetz group, divisors carry everything (Theorem L) [Mur84, Mil99]. The exceptional Weil classes [Wei77, Del82] are carried by secant sheaves on every abelian fourfold of Weil type, giving the conjecture for abelian varieties of dimension at most five [MZ99]; a separate route is known for discriminant 1.
- **Fermat fourfolds.** Kang proves all degrees by a coniveau argument [Kan16]. The degree-33 witness is carried by an explicit coherent sheaf, with its Chern character computed through matrix factorizations; it can also be carried by pulling back from degree 66.

On the physics side, the flux story fits the same frame. A supersymmetric $`G_4`$ flux on a Calabi–Yau fourfold must be a $`(2,2)`$ Hodge class [BB96, GVW00], quantized with a shift by half the second Chern class [Wit97]. The Fermat sextic fourfold, which in our table is $`X^4_6`$, has 1,751 primitive $`(2,2)`$ classes, all of which are Hodge classes. Finiteness of flux vacua [AD04] has its counterpart in the algebraicity of Hodge loci [CDK95, BKT20] and the finiteness of self-dual classes; the tadpole problem [BBGL21] asks how many of those classes a bounded flux can switch on.

## 8. Predictions and falsifiers

1. **Small primes.** A Fermat variety $`X^n_m`$ whose degree has no prime factor at most $`n+1`$, with a Hodge class that linear subspaces do not carry, falsifies Observation S. The cases $`n = 6`$, $`m = 121`$ and $`143`$ passed. The next cheapest tests are $`n = 6`$ with $`m = 169, 187, 209, 221`$ and $`n = 8`$ with $`m = 121`$.
2. **Every dark charge gets lit.** The completeness reading predicts that the uncovered orbits (Section 5.3), above all the single orbit on $`X^8_{51}`$, carry algebraic classes. A non-algebraic Hodge class on any of them would be a counterexample to the Hodge conjecture.
3. **Thin dark sector.** The largest dark share we saw is 5.4% on fourfolds and 13% on sixfolds. If dark shares grow toward 1 along some family of degrees, the picture of "a few heavy branes beyond the simple ones" is wrong.

## 9. Related work

The integral Hodge conjecture for categories is the closest mathematical form of the completeness reading, and Blanc's topological K-theory supplies its charge lattice [Bla16]. Work on the Fermat sextic connects Hodge cycles to M-theory flux, and work on self-dual Hodge classes connects to flux vacua. The Fermat census follows Shioda [Shi79, Shi81], Ran [Ran81], Aoki and Shioda [AS83, Aok83, Aok87, Aok00], Degtyarev and Shimada [Deg15, DS16], Movasati and Villaflor [MV18, AMV19, Mov21], and da Silva [dS21], alongside recent work on Fermat Hodge orbits and explicit cycle constructions. On the physics side we lean on Polchinski [Pol03], Banks and Seiberg [BS11], Harlow and Ooguri [HO21], the completeness and symmetry papers [RS20, HMMRRV21], the weak gravity literature [AMNV07, HRR16, HRR17], and the K-theory of D-brane charge [MM97, Wit98, FW99, MMS01, DMW02, ES06].

## 10. Conclusion

Read as a completeness hypothesis, the Hodge conjecture inherits a structure: integral statements need finite index and K-theory, the polarization matters, and proofs proceed by building branes. The Fermat census makes the picture concrete. It reproduces the published fourfold census exactly, proves ten sixfold cases we could not find in print, and reduces the degree-51 problem through dimension 8 to one orbit. The dark charges are few, they need small primes, and every one examined so far has eventually been carried by something. The rest is a construction problem.

## Software and data

- `src/sepia.c`: the census, one C file with no dependencies. `make test` runs the selftest (209 checks) and `make data` regenerates every table in about fifteen minutes.
- `sepia.html`: the same engine in a single-file browser app, with a Hodge diamond, the census by carrier, a dark-orbit browser, an inspector for any character, a chart across degrees, and a plain-text mode for agents (`?out=text`).
- `data/`: the census tables for $`n = 2, 4, 6, 8`$, the lists of dark orbits and the two sixfold spot checks; EXPERIMENTS.md describes every column.

## Acknowledgments

All computations are reproducible from this repository.

## References

- [AD04] S. Ashok, M. R. Douglas, Counting flux vacua, JHEP 01 (2004) 060, arXiv:hep-th/0307049.
- [AH62] M. F. Atiyah, F. Hirzebruch, Analytic cycles on complex manifolds, Topology 1 (1962) 25–45.
- [AMNV07] N. Arkani-Hamed, L. Motl, A. Nicolis, C. Vafa, The string landscape, black holes and gravity as the weakest force, JHEP 06 (2007) 060, arXiv:hep-th/0601001.
- [AMV19] E. Aljovin, H. Movasati, R. Villaflor Loyola, Integral Hodge conjecture for Fermat varieties, J. Symbolic Comput. 95 (2019).
- [Aok83] N. Aoki, On some arithmetic problems related to the Hodge cycles on the Fermat varieties, Math. Ann. 266 (1983) 23–54.
- [Aok87] N. Aoki, Some new algebraic cycles on Fermat varieties, J. Math. Soc. Japan 39 (1987) 385–396.
- [Aok00] N. Aoki, Some remarks on the Hodge conjecture for abelian varieties of Fermat type, Comment. Math. Univ. St. Pauli 49 (2000) 177–194.
- [AS83] N. Aoki, T. Shioda, Generators of the Néron–Severi group of a Fermat surface, in Arithmetic and Geometry I, Progr. Math. 35, Birkhäuser (1983) 1–12.
- [BB96] K. Becker, M. Becker, M-theory on eight-manifolds, Nucl. Phys. B 477 (1996) 155–167, arXiv:hep-th/9605053.
- [BBGL21] I. Bena, J. Blåbäck, M. Graña, S. Lüst, The tadpole problem, JHEP 03 (2021) 197, arXiv:2010.10519.
- [Bea14] A. Beauville, Some surfaces with maximal Picard number, J. Éc. polytech. Math. 1 (2014) 101–116, arXiv:1310.3402.
- [BG05] I. Brunner, M. R. Gaberdiel, Matrix factorisations and permutation branes, JHEP 07 (2005) 012, arXiv:hep-th/0503207.
- [BKT20] B. Bakker, B. Klingler, J. Tsimerman, Tame topology of arithmetic quotients and algebraicity of Hodge loci, J. Amer. Math. Soc. 33 (2020) 917–939.
- [Bla16] A. Blanc, Topological K-theory of complex noncommutative spaces, Compositio Math. 152 (2016) 489–555.
- [BLMNPS21] A. Bayer, M. Lahoz, E. Macrì, H. Nuer, A. Perry, P. Stellari, Stability conditions in families, Publ. Math. IHÉS 133 (2021) 157–325.
- [BO20] O. Benoist, J. C. Ottem, Failure of the integral Hodge conjecture for threefolds of Kodaira dimension zero, Comment. Math. Helv. 95 (2020) 27–35.
- [Bri07] T. Bridgeland, Stability conditions on triangulated categories, Ann. of Math. 166 (2007) 317–345.
- [Bri08] T. Bridgeland, Stability conditions on K3 surfaces, Duke Math. J. 141 (2008) 241–291.
- [BS11] T. Banks, N. Seiberg, Symmetries and strings in field theory and gravity, Phys. Rev. D 83 (2011) 084019, arXiv:1011.5120.
- [CDK95] E. Cattani, P. Deligne, A. Kaplan, On the locus of Hodge classes, J. Amer. Math. Soc. 8 (1995) 483–506.
- [CFG06] C. Caviezel, S. Fredenhagen, M. R. Gaberdiel, The RR charges of A-type Gepner models, JHEP 01 (2006) 111, arXiv:hep-th/0511078.
- [CTV12] J.-L. Colliot-Thélène, C. Voisin, Cohomologie non ramifiée et conjecture de Hodge entière, Duke Math. J. 161 (2012) 735–801.
- [Deg15] A. Degtyarev, Lines generate the Picard groups of certain Fermat surfaces, J. Number Theory 147 (2015) 454–477.
- [Del82] P. Deligne (notes by J. S. Milne), Hodge cycles on abelian varieties, in Hodge Cycles, Motives, and Shimura Varieties, LNM 900, Springer (1982) 9–100.
- [Del06] P. Deligne, The Hodge conjecture, in The Millennium Prize Problems, Clay Math. Inst. (2006) 45–53.
- [DMW02] E. Diaconescu, G. Moore, E. Witten, E8 gauge theory, and a derivation of K-theory from M-theory, Adv. Theor. Math. Phys. 6 (2002) 1031–1134, arXiv:hep-th/0005090.
- [DS16] A. Degtyarev, I. Shimada, On the topology of projective subspaces in complex Fermat varieties, J. Math. Soc. Japan 68 (2016) 975–996.
- [dS21] G. da Silva Jr., Notes on the Hodge conjecture for Fermat varieties, Exp. Results 2 (2021) e22, arXiv:2101.04739.
- [dS21b] G. da Silva Jr., Known cases of the Hodge conjecture, arXiv:2105.04695 (2021).
- [ERR06] H. Enger, A. Recknagel, D. Roggenkamp, Permutation branes and linear matrix factorisations, JHEP 01 (2006) 087, arXiv:hep-th/0508053.
- [ES06] J. Evslin, H. Sati, Can D-branes wrap nonrepresentable cycles?, JHEP 10 (2006) 050, arXiv:hep-th/0607045.
- [Ful98] W. Fulton, Intersection Theory, 2nd ed., Springer (1998).
- [FW99] D. S. Freed, E. Witten, Anomalies in string theory with D-branes, Asian J. Math. 3 (1999) 819–851, arXiv:hep-th/9907189.
- [Gep88] D. Gepner, Space-time supersymmetry in compactified string theory and superconformal models, Nucl. Phys. B 296 (1988) 757–778.
- [GVW00] S. Gukov, C. Vafa, E. Witten, CFT's from Calabi–Yau four-folds, Nucl. Phys. B 584 (2000) 69–108, arXiv:hep-th/9906070.
- [HMMRRV21] B. Heidenreich, J. McNamara, M. Montero, M. Reece, T. Rudelius, I. Valenzuela, Non-invertible global symmetries and completeness of the spectrum, JHEP 09 (2021) 203, arXiv:2104.07036.
- [HO21] D. Harlow, H. Ooguri, Symmetries in quantum field theory and quantum gravity, Commun. Math. Phys. 383 (2021) 1669–1804, arXiv:1810.05338.
- [Hod50] W. V. D. Hodge, The topological invariants of algebraic varieties, Proc. ICM 1950, Vol. 1, 182–192.
- [HRR16] B. Heidenreich, M. Reece, T. Rudelius, Sharpening the weak gravity conjecture with dimensional reduction, JHEP 02 (2016) 140, arXiv:1509.06374.
- [HRR17] B. Heidenreich, M. Reece, T. Rudelius, Evidence for a sublattice weak gravity conjecture, JHEP 08 (2017) 025, arXiv:1606.08437.
- [Huy16] D. Huybrechts, Lectures on K3 Surfaces, Cambridge Univ. Press (2016).
- [Kan16] S.-J. Kang, Refined motivic dimension of some Fermat varieties, Bull. Aust. Math. Soc. 93 (2016) 223–230.
- [KL03] A. Kapustin, Y. Li, D-branes in Landau–Ginzburg models and algebraic geometry, JHEP 12 (2003) 005, arXiv:hep-th/0210296.
- [Kol92] J. Kollár, in: Trento examples, Classification of Irregular Varieties (Trento 1990), LNM 1515, Springer (1992) 134–135.
- [Kul90] S. A. Kuleshov, An existence theorem for exceptional bundles on K3 surfaces, Math. USSR Izv. 34 (1990) 373–388.
- [Lew99] J. D. Lewis, A Survey of the Hodge Conjecture, 2nd ed., CRM Monogr. Ser. 10, AMS (1999).
- [Mil99] J. S. Milne, Lefschetz classes on abelian varieties, Duke Math. J. 96 (1999) 639–675.
- [MM97] R. Minasian, G. Moore, K-theory and Ramond–Ramond charge, JHEP 11 (1997) 002, arXiv:hep-th/9710230.
- [MMS01] J. Maldacena, G. Moore, N. Seiberg, D-brane instantons and K-theory charges, JHEP 11 (2001) 062, arXiv:hep-th/0108100.
- [Mov21] H. Movasati, A Course in Hodge Theory: With Emphasis on Multiple Integrals, International Press (2021).
- [Muk87] S. Mukai, On the moduli space of bundles on K3 surfaces I, in Vector Bundles on Algebraic Varieties (Bombay 1984), Tata Inst. Fund. Res. Stud. Math. 11 (1987) 341–413.
- [Mur84] V. K. Murty, Exceptional Hodge classes on certain abelian varieties, Math. Ann. 268 (1984) 197–206.
- [MV18] H. Movasati, R. Villaflor Loyola, Periods of linear algebraic cycles, Pure Appl. Math. Q. 14 (2018), arXiv:1705.00084.
- [MZ99] B. Moonen, Yu. G. Zarhin, Hodge classes on abelian varieties of low dimension, Math. Ann. 315 (1999) 711–733.
- [Orl09] D. Orlov, Derived categories of coherent sheaves and triangulated categories of singularities, in Algebra, Arithmetic, and Geometry, Progr. Math. 270, Birkhäuser (2009) 503–531.
- [Pol03] J. Polchinski, Monopoles, duality, and string theory, Int. J. Mod. Phys. A 19S1 (2004) 145–156, arXiv:hep-th/0304042.
- [Ran81] Z. Ran, Cycles on Fermat hypersurfaces, Compositio Math. 42 (1981) 121–142.
- [Rec03] A. Recknagel, Permutation branes, JHEP 04 (2003) 041, arXiv:hep-th/0208119.
- [RS20] T. Rudelius, S.-H. Shao, Topological operators and completeness of spectrum in discrete gauge theories, JHEP 12 (2020) 172, arXiv:2006.10052.
- [Shi79] T. Shioda, The Hodge conjecture for Fermat varieties, Math. Ann. 245 (1979) 175–184.
- [Shi81] T. Shioda, On the Picard number of a Fermat surface, J. Fac. Sci. Univ. Tokyo Sect. IA Math. 28 (1982) 725–734.
- [SK79] T. Shioda, T. Katsura, On Fermat varieties, Tôhoku Math. J. 31 (1979) 97–115.
- [SSvL10] M. Schütt, T. Shioda, R. van Luijk, Lines on Fermat surfaces, J. Number Theory 130 (2010) 1939–1963.
- [SV05] C. Soulé, C. Voisin, Torsion cohomology classes and algebraic cycles on complex projective manifolds, Adv. Math. 198 (2005) 107–127.
- [Tot97] B. Totaro, Torsion algebraic cycles and complex cobordism, J. Amer. Math. Soc. 10 (1997) 467–493.
- [Voi02] C. Voisin, Hodge Theory and Complex Algebraic Geometry I, Cambridge Univ. Press (2002).
- [Voi02b] C. Voisin, A counterexample to the Hodge conjecture extended to Kähler varieties, Int. Math. Res. Not. 2002 no. 20, 1057–1075.
- [Voi07] C. Voisin, Some aspects of the Hodge conjecture, Japan. J. Math. 2 (2007) 261–296.
- [Wei77] A. Weil, Abelian varieties and the Hodge ring (1977), in Collected Papers III, Springer (1979) 421–429.
- [Wit97] E. Witten, On flux quantization in M-theory and the effective action, J. Geom. Phys. 22 (1997) 1–13, arXiv:hep-th/9609122.
- [Wit98] E. Witten, D-branes and K-theory, JHEP 12 (1998) 019, arXiv:hep-th/9810188.
- [Yos99] K. Yoshioka, Irreducibility of moduli spaces of vector bundles on K3 surfaces, arXiv:math/9907001 (1999).
- [Yos01] K. Yoshioka, Moduli spaces of stable sheaves on abelian surfaces, Math. Ann. 321 (2001) 817–884.
