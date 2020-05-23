//  (C) Copyright Gennadiy Rozental 2001.
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)

//  See http://www.boost.org/libs/test for the library home page.
//
//! @file
//! Defines the is_cstring type trait
// ***************************************************************************

#ifndef BOOST_TEST_UTILS_IS_CSTRING_HPP
#define BOOST_TEST_UTILS_IS_CSTRING_HPP

// Boost
#include <boost/test/utils/boost_helpers.hpp>
#include <type_traits>

#include <boost/test/utils/basic_cstring/basic_cstring_fwd.hpp>
#include <string>

#if defined(BOOST_TEST_STRING_VIEW)
#include <string_view>
#endif

//____________________________________________________________________________//

namespace boost {
namespace unit_test {

// ************************************************************************** //
// **************                  is_cstring                  ************** //
// ************************************************************************** //

namespace ut_detail {

template<typename T>
struct is_cstring_impl : public std::false_type {};

template<typename T>
struct is_cstring_impl<T const*> : public is_cstring_impl<T*> {};

template<typename T>
struct is_cstring_impl<T const* const> : public is_cstring_impl<T*> {};

template<>
struct is_cstring_impl<char*> : public std::true_type {};

template<>
struct is_cstring_impl<wchar_t*> : public std::true_type {};

template <typename T, bool is_cstring = is_cstring_impl<typename std::decay<T>::type>::value >
struct deduce_cstring_transform_impl;

template <typename T, bool is_cstring >
struct deduce_cstring_transform_impl<T&, is_cstring> : public deduce_cstring_transform_impl<T, is_cstring>{};

template <typename T, bool is_cstring >
struct deduce_cstring_transform_impl<T const, is_cstring> : public deduce_cstring_transform_impl<T, is_cstring>{};

template <typename T>
struct deduce_cstring_transform_impl<T, true> {
    typedef typename std::add_const<
        typename std::remove_pointer<
            typename std::decay<T>::type
        >::type
    >::type U;
    typedef boost::unit_test::basic_cstring<U> type;
};

template <typename T>
struct deduce_cstring_transform_impl< T, false > {
    typedef typename
        std::remove_const<
            typename std::remove_reference<T>::type
        >::type type;
};

template <typename T>
struct deduce_cstring_transform_impl< std::basic_string<T, std::char_traits<T> >, false > {
    typedef boost::unit_test::basic_cstring<typename std::add_const<T>::type> type;
};

#if defined(BOOST_TEST_STRING_VIEW)
template <typename T>
struct deduce_cstring_transform_impl< std::basic_string_view<T, std::char_traits<T> >, false > {
private:
    using sv_t = std::basic_string_view<T, std::char_traits<T> > ;
  
public:
    using type = stringview_cstring_helper<typename std::add_const<T>::type, sv_t>;
};
#endif

} // namespace ut_detail

template<typename T>
struct is_cstring : public ut_detail::is_cstring_impl<typename std::decay<T>::type> {};

template<typename T, bool is_cstring = is_cstring<typename std::decay<T>::type>::value >
struct is_cstring_comparable: public std::false_type {};

template<typename T>
struct is_cstring_comparable< T, true > : public std::true_type {};

template<typename T>
struct is_cstring_comparable< std::basic_string<T, std::char_traits<T> >, false > : public std::true_type {};

#if defined(BOOST_TEST_STRING_VIEW)
template<typename T>
struct is_cstring_comparable< std::basic_string_view<T, std::char_traits<T> >, false > : public std::true_type {};
#endif

template<typename T>
struct is_cstring_comparable< boost::unit_test::basic_cstring<T>, false > : public std::true_type {};

template <class T>
struct deduce_cstring_transform {
    typedef typename
        std::remove_const<
            typename std::remove_reference<T>::type
        >::type U;
    typedef typename ut_detail::deduce_cstring_transform_impl<typename std::decay<U>::type>::type type;
};

} // namespace unit_test
} // namespace boost

#endif // BOOST_TEST_UTILS_IS_CSTRING_HPP
