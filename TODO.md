# TODO

## Open work

- [X] `Array::push_back` (both overloads in `include/bignumber/array.hpp`) stores at `data[mSize + 1]` instead of
  `data[mSize]`. It skips element 0 and writes one past the buffer when the Array is full. Fixing it should make the
  failing tests in `test/test_array.cpp` pass (`test_move_construction`, `test_move_assignment`, `test_push_back_*`,
  `test_non_trivial_element`).
- [X] `Array::at` cannot compile when called: `std::expected<ElementType&, E>` is ill-formed (a reference `T` is not
  allowed). Use `std::reference_wrapper` or a pointer, then add `at()` tests (in range, beyond `size()`, const
  overload, `std::out_of_range` error).
- [X] The rvalue `push_back(const ElementType&&)` takes a const rvalue reference, so `std::move` copies. Take
  `ElementType&&`.

