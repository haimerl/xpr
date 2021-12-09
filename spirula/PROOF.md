# A conditional proof of the Birch and Swinnerton-Dyer conjecture

> **What this file proves, and what it does not.** It proves two implications. If an elliptic curve $`E/\mathbb{Q}`$ has a *Goldstone realization* (five axioms, D1–D5, stated below), then the rank part of the Birch and Swinnerton-Dyer conjecture holds for $`E`$ (Theorem A), and so does the full leading-coefficient formula (Theorem B). Nobody knows how to construct such a realization over $`\mathbb{Q}`$. The proofs are short because the axioms carry the weight. The point is to state exactly what would have to be built, and to show that over function fields every axiom has a known counterpart, with the hard direction equal to the Tate conjecture for divisors (Theorem F). This is a research program. It is not a solution of the Millennium Prize Problem.

Reference tags such as [GZ86] point to the list at the end of [PAPER.md](PAPER.md).

## 1. Setting

Let $`E/\mathbb{Q}`$ be an elliptic curve of conductor $`N`$, given by a minimal model. By modularity [Wil95, TW95, BCDT01] its $`L`$-function extends to an entire function, and

```math
\Lambda(E,s) = N^{s/2}\,(2\pi)^{-s}\,\Gamma(s)\,L(E,s)
```

satisfies $`\Lambda(E,s) = w\,\Lambda(E,2-s)`$ with root number $`w=\pm1`$. Write

- $`r = \operatorname{rank} E(\mathbb{Q})`$, the Mordell–Weil rank;
- $`r_{\rm an} = \operatorname{ord}_{s=1} L(E,s)`$, the analytic rank;
- $`L^{\ast}(E,1) = \lim_{s\to 1} L(E,s)/(s-1)^{r_{\rm an}} = L^{(r_{\rm an})}(E,1)/r_{\rm an}!`$, the leading Taylor coefficient;
- $`V = E(\mathbb{Q})\otimes\mathbb{C}`$, a complex vector space of dimension $`r`$. On $`E(\mathbb{Q})\otimes\mathbb{R}`$ the Néron–Tate pairing is positive definite.

**The conjecture.** $`r = r_{\rm an}`$, the Tate–Shafarevich group Ш(E/ℚ) is finite, and

```math
L^{\ast}(E,1) \;=\; \frac{\Omega_E\cdot \operatorname{Reg}_E\cdot \#\text{Ш}(E/\mathbb{Q})\cdot \prod_{p\mid N} c_p}{\#E(\mathbb{Q})_{\rm tors}^{\,2}} ,
```

where $`\Omega_E`$ is the integral of $`|\omega|`$ over $`E(\mathbb{R})`$ for a Néron differential $`\omega`$, $`\operatorname{Reg}_E`$ is the determinant of the Néron–Tate height pairing on a basis of $`E(\mathbb{Q})/E(\mathbb{Q})_{\rm tors}`$ (in the normalization used for the formula), and $`c_p`$ are the Tamagawa numbers.

## 2. The axioms

A **Goldstone realization** of $`E`$ is a complex vector space $`H`$ with a linear operator $`\Theta`$, plus the data below. Think of $`H`$ as the first cohomology of an arithmetic space that carries a flow, and of $`\Theta`$ as the generator of that flow, as in Deninger's program [Den98].

**(D1) Spectral realization.** The spectrum of $`\Theta`$ is discrete with finite algebraic multiplicities, and near $`s=1`$

```math
L(E,s) \;=\; u(s)\,\det\nolimits_{\rm reg}\bigl(s-\Theta \bigm| H\bigr), \qquad u \text{ holomorphic at } 1,\ u(1)=1 .
```

In particular $`r_{\rm an} = m_{\rm alg}(1)`$, the algebraic multiplicity of the eigenvalue $`1`$.

**(D2) Semisimplicity at the center.** $`\Theta`$ acts semisimply on its generalized eigenspace for the eigenvalue $`1`$, so $`m_{\rm alg}(1) = m_{\rm geo}(1) := \dim\ker(\Theta-1)`$.

**(D3) Goldstone map.** There is an injective linear map

```math
\gamma : V = E(\mathbb{Q})\otimes\mathbb{C} \hookrightarrow \ker(\Theta-1).
```

Translation by a rational point is a symmetry of $`E`$ defined over $`\mathbb{Q}`$. D3 says that each independent symmetry produces a flow-invariant class, a zero mode.

**(D4) No accidental zero modes.** $`\gamma`$ is surjective.

