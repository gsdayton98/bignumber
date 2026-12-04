# BigNumber

My implementation of an extended precision library.

Intent is to be as simple as possible but no simpler. Functions that can
generate an error return a `Result<>` (`bignumber/result.hpp`), which holds either
a value or a `std::shared_ptr<std::exception>`; `Result<T&>` holds a reference.
Constructors are private, and only perform structure like initialization.
Constructions that can produce an error use a factory function that returns a
`Result<>` as well.

API documentation: https://gsdayton98.github.io/bignumber/



