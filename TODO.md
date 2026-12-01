# TODO

## Open work

- Extend the `Array` tests in `test/test_array.cpp` (Boost.Test, target `test_bignumber`). Only `test_create` exists;
  cover move construction and move assignment, a zero capacity, and the `Error::bad_allocation` path.
- `CMakePresets.json`: the `benchmark` and `docs` presets set `BIGNUMBER_BENCHMARKS` and `BIGNUMBER_DOCS`, and the
  `docs` build preset builds a `docs` target; `CMakeLists.txt` defines none of them. Add them or drop the presets.
- Create `.git-blame-ignore-revs` if the LF-normalization commit should be ignored by `git blame`.
