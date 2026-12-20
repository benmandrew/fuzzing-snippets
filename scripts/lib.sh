# shellcheck shell=bash
# Shared settings. The other scripts source this file.
set -euo pipefail
bin=$PWD/bin
work=$(mktemp -d "${TMPDIR:-/tmp}/fuzz.XXXXXX")

# fuzz PROGRAM SEED [OPTION...] prints the inputs run, and what failed.
fuzz() {
    local program=$1 seed=$2 dir=$work/$1-$2
    shift 2
    mkdir "$dir"
    "$bin/$program" -seed="$seed" -max_len=256 -print_final_stats=1 \
        -artifact_prefix="$dir/" "$@" >"$dir/log" 2>&1 || true
    awk -v p="$program" -v s="$seed" '
        /number_of_executed_units/ { runs = $2 }
        /^too slow/ { what = $0 }
        /Assertion/ {
            what = $0
            sub(/.*Assertion (failed: \()?`?/, "", what)
            sub(/(\), function |\047 failed).*/, "", what)
        }
        END { printf "%-20s seed %s %10d inputs  %s\n", p, s, runs, what ? what : "no crash" }' "$dir/log"
}

# each PROGRAM [OPTION...] runs four seeds side by side.
each() {
    local program=$1 seed
    shift
    for seed in 1 2 3 4; do fuzz "$program" "$seed" "$@" >"$work/$program.$seed" & done
    wait
    for seed in 1 2 3 4; do cat "$work/$program.$seed"; done
}
