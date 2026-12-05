// -*- mode:C++; c-basic-offset:4; indent-tabs-mode:nil -*-;
// Copyright 2026 Glen S. Dayton. Rights reserved according to terms of included license.

#ifndef BIGNUMBER_RESULT_HPP
#define BIGNUMBER_RESULT_HPP

#include <concepts>
#include <exception>
#include <expected>
#include <memory>
#include <utility>

namespace bignumber {
    /**
     * Holds either a value of type T or an error of type E. It is a discriminated union.
     *
     * For an ordinary T this is `std::expected<T, E>`. The specialization `Result<T&, E>` also lets T be a reference,
     * which `std::expected` forbids.
     *
     * @tparam T Type of the value on success. May be `void` or a reference type.
     * @tparam E Type of the error. Defaults to a shared pointer to a `std::exception`.
     */
    template <typename T, typename E = std::shared_ptr<std::exception> >
    class Result : public std::expected<T, E>
    {
    public:
        using std::expected<T, E>::expected;
    };

    /**
     * Result that holds a reference to a T, or an error.
     *
     * The reference is stored as a pointer, which is never null when has_value() is true. Like a reference, a
     * constant Result still gives mutable access to a non-const T. The Result does not own the referent, so the
     * referent must outlive any use of the Result.
     *
     * @tparam T Type of the referent. May be const qualified.
     * @tparam E Type of the error.
     */
    template <typename T, typename E>
    class Result<T&, E>
    {
        std::expected<T*, E> mImpl;

    public:
        /// Type of the value held on success.
        using value_type = T&;
        /// Type of the error held on failure.
        using error_type = E;

        /**
         * Construct a successful Result that refers to ref.
         * @param ref The referent.
         */
        Result(T& ref) noexcept : mImpl(std::addressof(ref)) {}  // NOLINT(google-explicit-constructor)

        /**
         * Deleted, so a Result cannot refer to a temporary.
         */
        Result(const T&&) = delete;

        /**
         * Construct a failed Result from an unexpected error.
         * @tparam G Type of the error held by the std::unexpected.
         * @param error The error.
         */
        template <typename G> requires std::constructible_from<E, G>
        Result(std::unexpected<G> error)  // NOLINT(google-explicit-constructor)
            : mImpl(std::unexpected<E>(E(std::move(error).error()))) {}

        /**
         * Test whether the Result holds a reference.
         * @return true when the Result holds a reference, false when it holds an error.
         */
        [[nodiscard]] auto has_value() const noexcept -> bool { return mImpl.has_value(); }

        /**
         * Test whether the Result holds a reference.
         * @return true when the Result holds a reference, false when it holds an error.
         */
        explicit operator bool() const noexcept { return mImpl.has_value(); }

        /**
         * Access the referent, checking that there is one.
         * @return The referent.
         * @throws std::bad_expected_access<E> when the Result holds an error.
         */
        [[nodiscard]] auto value() const -> T& { return *mImpl.value(); }

        /**
         * Access the referent without checking. The behavior is undefined when the Result holds an error.
         * @return The referent.
         */
        [[nodiscard]] auto operator*() const noexcept -> T& { return *mImpl.value_or(nullptr); }

        /**
         * Access a member of the referent without checking. The behavior is undefined when the Result holds an error.
         * @return Pointer to the referent.
         */
        [[nodiscard]] auto operator->() const noexcept -> T* { return mImpl.value_or(nullptr); }

        /**
         * Access the error. The behavior is undefined when the Result holds a reference.
         * @return The error.
         */
        [[nodiscard]] auto error() const & noexcept -> const E& { return mImpl.error(); }

        /**
         * Access the error. The behavior is undefined when the Result holds a reference.
         * @return The error.
         */
        [[nodiscard]] auto error() && noexcept -> E&& { return std::move(mImpl).error(); }
    };
}

#endif //BIGNUMBER_RESULT_HPP
