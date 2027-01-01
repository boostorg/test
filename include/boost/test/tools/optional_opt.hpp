//  (C) Copyright 2026 Boost.Test contributors
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)

//  See http://www.boost.org/libs/test for the library home page.
//
//!@file
//!@brief Comparison operators for std::optional
// ***************************************************************************

#ifndef BOOST_TEST_TOOLS_OPTIONAL_OP_HPP_010226GER
#define BOOST_TEST_TOOLS_OPTIONAL_OP_HPP_010226GER

// Boost.Test
#include <boost/test/tools/assertion.hpp>

#if !defined(BOOST_NO_CXX17_HDR_OPTIONAL)
#include <optional>
#include <type_traits>
#endif

#include <boost/test/detail/suppress_warnings.hpp>

//____________________________________________________________________________//

namespace boost {
namespace test_tools {
namespace assertion {
namespace op {

#if !defined(BOOST_NO_CXX17_HDR_OPTIONAL)

namespace optional_detail {

template<typename T>
struct is_std_optional : std::false_type {};

template<typename T>
struct is_std_optional<std::optional<T> > : std::true_type {};

template<typename T>
struct is_std_nullopt : std::is_same<typename std::decay<T>::type, std::nullopt_t> {};

template<typename T>
struct is_non_optional_operand : std::integral_constant<
    bool,
    !is_std_optional<typename std::decay<T>::type>::value &&
    !is_std_nullopt<T>::value> {};

} // namespace optional_detail

// ************************************************************************** //
// **************             optional comparison             ************** //
// ************************************************************************** //
// Comparison operators for std::optional operands. When the optional
// operand(s) hold a value, the comparison is delegated to the underlying
// values, so that tolerance-based floating point comparisons apply. If an
// optional has no value, the native std::optional comparison is used.

#define DEFINE_OPTIONAL_COMPARISON( oper, name, rev, name_inverse )       \
template<typename T, typename U>                                          \
struct name<std::optional<T>, std::optional<U>, void> {                   \
public:                                                                   \
    typedef assertion_result result_type;                                 \
    typedef name_inverse<std::optional<T>, std::optional<U> > inverse;    \
                                                                          \
    static assertion_result                                               \
    eval( std::optional<T> const& lhs, std::optional<U> const& rhs )      \
    {                                                                     \
        if( lhs && rhs )                                                  \
            return name<T, U>::eval( *lhs, *rhs );                        \
        return assertion_result( lhs oper rhs );                          \
    }                                                                     \
                                                                          \
    template<typename PrevExprType>                                       \
    static void                                                           \
    report( std::ostream& ostr,                                           \
            PrevExprType const& lhs,                                      \
            std::optional<U> const& rhs )                                 \
    {                                                                     \
        lhs.report( ostr );                                               \
        ostr << revert()                                                  \
             << tt_detail::print_helper( rhs );                           \
    }                                                                     \
                                                                          \
    static char const* forward()                                          \
    { return " " #oper " "; }                                             \
    static char const* revert()                                           \
    { return " " #rev " "; }                                              \
};                                                                        \
                                                                          \
template<typename T, typename U>                                          \
struct name<std::optional<T>, U, typename std::enable_if<                 \
    optional_detail::is_non_optional_operand<U>::value>::type> {          \
public:                                                                   \
    typedef assertion_result result_type;                                 \
    typedef name_inverse<std::optional<T>, U> inverse;                    \
                                                                          \
    static assertion_result                                               \
    eval( std::optional<T> const& lhs, U const& rhs )                     \
    {                                                                     \
        if( lhs )                                                         \
            return name<T, U>::eval( *lhs, rhs );                         \
        return assertion_result( lhs oper rhs );                          \
    }                                                                     \
                                                                          \
    template<typename PrevExprType>                                       \
    static void                                                           \
    report( std::ostream& ostr,                                           \
            PrevExprType const& lhs,                                      \
            U const& rhs )                                                \
    {                                                                     \
        lhs.report( ostr );                                               \
        ostr << revert()                                                  \
             << tt_detail::print_helper( rhs );                           \
    }                                                                     \
                                                                          \
    static char const* forward()                                          \
    { return " " #oper " "; }                                             \
    static char const* revert()                                           \
    { return " " #rev " "; }                                              \
};                                                                        \
                                                                          \
template<typename T, typename U>                                          \
struct name<U, std::optional<T>, typename std::enable_if<                 \
    optional_detail::is_non_optional_operand<U>::value>::type> {          \
public:                                                                   \
    typedef assertion_result result_type;                                 \
    typedef name_inverse<U, std::optional<T> > inverse;                   \
                                                                          \
    static assertion_result                                               \
    eval( U const& lhs, std::optional<T> const& rhs )                     \
    {                                                                     \
        if( rhs )                                                         \
            return name<U, T>::eval( lhs, *rhs );                         \
        return assertion_result( lhs oper rhs );                          \
    }                                                                     \
                                                                          \
    template<typename PrevExprType>                                       \
    static void                                                           \
    report( std::ostream& ostr,                                           \
            PrevExprType const& lhs,                                      \
            std::optional<T> const& rhs )                                 \
    {                                                                     \
        lhs.report( ostr );                                               \
        ostr << revert()                                                  \
             << tt_detail::print_helper( rhs );                           \
    }                                                                     \
                                                                          \
    static char const* forward()                                          \
    { return " " #oper " "; }                                             \
    static char const* revert()                                           \
    { return " " #rev " "; }                                              \
};                                                                        \
/**/

BOOST_TEST_FOR_EACH_COMP_OP( DEFINE_OPTIONAL_COMPARISON )
#undef DEFINE_OPTIONAL_COMPARISON

#endif // !defined(BOOST_NO_CXX17_HDR_OPTIONAL)

//____________________________________________________________________________//

} // namespace op
} // namespace assertion
} // namespace test_tools
} // namespace boost

#include <boost/test/detail/enable_warnings.hpp>

#endif // BOOST_TEST_TOOLS_OPTIONAL_OP_HPP_010226GER