**(D5) Torsion identity.** There is a perfect complex $`C^{\bullet}`$ of abelian groups such that

- $`H^1(C) \cong E(\mathbb{Q})`$;
- $`H^2(C)`$ is finitely generated, its torsion subgroup is isomorphic to Ш(E/ℚ) (in particular finite), and its free quotient has rank $`r`$;
- $`H^3(C)`$ is finite of order $`\#E(\mathbb{Q})_{\rm tors}`$;
- $`H^i(C) = 0`$ for all other $`i`$;

together with a real isomorphism $`\beta : H^1(C)\otimes\mathbb{R} \to H^2(C)\otimes\mathbb{R}`$ whose determinant in integral bases of the free quotients is $`\operatorname{Reg}_E`$ (the height pairing read as a map to the dual lattice), and a local volume $`\mu = \Omega_E\prod_p c_p`$, such that

```math
L^{\ast}(E,1) \;=\; \chi(C,\beta,\mu) \;:=\; \mu\cdot\det\beta\cdot\prod_i \bigl(\#H^i(C)_{\rm tors}\bigr)^{(-1)^{i}} .
```

The left side is analytic: by D1 it is the leading coefficient of a regularized determinant. The right side is combinatorial: a Reidemeister-type torsion of an integral complex. D5 is an arithmetic analogue of the Cheeger–Müller theorem, and of Fried's conjecture relating dynamical zeta functions at zero to torsion [Fri86, DGRS20].

## 3. Theorem A: the rank

**Theorem A.**
1. If $`E`$ has $`(H,\Theta,\gamma)`$ satisfying D1 and D3, then $`r \le r_{\rm an}`$.
2. If D1–D4 hold, then $`r = r_{\rm an}`$.

*Proof.* By D3, $`r = \dim V \le \dim\ker(\Theta-1) = m_{\rm geo}(1)`$. For any operator $`m_{\rm geo}(1)\le m_{\rm alg}(1)`$, and $`m_{\rm alg}(1) = r_{\rm an}`$ by D1. This proves (1). Under D4 the first inequality is an equality, and under D2 so is the second, which proves (2). $`\blacksquare`$

**Remark (the two directions).** Part (1) is a Goldstone theorem: symmetries force zeros, and it needs only the space (D1) and the map (D3). Part (2) is the converse, that every zero comes from a symmetry. In physics, converses like this come from index theorems or rigidity. Over function fields, D2 and D4 together are exactly the Tate conjecture for divisors on the elliptic surface (Theorem F), and that is where the difficulty of BSD sits.

**Remark (parity as a mod-2 index).** The root number fixes the parity of $`r_{\rm an}`$. The Dokchitsers proved that for every prime $`p`$ the parity of the $`p^{\infty}`$-Selmer rank equals the parity of $`r_{\rm an}`$ [DD10]. That is the shape one expects from reducing an integer index identity, $`\dim\ker(\Theta-1)-\dim V = 0`$, modulo 2, with Selmer coranks standing in for $`V`$ while Ш is not known to be finite.

## 4. Theorem B: the formula

**Theorem B.** If D1–D5 hold, then $`E`$ satisfies the full Birch and Swinnerton-Dyer conjecture.

*Proof.* Theorem A gives $`r = r_{\rm an}`$, so $`L^{\ast}(E,1) = L^{(r)}(E,1)/r!`$. By D5, Ш(E/ℚ) is finite, being $`H^2(C)_{\rm tors}`$, and

```math
L^{\ast}(E,1) \;=\; \mu\cdot\det\beta\cdot\frac{\#H^2(C)_{\rm tors}}{\#H^1(C)_{\rm tors}\cdot\#H^3(C)}
\;=\; \Omega_E\prod_p c_p\cdot\operatorname{Reg}_E\cdot\frac{\#\text{Ш}(E/\mathbb{Q})}{\#E(\mathbb{Q})_{\rm tors}^{\,2}} . \qquad\blacksquare
```

**Reading it as physics.** For a Gaussian theory with zero modes and gauge redundancy, the one-loop partition function is a torsion. Schwarz showed that the partition function of a degenerate quadratic functional equals the Ray–Singer torsion [Sch78]. In that reading:

