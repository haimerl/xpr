# spirula - build, check, and regenerate every number and figure in the docs.
#   make            build ./spirula (one C file, no dependencies)
#   make test       run the selftest (43 checks against known values)
#   make data       regenerate data/*.tsv (about 10 minutes on one core)
#   make figures    redraw figures/*.svg from data/ with POSIX awk
CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra
WALKS = 11a1 37a1 389a1 5077a1 234446a1 19047851a1 5187563742a1

spirula: src/spirula.c
	$(CC) $(CFLAGS) -o $@ src/spirula.c -lm

test: spirula
	./spirula selftest

data: spirula
	./spirula table X=500000 > data/results.tsv.tmp && mv data/results.tsv.tmp data/results.tsv
	./spirula sweep B=20 NMAX=30000 PER=10 X=200000 > data/sweep.tsv.tmp && mv data/sweep.tsv.tmp data/sweep.tsv
	{ printf 'curve\trank\tt\tx\tlogP\tnagao\tlogP_natural\n'; r=0; for c in $(WALKS); do \
	  ./spirula walk $$c X=500000 | tail -n +2 | awk -v c=$$c -v r=$$r 'BEGIN{OFS="\t"}{print c,r,$$0}'; r=$$((r+1)); \
	  done; } > data/walks.tsv.tmp && mv data/walks.tsv.tmp data/walks.tsv

figures:
	awk -v mode=walk -f tools/svgplot.awk data/walks.tsv > figures/slope-equals-rank.svg
	awk -v mode=ratio -f tools/svgplot.awk data/sweep.tsv > figures/root-two.svg

clean:
	rm -f spirula data/*.tmp

.PHONY: test data figures clean
