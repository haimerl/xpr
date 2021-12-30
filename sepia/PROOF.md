# Completeness implies Hodge: a conditional proof and its model cases

> **Status.** This is not a proof of the Hodge conjecture. Theorem A shows that a completeness axiom for branes implies the Hodge conjecture. The axiom is equivalent to the conjecture, so all of the difficulty moves into it; what the theorem adds is the shape of a proof (build objects with prescribed charges on a spanning cone). Sections 3 to 5 collect the cases where the axiom is a theorem, and the cases where its integral and non-algebraic versions fail, which line up with the known failures of completeness in physics. Section 6 is a computation on Fermat varieties. It finds ten Fermat sixfolds where the Hodge conjecture follows from classical constructions and which we found in no paper, and it isolates the single orbit that the classical constructions cannot carry on the degree-51 eightfold.

Notation follows Voisin's book [Voi02]. Inline math uses GitHub's $`\dots`$ syntax.

## 1. Setting

Let $`X`$ be a smooth complex projective variety of dimension $`d`$. For $`0 \le p \le d`$ write

```math
\mathrm{Hdg}^p(X) = H^{2p}(X,\mathbb{Q}) \cap H^{p,p}(X), \qquad \mathrm{Alg}^p(X) = \operatorname{span}_{\mathbb{Q}}\{[Z] : Z \subset X \text{ of codimension } p\} \subseteq \mathrm{Hdg}^p(X).
```

The Hodge conjecture for $`X`$, written $`\mathrm{HC}(X)`$, says $`\mathrm{Alg}^p(X) = \mathrm{Hdg}^p(X)`$ for every $`p`$ [Hod50, Del06].

The **charge space** is $`\Gamma(X) = \bigoplus_p \mathrm{Hdg}^p(X) \subset H^{\mathrm{ev}}(X,\mathbb{Q})`$. The **branes** are the objects of $`D(X) = D^b\mathrm{Coh}(X)`$, and the **charge** of $`E`$ is its Chern character $`\mathrm{ch}(E) \in H^{\mathrm{ev}}(X,\mathbb{Q})`$. (The physical RR charge is $`\mathrm{ch}(E)\sqrt{\mathrm{td}(X)}`$ [MM97]; the factor is invertible and changes nothing below.)

**Lemma 1.**
1. $`\mathrm{ch}(E) \in \Gamma(X)`$, and each homogeneous part $`\mathrm{ch}_p(E)`$ lies in $`\mathrm{Alg}^p(X)`$.
2. Every class in $`\mathrm{Alg}^p(X)`$ is a rational combination of the $`\mathrm{ch}_p(E)`$.
3. $`\mathrm{ch}(D(X))`$ is a subgroup of $`H^{\mathrm{ev}}(X,\mathbb{Q})`$.

*Proof.* (1) Chern classes of coherent sheaves are algebraic, and $`\mathrm{ch}_p`$ is a polynomial in them with rational coefficients; for a complex, take the alternating sum. (2) For $`Z`$ of codimension $`p`$, $`\mathrm{ch}(\mathcal{O}_Z) = [Z] + (\text{terms of degree} > 2p)`$ [Ful98, Ch. 15], and the higher terms are algebraic by (1); induct downward on $`p`$. (3) $`\mathrm{ch}(E \oplus F) = \mathrm{ch}(E) + \mathrm{ch}(F)`$ and $`\mathrm{ch}(E[1]) = -\mathrm{ch}(E)`$. ∎

So the space of **carried charges** $`C(X) = \mathbb{Q}\cdot\mathrm{ch}(D(X))`$ equals $`\bigoplus_p \mathrm{Alg}^p(X)`$.

## 2. The axiom and Theorem A

**Axiom C (completeness on a cone).** There is a nonempty open cone $`K \subset \Gamma(X) \otimes \mathbb{R}`$ such that every rational $`v \in K`$ has a positive integer multiple $`kv = \mathrm{ch}(E)`$ for some $`E \in D(X)`$.

**Axiom B (BPS completeness).** As Axiom C, with $`E`$ required to be semistable for some Bridgeland stability condition on $`D(X)`$ [Bri07]: a BPS brane. Axiom B implies Axiom C.

