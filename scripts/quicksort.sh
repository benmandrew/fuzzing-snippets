#!/usr/bin/env bash
# Inputs tried before a near-quadratic one.
. scripts/lib.sh
each quicksort -max_total_time=20 -len_control=0
