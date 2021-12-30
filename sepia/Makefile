CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra

sepia: src/sepia.c
	$(CC) $(CFLAGS) -o $@ src/sepia.c

test: sepia
	./sepia selftest

# about fifteen minutes on one core; each file is written whole, then moved into place
data: sepia
	./sepia table 2 2 300 > data/surfaces.tmp && mv data/surfaces.tmp data/surfaces.tsv
	./sepia table 4 2 250 > data/fourfolds.tmp && mv data/fourfolds.tmp data/fourfolds.tsv
	./sepia table 6 2 100 > data/sixfolds.tmp && mv data/sixfolds.tmp data/sixfolds.tsv
	./sepia table 8 2 52 > data/eightfolds.tmp && mv data/eightfolds.tmp data/eightfolds.tsv
	./sepia dark 4 2 250 > data/dark4.tmp && mv data/dark4.tmp data/dark4.tsv
	./sepia dark 6 2 100 > data/dark6.tmp && mv data/dark6.tmp data/dark6.tsv
	./sepia dark 8 2 52 > data/dark8.tmp && mv data/dark8.tmp data/dark8.tsv
	(./sepia census 121 6 && ./sepia census 143 6 | tail -n 1) > data/spot6.tmp && mv data/spot6.tmp data/spot6.tsv

figures:
	awk -v mode=map -f tools/svgplot.awk data/surfaces.tsv data/fourfolds.tsv data/sixfolds.tsv data/eightfolds.tsv > figures/dark-map.svg
	awk -v mode=rule -f tools/svgplot.awk data/surfaces.tsv data/fourfolds.tsv data/sixfolds.tsv > figures/small-primes.svg

clean:
	rm -f sepia data/*.tmp

.PHONY: test data figures clean