**Theorem A.** Axiom C implies $`\mathrm{HC}(X)`$. Conversely, $`\mathrm{HC}(X)`$ implies Axiom C with $`K = \Gamma(X)\otimes\mathbb{R}`$.

*Proof.* Let $`e_1,\dots,e_r`$ be a basis of the $`\mathbb{Q}`$-vector space $`\Gamma(X)`$ and pick a rational $`v \in K`$. Since $`K`$ is open, $`v + \varepsilon e_i \in K`$ for some rational $`\varepsilon > 0`$. By the axiom, $`v`$ and every $`v + \varepsilon e_i`$ have multiples in $`\mathrm{ch}(D(X)) \subseteq C(X)`$, so $`e_i \in C(X)`$ for all $`i`$ and $`\Gamma(X) \subseteq C(X) = \bigoplus_q \mathrm{Alg}^q(X)`$. A class $`h \in \mathrm{Hdg}^p(X)`$ lies in $`\Gamma(X)`$, and comparing degrees gives $`h \in \mathrm{Alg}^p(X)`$.

Conversely, if $`\mathrm{HC}(X)`$ holds then $`\Gamma(X) = C(X)`$, and a rational $`v = \sum_j q_j\,\mathrm{ch}(E_j)`$ has a multiple that is the charge of a direct sum of shifts of the $`E_j`$, by Lemma 1(3). ∎

**What Theorem A is for.** It is an equivalence, so it proves nothing on its own. It says what a proof has to build: objects with prescribed charges, enough of them to fill an open cone. The cases in Sections 3 and 5 are proved exactly that way.

**Physics reading.** A B-brane on $`X`$ is an object of $`D(X)`$, its RR charge is (a twist of) its Chern character [MM97, Wit98], and B-type supersymmetry forces the charge to be of Hodge type. Polchinski's completeness hypothesis says every charge the theory allows is carried by some state [Pol03, BS11]. Restricted to B-branes and taken rationally, that is Axiom C. We do not claim that a string theory on a general $`X`$ exists; the dictionary is a guide to what to prove, not evidence that it is true.

## 3. Where completeness is a theorem: K3 surfaces

**Theorem K.** Axiom B holds for every projective K3 surface $`S`$, with

```math
K = \{\, v = (r,\ell,s) \in H^0 \oplus \mathrm{NS}(S)_{\mathbb{R}} \oplus H^4 \;:\; r > 0,\ \langle v,v\rangle = \ell^2 - 2rs > 0 \,\}.
```

*Proof.* Use the Mukai vector $`v(E) = \mathrm{ch}(E)\sqrt{\mathrm{td}(S)}`$, with $`\sqrt{\mathrm{td}(S)} = (1,0,1)`$; on $`\Gamma(S) = H^0 \oplus \mathrm{NS}(S)_{\mathbb{Q}} \oplus H^4`$ the Mukai pairing has signature $`(2,\rho)`$, so $`K`$ is a nonempty open cone. A rational $`v \in K`$ has a primitive integral multiple $`v_0`$ with $`\langle v_0,v_0\rangle > 0 \ge -2`$ and positive rank. For a primitive Mukai vector of positive rank with $`\langle v_0,v_0\rangle \ge -2`$ and a polarization $`H`$ generic for $`v_0`$, the moduli space of $`H`$-stable sheaves with Mukai vector $`v_0`$ is nonempty [Muk87, Kul90, Yos99, Yos01; Huy16, Ch. 10]. Gieseker-stable sheaves are stable for Bridgeland stability conditions in the large-volume limit [Bri08, §14]. ∎

This reproves the Lefschetz (1,1) theorem for K3 surfaces the hard way, and that is the point: completeness here comes from moduli spaces of BPS objects, the D0-D2-D4 bound states that exist for every charge with $`v^2 \ge -2`$. The integral, K-theoretic version also holds for every two-dimensional Calabi–Yau category deformation equivalent to the derived category of a K3 or abelian surface, by the same mechanism, using stability conditions in families [BLMNPS21].

## 4. Where the stronger versions fail, as they do in physics

