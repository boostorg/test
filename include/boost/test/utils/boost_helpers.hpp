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

#if !defined(BOOST_TEST_CONFIG_HPP_071894GER)
/// @todo make it MSVC as well
#warning "including without config"
#endif

#if !defined(BOOST_TEST_USE_BOOST)
    #if (__cplusplus < 201103L)
        #define BOOST_TEST_USE_BOOST 1
#error
    #else
        #define BOOST_TEST_USE_BOOST 0
    #endif
#endif


// include boost/config if we are using boost
#if BOOST_TEST_USE_BOOST==1
  #include <boost/config.hpp>
#else
  #if (__cplusplus < 201103L)
    #error "Cannot use BOOST_TEST_USE_BOOST==0 for pre-C++11 compilers"
  #endif
#endif

// ************************************************************************** //
// **************               macro indirections             ************** //
// ************************************************************************** //

#if BOOST_TEST_USE_BOOST==1
  #include <boost/detail/workaround.hpp>
#else
  #define BOOST_WORKAROUND(x, y) (x) != 0 && (x y)
  #define BOOST_TESTED_AT(x) != ((x) - (x))
#endif

// BOOST_TEST_ATTRIBUTE_UNUSED <-> BOOST_ATTRIBUTE_UNUSED
#if BOOST_TEST_USE_BOOST==1
  // from boost/config
  #define BOOST_TEST_ATTRIBUTE_UNUSED BOOST_ATTRIBUTE_UNUSED
#else
  // clang
  #define BOOST_TEST_ATTRIBUTE_UNUSED __attribute__((__unused__))
#endif

// BOOST_TEST_VERSION <-> BOOST_VERSION
#if BOOST_TEST_USE_BOOST==1
  #include <boost/version.hpp>
  #define BOOST_TEST_VERSION BOOST_VERSION
#else
  #define BOOST_TEST_VERSION 107401
#endif

// BOOST_TEST_DEDUCED_TYPENAME <-> BOOST_DEDUCED_TYPENAME
#if BOOST_TEST_USE_BOOST==1
  #define BOOST_TEST_DEDUCED_TYPENAME BOOST_DEDUCED_TYPENAME
  #define BOOST_TEST_CTOR_TYPENAME BOOST_CTOR_TYPENAME
#else
  #define BOOST_TEST_DEDUCED_TYPENAME typename
  #define BOOST_TEST_CTOR_TYPENAME typename
#endif

#if BOOST_TEST_USE_BOOST==1
    #define BOOST_TEST_DELETED_FUNCTION BOOST_DELETED_FUNCTION
    #define BOOST_TEST_DEFAULTED_FUNCTION BOOST_DEFAULTED_FUNCTION
#else
#   define BOOST_TEST_DELETED_FUNCTION(fun) fun = delete;
#   define BOOST_TEST_DEFAULTED_FUNCTION(fun, body) fun = default;
#endif


#if BOOST_TEST_USE_BOOST==0
#  define BOOST_SYMBOL_EXPORT __attribute__((__visibility__("default")))
#  define BOOST_SYMBOL_VISIBLE __attribute__((__visibility__("default")))
#endif



// ************************************************************************** //
// **************               function indirections          ************** //
// ************************************************************************** //

// BOOST_TEST_FUNCTION <-> std::function/boost::function
#if BOOST_TEST_USE_BOOST==1
  #include <boost/function/function0.hpp>
  #include <boost/function/function1.hpp>
  #include <boost/function/function2.hpp>
  #define BOOST_TEST_FUNCTION boost::function
#else
  #include <functional>
  #define BOOST_TEST_FUNCTION std::function
#endif





#define BOOST_TEST_PLATFORM BOOST_PLATFORM

// static_assert with or without message
// addressof
// bind

// BOOST_NO_EXCEPTIONS


// BOOST_NORETURN
#if !defined(BOOST_NORETURN)
#  if defined(__has_cpp_attribute)
#    if __has_cpp_attribute(noreturn)
#      define BOOST_NORETURN [[noreturn]]
#    endif
#  elif defined(_MSC_VER)
#    define BOOST_NORETURN __declspec(noreturn)
#  elif defined(__GNUC__) || defined(__CODEGEARC__) && defined(__clang__)
#    define BOOST_NORETURN __attribute__ ((__noreturn__))
#  endif
#endif

// BOOST_COMPILER
// BOOST_STDLIB
// BOOST_FALLTHROUGH
// BOOST_NO_FENV_H

// BOOST_DELETED_FUNCTION
// BOOST_DEFAULTED_FUNCTION

// boost::conditional

#define BOOST_TEST_STRINGIZE(X) BOOST_TEST_DO_STRINGIZE_PRIVATE(X)
#define BOOST_TEST_DO_STRINGIZE_PRIVATE(X) #X

//
#define BOOST_TEST_JOIN(X, Y) BOOST_TEST_DO_JOIN_PRIVATE(X, Y)
#define BOOST_TEST_DO_JOIN_PRIVATE(X, Y) BOOST_TEST_DO_JOIN_PRIVATE2(X,Y)
#define BOOST_TEST_DO_JOIN_PRIVATE2(X, Y) X##Y




#endif /* BOOST_TEST_BOOST_HELPERS_HPP__ */
