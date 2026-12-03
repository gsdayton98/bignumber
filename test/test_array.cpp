// -*- mode:C++; c-basic-offset:4; indent-tabs-mode:nil -*-;
// Copyright 2026 Glen S. Dayton. Rights reserved according to terms of included license.//
#include <boost/test/unit_test.hpp>
#include <bignumber/array.hpp>
#include <stdexcept>
#include <string>
#include <utility>

BOOST_AUTO_TEST_SUITE(TestBigNumber)

BOOST_AUTO_TEST_CASE(test_create)
{
    using SampleType = unsigned int;
    constexpr size_t sampleSize = 10;
    auto result = bignumber::Array<SampleType>::create(sampleSize);

    BOOST_REQUIRE(result.has_value());
    const auto array = std::move(result.value());
    BOOST_CHECK_EQUAL(array.capacity(), sampleSize);
    BOOST_CHECK_EQUAL(array.size(), 0u);
}

BOOST_AUTO_TEST_CASE(test_bad_alloc)
{
    using SampleType = unsigned int;
    constexpr size_t sampleSize = 0xffff'ffff'ffff;
    const auto result = bignumber::Array<SampleType>::create(sampleSize);
    BOOST_REQUIRE(! result.has_value());
    BOOST_CHECK_EQUAL(result.error()->what(), "std::bad_alloc");
}
BOOST_AUTO_TEST_CASE(test_zero_capacity)
{
    auto result = bignumber::Array<int>::create(0);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();
    BOOST_CHECK_EQUAL(array.capacity(), 0u);
    BOOST_CHECK_EQUAL(array.size(), 0u);

    const auto pushed = array.push_back(1);
    BOOST_CHECK(! pushed.has_value());
}

BOOST_AUTO_TEST_CASE(test_move_construction)
{
    auto result = bignumber::Array<int>::create(4);
    BOOST_REQUIRE(result.has_value());
    auto source = std::move(result.value());
    BOOST_REQUIRE(source.push_back(7).has_value());

    const bignumber::Array<int> target(std::move(source));
    BOOST_CHECK_EQUAL(target.capacity(), 4u);
    BOOST_CHECK_EQUAL(target.size(), 1u);
    BOOST_CHECK_EQUAL(target[0], 7);

    // The moved-from Array is empty and safe to destroy.
    BOOST_CHECK_EQUAL(source.capacity(), 0u);  // NOLINT(bugprone-use-after-move)
    BOOST_CHECK_EQUAL(source.size(), 0u);
}

BOOST_AUTO_TEST_CASE(test_move_assignment)
{
    auto first = bignumber::Array<int>::create(4);
    auto second = bignumber::Array<int>::create(2);
    BOOST_REQUIRE(first.has_value());
    BOOST_REQUIRE(second.has_value());
    auto source = std::move(first.value());
    auto target = std::move(second.value());
    BOOST_REQUIRE(source.push_back(1).has_value());
    BOOST_REQUIRE(source.push_back(2).has_value());

    target = std::move(source);
    BOOST_CHECK_EQUAL(target.capacity(), 4u);
    BOOST_CHECK_EQUAL(target.size(), 2u);
    BOOST_CHECK_EQUAL(target[0], 1);
    BOOST_CHECK_EQUAL(target[1], 2);
    BOOST_CHECK_EQUAL(source.capacity(), 0u);  // NOLINT(bugprone-use-after-move)
    BOOST_CHECK_EQUAL(source.size(), 0u);
}

BOOST_AUTO_TEST_CASE(test_push_back_copy)
{
    auto result = bignumber::Array<int>::create(3);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();

    for (int i = 0; i < 3; ++i) {
        const int value = 10 + i;
        BOOST_REQUIRE(array.push_back(value).has_value());
        BOOST_CHECK_EQUAL(array.size(), static_cast<std::size_t>(i) + 1);
    }
    for (std::size_t i = 0; i < 3; ++i) {
        BOOST_CHECK_EQUAL(array[i], 10 + static_cast<int>(i));
    }
}

BOOST_AUTO_TEST_CASE(test_push_back_move)
{
    auto result = bignumber::Array<int>::create(2);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();

    BOOST_REQUIRE(array.push_back(5).has_value());
    BOOST_REQUIRE(array.push_back(6).has_value());
    BOOST_CHECK_EQUAL(array.size(), 2u);
    BOOST_CHECK_EQUAL(array[0], 5);
    BOOST_CHECK_EQUAL(array[1], 6);
}

BOOST_AUTO_TEST_CASE(test_push_back_full)
{
    auto result = bignumber::Array<int>::create(1);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();

    BOOST_REQUIRE(array.push_back(1).has_value());
    const auto overflow = array.push_back(2);
    BOOST_REQUIRE(! overflow.has_value());
    BOOST_CHECK_EQUAL(overflow.error()->what(), "std::bad_alloc");
    BOOST_CHECK_EQUAL(array.size(), 1u);
    BOOST_CHECK_EQUAL(array[0], 1);
}

BOOST_AUTO_TEST_CASE(test_at)
{
    auto result = bignumber::Array<int>::create(3);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();
    BOOST_REQUIRE(array.push_back(4).has_value());
    BOOST_REQUIRE(array.push_back(5).has_value());

    const auto first = array.at(0);
    BOOST_REQUIRE(first.has_value());
    BOOST_CHECK_EQUAL(first.value(), 4);

    // at() yields a reference, so it can modify the element.
    const auto second = array.at(1);
    BOOST_REQUIRE(second.has_value());
    second.value() = 50;
    BOOST_CHECK_EQUAL(array[1], 50);

    // Within capacity but beyond size is out of range.
    const auto beyondSize = array.at(2);
    BOOST_REQUIRE(! beyondSize.has_value());
    BOOST_CHECK(dynamic_cast<std::out_of_range*>(beyondSize.error().get()) != nullptr);
    BOOST_CHECK(! array.at(100).has_value());
}

BOOST_AUTO_TEST_CASE(test_at_const)
{
    auto result = bignumber::Array<int>::create(2);
    BOOST_REQUIRE(result.has_value());
    BOOST_REQUIRE(result.value().push_back(9).has_value());

    const auto& array = result.value();
    const auto present = array.at(0);
    BOOST_REQUIRE(present.has_value());
    BOOST_CHECK_EQUAL(present.value(), 9);
    BOOST_CHECK(! array.at(1).has_value());
}

BOOST_AUTO_TEST_CASE(test_non_trivial_element)
{
    auto result = bignumber::Array<std::string>::create(2);
    BOOST_REQUIRE(result.has_value());
    auto& array = result.value();

    const std::string text = "a string long enough to avoid the small string optimization";
    BOOST_REQUIRE(array.push_back(text).has_value());
    BOOST_REQUIRE(array.push_back(std::string("moved")).has_value());
    BOOST_CHECK_EQUAL(array[0], text);
    BOOST_CHECK_EQUAL(array[1], "moved");
}

BOOST_AUTO_TEST_SUITE_END()