| term in the formula | role |
|---|---|
| $`H^1(C)\otimes\mathbb{R} = E(\mathbb{Q})\otimes\mathbb{R}`$ | the zero modes (collective coordinates) |
| $`\det\beta = \operatorname{Reg}_E`$ | the Faddeev–Popov Jacobian: the Gram determinant of the zero modes, with heights as lengths |
| $`H^1_{\rm tors}`$ and $`H^3`$, both of order $`\#E(\mathbb{Q})_{\rm tors}`$ | discrete redundancies of the curve and of its dual, hence the square |
| $`H^2_{\rm tors} =`$ Ш(E/ℚ) | twisted sectors: torsors that are trivial at every place but not globally, an arithmetic Penrose triangle [Pen91] |
| $`\mu = \Omega_E\prod_p c_p`$ | the classical volume, at the real place and at the bad primes |

## 5. Theorem F: the function-field model

Over a function field the axioms are not hypothetical. Let $`k=\mathbb{F}_q`$, let $`C/k`$ be a smooth projective geometrically irreducible curve with function field $`K`$, and let $`E/K`$ be a non-isotrivial elliptic curve with minimal regular model $`\pi : S \to C`$, the elliptic surface. Fix a prime $`\ell \ne p`$ and let $`W`$ be the part of $`H^2(\bar S,\mathbb{Q}_\ell(1))`$ orthogonal to the trivial lattice $`T`$ (spanned by the zero section, a fiber, and the fiber components that miss the zero section). Frobenius plays the role of the flow.

**Theorem F** (Tate, Artin–Tate, Shioda, Grothendieck, Milne, Kato–Trihan; see [Ulm11] for precise statements and normalizations).

1. **D1 holds.** Up to a factor that does not vanish at $`s=1`$, $`L(E,s)`$ is the characteristic polynomial of Frobenius on $`W`$ evaluated at $`q^{1-s}`$ (Grothendieck–Lefschetz trace formula). So $`r_{\rm an}`$ is the algebraic multiplicity of the eigenvalue $`1`$ of Frobenius on $`W`$.
2. **D3 holds.** Rational points are sections of $`\pi`$, hence divisors on $`S`$. The Shioda–Tate theorem identifies $`E(K)`$ with $`NS(S)/T`$, and the cycle class map sends $`NS(S)\otimes\mathbb{Q}_\ell`$ injectively into the Frobenius-fixed classes. Hence $`r \le r_{\rm an}`$ [Tat66]: the Goldstone inequality is a theorem.
3. **D2 and D4 together are the Tate conjecture.** The Tate conjecture for divisors on $`S`$ is equivalent to $`r = r_{\rm an}`$, and to the finiteness of Ш(E/K) [Tat66, Mil75], through Grothendieck's isomorphism between the Brauer group $`\mathrm{Br}(S)`$ and Ш(E/K) [Gro68].
4. **D5 holds when Ш is finite.** If Ш(E/K) is finite (equivalently, its $`\ell`$-primary part is finite for one $`\ell`$), the full BSD formula holds [Mil75, Gor79 for $`p`$ odd; KT03 in general]. The proof runs through the Artin–Tate formula for the special value of the zeta function of $`S`$, built from $`\#\mathrm{Br}(S) = \#`$Ш, the discriminant of $`NS(S)`$ and the square of $`\#NS(S)_{\rm tors}`$. Shioda's discriminant formula [Shi90], $`|\det NS(S)| = |\det T|\cdot\det\langle\,,\rangle_{E(K)/{\rm tors}}\,/\,\#E(K)_{\rm tors}^{2}`$, turns the discriminant into the regulator; the torsion appears squared because it is a lattice index.
5. **Unconditional cases.** Rational elliptic surfaces, elliptic K3 surfaces [ASD73], and Ulmer's curves over $`\mathbb{F}_p(t)`$ of unbounded rank, which satisfy BSD [Ulm02].

In this model the zero modes are Tate classes, the Goldstone map is the cycle class map on sections, D4 is the Tate conjecture, and the twisted sectors are Brauer classes on $`S`$: gerbes, the discrete B-fields of physics.

## 6. Proposition G: Goldfeld's √2 as a truncation anomaly

Birch and Swinnerton-Dyer multiplied Euler factors over primes $`p\le x`$ [BSD65]. Goldfeld proved [Gol82] that if

```math
\prod_{p\le x}\frac{\#E_{\rm ns}(\mathbb{F}_p)}{p} \;\sim\; C\,(\log x)^{r}
```

then the Riemann hypothesis holds for $`L(E,s)`$, $`r = r_{\rm an}`$, and $`C = \sqrt{2}\,e^{r\gamma}\,r!/L^{(r)}(E,1)`$, where $`\gamma`$ is Euler's constant. Conrad traced the $`\sqrt2`$ to second moments [Con05]. The short version below also says how to remove it, and the experiments test that.

