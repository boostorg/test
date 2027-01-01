// Copyright 2025 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#define BOOST_TEST_MODULE cxx_std_optional_support
#include <optional>
#include <sstream>
#include <string>
#include <boost/test/unit_test.hpp>

namespace utf = boost::unit_test;
namespace tt = boost::test_tools;

namespace {

struct custom_print_value {};

} // namespace

namespace custom_printing {

struct value {
    int value;
};

std::ostream& boost_test_print_type( std::ostream& ostr, value const& v )
{
    return ostr << "custom(" << v.value << ')';
}

} // namespace custom_printing

namespace boost {
namespace test_tools {
namespace tt_detail {

template<>
struct print_log_value<custom_print_value> {
    void operator()( std::ostream& ostr, custom_print_value const& )
    {
        ostr << "custom";
    }
};

} // namespace tt_detail
} // namespace test_tools
} // namespace boost

BOOST_AUTO_TEST_CASE(test1)
{
    std::optional<int> a = 1, b = 2;
    BOOST_TEST(a != b);
}

BOOST_AUTO_TEST_CASE(test2)
{
    std::optional<int> o;
    BOOST_CHECK_EQUAL(o, std::nullopt);
}

// GH-152: comparing std::optional with std::nullopt in BOOST_TEST
BOOST_AUTO_TEST_CASE(test3)
{
    std::optional<int> empty;
    BOOST_TEST(empty == std::nullopt);
    BOOST_TEST(std::nullopt == empty);
    BOOST_TEST(std::make_optional(5) != std::nullopt);
    BOOST_TEST(std::optional<int>{} == std::nullopt);
    BOOST_TEST(::std::optional<int>{} == ::std::nullopt);
}

BOOST_AUTO_TEST_CASE(optional_tolerance_comparisons, * utf::tolerance(0.02))
{
    double d0 = 0.0, d1 = 1.00, d2 = 0.99, d3 = 0.90;
    std::optional<double> o0 = 0.0, o1 = 1.00, o2 = 0.99, o3 = 0.90;
    std::optional<double> empty1, empty2;
    std::optional<int> i1 = 5, i2 = 6;

    // Both optionals hold a value: tolerance applies to the contained values.
    BOOST_TEST(o1 == o2);
    BOOST_TEST(o1 <= o2);
    BOOST_TEST(o1 >= o2);
    BOOST_TEST(o1 > o3);
    BOOST_TEST(o3 < o1);
    BOOST_TEST(o1 != o3);
    BOOST_TEST(o0 == 0.01);
    BOOST_TEST(o0 == 0.0);

    // One optional and one plain value.
    BOOST_TEST(o1 == d2);
    BOOST_TEST(d1 == o2);
    BOOST_TEST(o1 <= d2);
    BOOST_TEST(o2 <= d1);
    BOOST_TEST(o1 >= d2);
    BOOST_TEST(d1 >= o2);
    BOOST_TEST(o1 > d3);
    BOOST_TEST(d3 < o1);
    BOOST_TEST(o1 != d3);
    BOOST_TEST(d1 != o3);
    BOOST_TEST(o0 == d0);
    BOOST_TEST(o0 == 0);

    // Unset optionals use the native std::optional comparison semantics.
    BOOST_TEST(empty1 == empty2);
    BOOST_TEST(empty1 != o1);
    BOOST_TEST(empty1 < o1);
    BOOST_TEST(empty1 <= o1);
    BOOST_TEST(o1 > empty1);
    BOOST_TEST(o1 >= empty1);
    BOOST_TEST(empty1 != d1);
    BOOST_TEST(empty1 < d1);
    BOOST_TEST(empty1 <= d1);
    BOOST_TEST(d1 != empty1);
    BOOST_TEST(d1 > empty1);
    BOOST_TEST(d1 >= empty1);

    // Exact comparisons for non-floating-point contained values.
    BOOST_TEST(i1 != i2);
    BOOST_TEST(i1 < i2);
    BOOST_TEST(i1 == 5);

    // Nested optionals delegate recursively.
    std::optional<std::optional<double> > nested1 = std::optional<double>(1.00);
    std::optional<std::optional<double> > nested2 = std::optional<double>(0.99);
    BOOST_TEST(nested1 == nested2);

    // Per-assertion tolerance manipulator.
    BOOST_TEST(o1 == o2, tt::tolerance(0.02));
}

BOOST_AUTO_TEST_CASE(optional_comparison_failures,
                     * utf::tolerance(0.02) * utf::expected_failures(8))
{
    double d1 = 1.00, d2 = 0.99;
    std::optional<double> o1 = 1.00, o2 = 0.99, o3 = 0.90, empty;
    BOOST_TEST(o1 != o2);
    BOOST_TEST(o1 < o2);
    BOOST_TEST(o1 == o3);
    BOOST_TEST(o1 != d2);
    BOOST_TEST(o1 < d2);
    BOOST_TEST(d2 > o1);
    BOOST_TEST(empty == d1);
    BOOST_TEST(empty == 0.0); // an unset optional is not close to zero
}

BOOST_AUTO_TEST_CASE(printing)
{
    std::ostringstream engaged;
    engaged << boost::test_tools::tt_detail::print_helper(std::make_optional(5));
    BOOST_TEST(engaged.str() == "std::optional<int>(5)");

    std::ostringstream empty;
    empty << boost::test_tools::tt_detail::print_helper(std::optional<int>{});
    BOOST_TEST(empty.str() == "std::optional<int>()");

    std::ostringstream nullopt;
    nullopt << boost::test_tools::tt_detail::print_helper(std::nullopt);
    BOOST_TEST(nullopt.str() == "std::nullopt");

    std::ostringstream custom;
    custom << boost::test_tools::tt_detail::print_helper(std::make_optional(custom_print_value{}));
    BOOST_TEST(custom.str().find("std::optional") == 0);
    BOOST_TEST(custom.str().find("(custom)") != std::string::npos);
}

// optional of a user-defined type with its own printing customization point
BOOST_AUTO_TEST_CASE(printing_user_defined_type)
{
    std::ostringstream custom;
    custom << boost::test_tools::tt_detail::print_helper(std::make_optional(custom_printing::value{42}));
    BOOST_TEST(custom.str().find("std::optional") == 0);
    BOOST_TEST(custom.str().find("(custom(42))") != std::string::npos);
}
