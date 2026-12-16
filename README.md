# BigNumber

My implementation of an extended precision library.

Intent is to be as simple as possible but no simpler, and create exception free code.
Functions that can generate an error return a `Result<>` (`bignumber/result.hpp`), which holds 
either a value or a `std::shared_ptr<std::exception>`; `Result<T&>` holds a reference.
Constructors are private, and only perform structure like initialization.
Constructions that can produce an error use a factory function that returns a
`Result<>` as well.

Exception-free coding means the core of this extended precision library must consist of exception-free implementations of some of the standard template library, such a bignumber::Array as a standing for std::vector<>, and bignumber::List as a standin for std::list.

API documentation: https://gsdayton98.github.io/bignumber/



