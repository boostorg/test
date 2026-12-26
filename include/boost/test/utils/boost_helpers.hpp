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

// BOOST_TEST_CURRENT_FUNCTION: the signature of the enclosing function, including its template
// arguments, on the compilers that provide it, and the name of the function otherwise.
#if defined(__GNUC__) || defined(__clang__)
#  define BOOST_TEST_CURRENT_FUNCTION __PRETTY_FUNCTION__
#elif defined(_MSC_VER)
#  define BOOST_TEST_CURRENT_FUNCTION __FUNCSIG__
#else
#  define BOOST_TEST_CURRENT_FUNCTION __func__
#endif

#endif /* BOOST_TEST_BOOST_HELPERS_HPP__ */
