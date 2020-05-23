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

#include <ios>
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

// ios_base_state_saver: saves the formatting flags, the precision and the field width of a stream, and
// restores them when restore() is called and on destruction.
class ios_base_state_saver {
public:
    explicit ios_base_state_saver( std::ios_base& stream )
    : m_stream( stream )
    , m_flags( stream.flags() )
    , m_precision( stream.precision() )
    , m_width( stream.width() )
    {}

    ios_base_state_saver( ios_base_state_saver const& ) = delete;
    ios_base_state_saver& operator=( ios_base_state_saver const& ) = delete;

    ~ios_base_state_saver()     { restore(); }

    void restore()
    {
        m_stream.width( m_width );
        m_stream.precision( m_precision );
        m_stream.flags( m_flags );
    }

private:
    std::ios_base&          m_stream;
    std::ios_base::fmtflags m_flags;
    std::streamsize         m_precision;
    std::streamsize         m_width;
};

} // namespace ut_detail
} // namespace unit_test
} // namespace boost

#include <boost/test/detail/config.hpp>

#if (__cplusplus < 201103L)
  #define BOOST_TEST_USE_BOOST
#endif

#undef BOOST_NO_CXX11_HDR_FUNCTIONAL


#if defined(BOOST_NO_CXX11_HDR_FUNCTIONAL)
#include <boost/function/function0.hpp>
#else
#include <functional>
#endif


// std::function abstract
#if defined(BOOST_NO_CXX11_HDR_FUNCTIONAL)
#define BOOST_TEST_FUNCTION boost::function
#else
#define BOOST_TEST_FUNCTION std::function
#endif




#if !defined(BOOST_TEST_USE_BOOST)
#define BOOST_DEDUCED_TYPENAME typename
#define BOOST_CTOR_TYPENAME typename
#endif

// boost::ref
// static_assert with or without message
// addressof
// shared_ptr
// bind




#endif /* BOOST_TEST_BOOST_HELPERS_HPP__ */
