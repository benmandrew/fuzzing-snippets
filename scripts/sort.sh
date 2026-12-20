#!/usr/bin/env bash
# Which checks find the lost tie in the merge sort?
. scripts/lib.sh
each sort -max_total_time=20
each sort-weak -max_total_time=20
each sort-raw -max_total_time=20
each sort-fixed -max_total_time=20
