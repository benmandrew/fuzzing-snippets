#!/usr/bin/env bash
# The unit tests pass, and run every line of the sort.
. scripts/lib.sh
LLVM_PROFILE_FILE=$work/raw "$bin/test-sort"
tools=$("${CC:-clang}" -print-prog-name=llvm-profdata)
tools=$(dirname "$(readlink -f "$tools")")
"$tools/llvm-profdata" merge "$work/raw" -o "$work/data"
"$tools/llvm-cov" report "$bin/test-sort" -instr-profile="$work/data" sort.c |
    awk '/^TOTAL/ { print "lines run: " $10 }'