**Proposition Z (no lattice completeness).** Let $`p`$ be a prime with $`\gcd(p,6) = 1`$ and $`X \subset \mathbb{P}^4`$ a very general hypersurface of degree $`d`$ with $`p^3 \mid d`$. Then $`H^4(X,\mathbb{Z}) = \mathbb{Z}\alpha`$ with $`\deg\alpha = 1`$, but every curve on $`X`$ has degree divisible by $`p`$ [Kol92]. So $`\alpha`$ is an integral Hodge class carried by no cycle: the integral form of Axiom C fails. The rational form holds, since $`d\alpha = [H^2]`$ is carried, and the carried classes form a sublattice of index at least $`p`$.

*Physics.* The lattice weak gravity conjecture (a superextremal state at every point of the charge lattice) is false; Heidenreich, Reece and Rudelius found counterexamples and proposed the sublattice version, with states at every point of a finite-index sublattice [HRR16, HRR17]. Kollár's hypersurfaces are the same phenomenon in Hodge theory.

**Proposition T (charges live in K-theory).** The class of a subvariety is the leading term of the K-theory class of its structure sheaf, so it survives the Atiyah–Hirzebruch spectral sequence; in particular the differential $`d_3`$, an integral lift of $`\mathrm{Sq}^3`$, vanishes on it. Atiyah and Hirzebruch built smooth projective varieties with torsion classes in $`H^4(X,\mathbb{Z})`$ (automatically Hodge) on which $`d_3 \neq 0`$, so those classes are not algebraic [AH62]; Totaro refined the obstruction using complex cobordism [Tot97].

*Physics.* D-brane charges take values in K-theory, not cohomology [MM97, Wit98]. A brane wrapped on a cycle whose class fails to lift is anomalous [FW99], and Maldacena, Moore and Seiberg read the differential $`d_3`$ as exactly this anomaly [MMS01, ES06]. So any integral completeness axiom has to be stated in K-theory. The integral Hodge conjecture for categories takes this form: the map from $`K_0`$ to the Hodge classes in topological K-theory is surjective [Bla16].

**Proposition V (no polarization, no completeness).** There are 4-dimensional complex tori, Kähler but not projective, carrying a nonzero rational Hodge class of degree 4 such that every coherent analytic sheaf on them has $`c_2 = 0`$ [Voi02b]. So Axiom C fails for compact Kähler manifolds.

*Physics.* Completeness is expected in quantum gravity, not in quantum field theory: a free $`U(1)`$ gauge theory with no charged matter is a consistent field theory [BS11]. In this dictionary the polarization plays the part of gravity. This is an analogy, not a theorem.

## 5. No global symmetries: abelian varieties

**Theorem L** [Mur84, Mil99]. Let $`A`$ be an abelian variety with Hodge group $`\mathrm{Hg}(A)`$ and Lefschetz group $`L(A)`$ (the identity component of the centralizer of $`\mathrm{End}(A)`$ in the symplectic group of the polarization). Then $`\mathrm{Hg}(A) \subseteq L(A)`$; the classes on the powers $`A^k`$ fixed by $`L(A)`$ are the Lefschetz classes, which are generated by divisors; and the classes fixed by $`\mathrm{Hg}(A)`$ are the Hodge classes. If $`\mathrm{Hg}(A) = L(A)`$, the Hodge conjecture holds for every power of $`A`$.

*Physics.* The quotient $`L(A)/\mathrm{Hg}(A)`$ measures a symmetry of the visible spectrum (the divisors) that the full theory does not have. When it is trivial, the visible objects already carry every charge. This is the logic of Heidenreich, McNamara, Montero, Reece, Rudelius and Valenzuela, who show that completeness of the spectrum is equivalent to the absence of certain generalized global symmetries [HMMRRV21, RS20].

When $`\mathrm{Hg}(A) \ne L(A)`$ there are exceptional Hodge classes, the Weil classes [Wei77]: charges with no visible carrier. Secant sheaves carry the Weil classes on every abelian fourfold of Weil type, which with the reduction of Moonen and Zarhin gives the Hodge conjecture for abelian varieties of dimension at most five [MZ99]. In this dictionary that is a brane built for a dark charge.

## 6. Fermat varieties: a computation