**Heuristic derivation.** At a good prime write $`a_p = 2\sqrt p\cos\theta_p`$. Expanding the local factor,

```math
-\log\frac{\#E(\mathbb{F}_p)}{p} \;=\; \frac{a_p}{p} + \frac{\cos 2\theta_p}{p} + O\!\left(p^{-3/2}\right),
```

and the term with $`\cos k\theta_p`$ belongs to the prime power $`p^k`$. Truncating the Dirichlet series of $`\log L(E,s)`$ at $`s=1`$ by prime powers $`p^k\le x`$ (the natural truncation) one expects, under the Riemann hypothesis for $`L(E,s)`$ and as in Conrad's analysis,

```math
\sum_{p^k\le x}\frac{\alpha_p^k+\beta_p^k}{k\,p^k} \;=\; -r\,(\log\log x+\gamma) + \log\frac{L^{(r)}(E,1)}{r!} + o(1).
```

The partial Euler product keeps the $`k=2`$ terms for every $`p\le x`$ instead of only $`p\le\sqrt x`$. By the Sato–Tate theorem [BLGHT11], $`\cos 2\theta_p`$ has mean $`-\tfrac12`$, so the surplus is

```math
\sum_{\sqrt{x}<p\le x}\frac{\cos 2\theta_p}{p} \;\longrightarrow\; -\tfrac12\log 2 ,
```

and since it enters $`\log\prod N_p/p`$ with a minus sign, the product comes out larger by $`e^{\frac12\log 2} = \sqrt2`$. Terms with $`k\ge3`$ change nothing in the limit.

**Proposition G (prediction).** Define the naturally truncated walk

```math
\log P^{\natural}(x) \;=\; \log\prod_{p\le x}\frac{\#E_{\rm ns}(\mathbb{F}_p)}{p} \;+\; \sum_{\substack{\sqrt{x}<p\le x\\ p\,\nmid\, N}} \frac{\cos 2\theta_p}{p}, \qquad \cos 2\theta_p = \frac{a_p^2}{2p}-1 .
```

Then, under the same hypotheses, $`P^{\natural}(x) \sim e^{r\gamma}\, r!\,(\log x)^{r}/L^{(r)}(E,1)`$, with no $`\sqrt2`$.

**Check.** [EXPERIMENTS.md](EXPERIMENTS.md), E2 and E3: over 40 semistable curves of analytic rank 0–3, with primes to 200,000, the observed constant divided by $`e^{r\gamma}r!/L^{(r)}(E,1)`$ is $`1.410 \pm 0.027`$ for the plain product ($`\sqrt 2 = 1.414`$) and $`0.998 \pm 0.018`$ for the natural one.

In the language of §4 the $`\sqrt2`$ is a multiplicative anomaly. The Euler product of a regularized determinant is graded by prime powers, and a cutoff that ignores the grading picks up a finite, universal correction.

## 7. What it would take

1. **Build $`(H,\Theta)`$ with D1** for elliptic curves over $`\mathbb{Q}`$. This is Deninger's program [Den98]: a foliated dynamical system whose closed orbits correspond to primes, with lengths $`\log p`$. Over function fields, Yun and Zhang wrote the $`r`$-th central derivative of certain $`L`$-functions as an intersection number on moduli of shtukas with $`r`$ legs [YZ17, YZ19], and they note that the number-field analogue of that space is what is missing. One leg per zero mode is what D3 asks for.
2. **Prove D3**: rational points give $`\Theta`$-invariant classes, the analogue of the cycle class map. In the function-field model this is the easy direction.
3. **Prove D4 and D2**, an arithmetic Tate conjecture for this cohomology. All of the difficulty of BSD lives here. In the model it is equivalent to the finiteness of Ш.
4. **Prove D5**, an arithmetic Cheeger–Müller or Fried identity. Dynamical precedents exist: Dyatlov and Zworski proved that the Ruelle zeta function of a negatively curved surface vanishes at zero to order $`|\chi(\Sigma)|`$ [DZ17], a topological count, and Dang, Guillarmou, Rivière and Shen proved Fried's conjecture, zeta at zero equals torsion, for Anosov flows on 3-manifolds close to hyperbolic geodesic flows [DGRS20].

What is known fits the axioms. For $`r_{\rm an}\le 1`$, Gross and Zagier build the zero mode by hand, a Heegner point whose height is $`L'(E,1)`$ up to explicit factors [GZ86], and Kolyvagin's Euler system rules out accidental zero modes [Kol90]. That is why ranks 0 and 1 are theorems, and why the general theorems stop there.
