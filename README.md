# You should be using fuzzing

Code and output for "[You Should Be Using Fuzzing](https://benmandrew.com/articles/you-should-be-using-fuzzing)".

| Files | What they show |
| --- | --- |
| `sort.c`, `fuzz_sort.c`, `test_sort.c` | A merge sort that swaps two equal items. The unit tests pass, and the fuzzer finds it. |
| `quicksort.c`, `fuzz_quicksort.c` | A bound on the number of steps, which catches quadratic growth. |
| `modes.c`, `run_bf.c`, `bf/` | One function run in-process, in a fork, and in a new process. |

- `make` runs everything in an Ubuntu 24.04 container.
- `make outputs` runs it on your own machine, which needs Clang with libFuzzer.

Both write to `output/`, in about two minutes. Build with `-DFIXED` for the corrected sort.

`bf/` holds the parser, optimiser, and interpreter of [bf](https://github.com/benmandrew/bf), at the commit in `bf/COMMIT`.

## Licence

MIT, see [`LICENSE`](LICENSE).