Let $`X^n_m \subset \mathbb{P}^{n+1}`$ be $`x_0^m + \dots + x_{n+1}^m = 0`$ with $`n`$ even. Its primitive middle cohomology splits into lines $`V(a)`$, one for each character $`a = (a_0,\dots,a_{n+1})`$ with $`1 \le a_i \le m-1`$ and $`\sum a_i \equiv 0 \pmod m`$. Writing $`|a| = \frac1m\sum_i a_i`$, the line $`V(a)`$ has Hodge type $`(n+1-|a|,\,|a|-1)`$, and it is spanned by rational Hodge classes (together with its Galois conjugates) exactly when $`|ta| = n/2+1`$ for every unit $`t \bmod m`$ [Shi79, Ran81]. Call such an $`a`$ a **Hodge character**. All cohomology outside the primitive middle part is spanned by powers of the hyperplane class, so $`\mathrm{HC}(X^n_m)`$ holds as soon as every Hodge character spans algebraic classes.

**Facts used.**

- **(F1) Linear subspaces** [Shi79, Ran81]. A character whose entries pair up as $`x, m-x`$ spans classes of linear subspaces.
- **(F2) Shioda's inductive structure** [Shi79, Thm 2.2 and Cor 2.3; SK79]. For $`n = r + s`$, the blow-up of $`X^r_m \times X^s_m`$ along $`X^{r-1}_m \times X^{s-1}_m`$, divided by $`\mu_m`$, maps onto $`X^n_m`$. On cohomology this is an isomorphism of Hodge structures onto $`[H^r \otimes H^s]^{\mu_m} \oplus H^{r-1}\otimes H^{s-1}(-1)`$ that preserves algebraic classes. Consequently:
  - (a) for $`r, s`$ odd, the juxtaposition of carried characters of lengths $`r+1`$ and $`s+1`$ is carried (**join**);
  - (b) for $`r, s`$ even, if $`\beta, \gamma`$ are carried characters of lengths $`r+2`$, $`s+2`$ whose last entries cancel, then dropping those two entries gives a carried character (**completed join**);
  - (c) for $`r = s = 2`$, Hodge classes in $`H^1(X^1_m)\otimes H^1(X^1_m)`$ are divisor classes on the surface $`X^1_m \times X^1_m`$, so a Hodge character made of two zero-sum triples is carried (**curve product**).
- **(F3) Standard cycles** [Aok87]. For an odd prime $`p \mid m`$ and $`d = m/p`$, the standard character $`\{x, x+d, \dots, x+(p-1)d,\ m-px\}`$, with $`x`$ of order greater than 2 modulo $`d`$, spans algebraic classes. It has length $`p+1`$.
- **(F4) Lefschetz (1,1).** Characters of length 2 (points) and 4 (surfaces) are carried.
- **(F5) Kang's theorem** [Kan16]. Every Hodge class on a Fermat fourfold is algebraic. Used only for the notion "deep" below.
- **(F6) Pullback.** If every entry of $`a`$ is divisible by $`g \mid m`$, then $`V(a)`$ is the pullback of $`V(a/g)`$ along $`X^n_m \to X^n_{m/g}`$, $`x_i \mapsto x_i^g`$, which maps algebraic classes to algebraic classes.

**Definition.** A Hodge character is **carried** if it is linear, standard, or splits as in (F2a), (F2b) or (F2c) into carried pieces, recursively, with pieces of length at most 4 always carried. It is **dark** if it is a Hodge character and not carried. It is **deep** if it stays dark when every piece of length 6 also counts as carried, as (F5) allows.

**Proposition F.** If $`X^n_m`$ has no dark characters, $`\mathrm{HC}(X^n_m)`$ holds by (F1) to (F4). If it has no deep characters, it holds given (F5). If every deep character is pulled back from a degree where $`\mathrm{HC}`$ is known, it holds by (F6).

*Proof.* Induction on the length of the character, using the facts listed with each case of the definition. ∎

**Theorem F (computation).** The census `sepia` (one C file, the same algorithm in the browser app; selftest 209/209) establishes the following.

