//  (C) Copyright Raffi Enficiaud 2019.
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)

//  See http://www.boost.org/libs/test for the library home page.
//
//! @file
//! Defines C++11 support indirections
// ***************************************************************************

#ifndef BOOST_TEST_BOOST_HELPERS_HPP__
#define BOOST_TEST_BOOST_HELPERS_HPP__

#include <type_traits>

// BOOST_TEST_CURRENT_FUNCTION: the signature of the enclosing function, including its template
// arguments, on the compilers that provide it, and the name of the function otherwise.
#if defined(__GNUC__) || defined(__clang__)
#  define BOOST_TEST_CURRENT_FUNCTION __PRETTY_FUNCTION__
#elif defined(_MSC_VER)
#  define BOOST_TEST_CURRENT_FUNCTION __FUNCSIG__
#else
#  define BOOST_TEST_CURRENT_FUNCTION __func__
#endif

namespace boost {
namespace unit_test {
namespace ut_detail {

// call_param_type<T>::type: the type of a function parameter receiving a T, which is T const for the
// arithmetic, pointer and enumeration types and T const& otherwise.
template<typename T>
struct call_param_type
: std::conditional<std::is_arithmetic<T>::value || std::is_pointer<T>::value || std::is_enum<T>::value,
                   T const,
                   T const&> {};

// base_from_member<MemberType>: a base class holding a member, for a member that should be initialized
// before another base class, such as the buffer given to the constructor of a stream.
template<typename MemberType>
struct base_from_member {
    MemberType member;
};

} // namespace ut_detail
} // namespace unit_test
} // namespace boost

#endif /* BOOST_TEST_BOOST_HELPERS_HPP__ */
