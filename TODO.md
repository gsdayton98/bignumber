# TODO

## Open work

- [ ] Implement the big number type itself. `Array` and `Result` are the only types so far, and `src/array.cpp` holds
  only an include.

## Decisions

- **`-Wsign-conversion` is off** (`-Wno-sign-conversion` in `CMakeLists.txt`, commit `16cbe29`). The other conversion
  warnings (`-Wconversion`) stay on. Reason: with `-Wsign-conversion` the `werror` preset failed on Boost.Test headers
  in `/usr/local/include` (`bcs_char_traits.hpp`, `io.hpp`), which the compiler does not treat as system headers on
  the Mac. Revisit if the project marks the Boost include directory as `SYSTEM` or needs the check in its own code.
- **Indentation is 4 spaces**, matching `c-basic-offset:4` in each file's mode line (recorded in `AGENTS.md`).
