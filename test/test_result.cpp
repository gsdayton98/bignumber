// -*- mode:C++; c-basic-offset:4; indent-tabs-mode:nil -*-;
// Copyright 2026 Glen S. Dayton. Rights reserved according to terms of included license.
#include <boost/test/unit_test.hpp>
#include <bignumber/result.hpp>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>

BOOST_AUTO_TEST_SUITE(TestResult)

BOOST_AUTO_TEST_CASE(test_value)
{
    const bignumber::Result<int> result(42);
    BOOST_REQUIRE(result.has_value());
    BOOST_CHECK_EQUAL(result.value(), 42);
}

BOOST_AUTO_TEST_CASE(test_value_error)
{
    const bignumber::Result<int> result(std::unexpected(std::make_shared<std::out_of_range>("bad")));
    BOOST_REQUIRE(! result.has_value());
    BOOST_CHECK_EQUAL(std::string(result.error()->what()), "bad");
}

BOOST_AUTO_TEST_CASE(test_void)
{
    const bignumber::Result<void> good;
    BOOST_CHECK(good.has_value());
    const bignumber::Result<void> bad(std::unexpected(std::make_shared<std::bad_alloc>()));
    BOOST_CHECK(! bad.has_value());
}

BOOST_AUTO_TEST_CASE(test_reference)
{
    int target = 1;
    const bignumber::Result<int&> result(target);
    BOOST_REQUIRE(result.has_value());
    BOOST_CHECK(static_cast<bool>(result));
    BOOST_CHECK_EQUAL(&result.value(), &target);
    BOOST_CHECK_EQUAL(&*result, &target);

    result.value() = 7;   // refers to target, not a copy
    BOOST_CHECK_EQUAL(target, 7);
    *result = 8;
    BOOST_CHECK_EQUAL(target, 8);
}

BOOST_AUTO_TEST_CASE(test_reference_member_access)
{
    std::string text = "abc";
    const bignumber::Result<std::string&> result(text);
    BOOST_REQUIRE(result.has_value());
    BOOST_CHECK_EQUAL(result->size(), 3u);
}

BOOST_AUTO_TEST_CASE(test_const_reference)
{
    const int target = 3;
    const bignumber::Result<const int&> result(target);
    BOOST_REQUIRE(result.has_value());
    BOOST_CHECK_EQUAL(&result.value(), &target);
    static_assert(! std::is_constructible_v<bignumber::Result<const int&>, int>, "must not bind a temporary");
}

BOOST_AUTO_TEST_CASE(test_reference_error)
{
    const bignumber::Result<int&> result(std::unexpected(std::make_shared<std::out_of_range>("gone")));
    BOOST_REQUIRE(! result.has_value());
    BOOST_CHECK(! static_cast<bool>(result));
    BOOST_CHECK_EQUAL(std::string(result.error()->what()), "gone");
    BOOST_CHECK_THROW((void)result.value(), std::bad_expected_access<std::shared_ptr<std::exception>>);
}

BOOST_AUTO_TEST_SUITE_END()
