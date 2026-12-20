# Code and output for "You Should Be Using Fuzzing".
#
# make          build and run everything in an Ubuntu 24.04 container
# make outputs  the same on this machine, which needs Clang with libFuzzer

IMAGE := fuzzing-snippets
DOCKER_RUN := docker run --rm --init --memory=6g --user "$$(id -u):$$(id -g)" \
	-v "$(CURDIR):/work" -w /work $(IMAGE)

CC := clang
CFLAGS := -std=gnu17 -g -O1 -Wall -Wextra -Werror
FUZZ := $(CC) $(CFLAGS) -fsanitize=fuzzer,address,undefined \
	-fno-sanitize-recover=all

# The quicksort fails above FACTOR * n * log2(n) steps. Its worst case on 256
# bytes is 16 times n log2(n).
FACTOR := 12

PROGRAMS := test-sort sort sort-weak sort-raw sort-fixed \
	quicksort modes
OUTPUTS := environment tests sort modes quicksort

.PHONY: all image build outputs
.DELETE_ON_ERROR:

all: image
	$(DOCKER_RUN) make outputs

image:
	docker build --quiet --tag $(IMAGE) . > /dev/null

build: $(PROGRAMS:%=bin/%)

# One at a time, so that no run slows another.
outputs: build
	mkdir -p output
	for o in $(OUTPUTS); do CC=$(CC) scripts/$$o.sh > output/$$o.txt || exit; done

bin:
	mkdir -p bin

SORT := sort.c fuzz_sort.c
bin/test-sort: sort.c test_sort.c sort.h | bin
	$(CC) $(CFLAGS) -fprofile-instr-generate -fcoverage-mapping -o $@ \
		sort.c test_sort.c
bin/sort: $(SORT) sort.h | bin
	$(FUZZ) -o $@ $(SORT)
bin/sort-weak: $(SORT) sort.h | bin
	$(FUZZ) -DWEAK -o $@ $(SORT)
bin/sort-raw: $(SORT) sort.h | bin
	$(FUZZ) -DRAW -o $@ $(SORT)
bin/sort-fixed: $(SORT) sort.h | bin
	$(FUZZ) -DFIXED -o $@ $(SORT)

QUICKSORT := quicksort.c fuzz_quicksort.c
bin/quicksort: $(QUICKSORT) Makefile | bin
	$(FUZZ) -DFACTOR=$(FACTOR) -o $@ $(QUICKSORT)

MODES := modes.c run_bf.c bf/read.c bf/ir.c bf/interp.c
bin/modes: $(MODES) run_bf.h | bin
	$(CC) $(CFLAGS) -o $@ $(MODES)
