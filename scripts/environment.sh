#!/usr/bin/env bash
. scripts/lib.sh
uname -srm
"${CC:-clang}" --version | head -n 1