1. **New sixfold cases.** The Fermat sixfolds of degree

   ```math
   m \in \{51,\ 65,\ 69,\ 77,\ 85,\ 87,\ 91,\ 93,\ 95,\ 143\}
   ```

   have no dark characters, so the Hodge conjecture holds for them by (F1) to (F4). The first nine come from the full table for $`m \le 100`$; degree 143 is a spot check, and there linear subspaces alone carry all 40,916,523,970 Hodge classes. None of these degrees is covered by the previously known results: Shioda (degree at most 20) [Shi79] and Aoki (prime powers; $`2^a3^b5^c7^d`$ with $`c = 0`$ or $`d = 0`$; $`2p^e`$) [Aok87, Aok00]. We found no statement of these ten cases in print.
2. **Degree 51.** $`\mathrm{HC}(X^n_{51})`$ holds for $`n = 2`$ (Lefschetz), $`n = 4`$ (no dark characters; also [Kan16]) and $`n = 6`$ (no dark characters). For $`n = 8`$ there is exactly one dark Galois orbit,

   ```math
   a = (1, 4, 7, 19, 24, 34, 37, 40, 43, 46),
   ```

   spanning 116,121,600 eigenlines. It is new at degree 51 (not a pullback) and it stays dark even granting Kang's theorem. Degree 51 is one of the three degrees left open by prior work; this orbit is where the classical constructions stop.
3. **Fourfolds.** At every degree of the published orbit tables that we compared (33, 39, 45, 99, 105, 135, 165, 195) the census matches in every column, and over all odd $`m \le 199`$ it finds the same seven orbits beyond linear subspaces, joins, completed joins, curve products and standard cycles.
4. **Uncovered sixfolds.** For $`m \le 100`$, the sixfolds of degree 44, 52, 66, 68, 70, 76, 78, 88 and 92 have deep characters that are new at their degree, and no result we cite covers them. Here "uncovered" means only that: some of these may follow from methods we did not implement, such as published length bounds.

The numbers come from `data/sixfolds.tsv`, `data/eightfolds.tsv` and `data/dark*.tsv`; `make data` regenerates them and EXPERIMENTS.md explains every column. A proof that leans on a computer is only as good as the code, so the census checks itself against the literature and a brute force (EXPERIMENTS.md, "Validation"), and the C and browser engines agree on every row we compared.

**Observation S (small primes; empirical beyond surfaces).** If every prime factor of $`m`$ exceeds $`n+1`$, linear subspaces carry every Hodge class of $`X^n_m`$. For $`n = 2`$ this is Shioda's theorem that lines span the Néron–Severi group when $`\gcd(m,6) = 1`$ [Shi81, AS83]. In our data it holds for all 65 such fourfold degrees up to 250, composites like 49, 77, 91, 121 and 143 included, and for the sixfolds of degree 121 and 143. In particular, dark characters need a prime $`p \le n+1`$ dividing $`m`$. For $`n = 2`$ and $`n = 4`$ the primes 2 and 3 already suffice once standard cycles count; for $`n = 6`$ and $`n = 8`$ the degree $`35 = 5\cdot 7`$ has dark characters too. We did not find the general statement in the sources we read. It generalizes Shioda and Ran's theorem for prime degree, and it is the kind of arithmetic statement Aoki studies [Aok83], so it may well be known; we conjecture it in every even dimension.

## 7. What it would take

1. **Build the branes.** Axiom C asks for objects with prescribed charges on a spanning cone. The K3 proof gets them from nonempty moduli spaces of stable sheaves. In dimension 3 and higher, even the existence of Bridgeland stability conditions is known only in special cases, and nonemptiness of moduli for a given charge is open.
2. **Respect the failures.** The integral version must live in K-theory (Proposition T) and allow a finite-index sublattice (Proposition Z). A method that would also work on compact Kähler manifolds proves something false (Proposition V), so projectivity has to enter.
3. **Concrete targets.** On Fermat varieties the dark charges are explicit. The smallest uncovered one we found is the single orbit on $`X^8_{51}`$ above, and an explicit sheaf for the degree-33 fourfold shows what a solution looks like: a brane whose Chern character has the right projection.

References are listed in [PAPER.md](PAPER.md#references).
