// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

#define BOOST_TEST_MODULE junit_duration
#include <boost/test/unit_test.hpp>
#include <boost/test/output/junit_log_formatter.hpp>
#include <boost/test/results_collector.hpp>

#include <sstream>
#include <string>

using namespace boost::unit_test;

void sample() {}

BOOST_AUTO_TEST_CASE( junit_times_are_decimal_seconds )
{
    test_suite* ts = BOOST_TEST_SUITE( "timed suite" );
    test_case* tc = BOOST_TEST_CASE( sample );
    ts->add( tc );

    // Use known microsecond durations rather than depending on the test clock.
    results_collector.test_unit_start( *ts );
    results_collector.test_unit_start( *tc );
    results_collector.test_unit_finish( *tc, 1 );
    results_collector.test_unit_finish( *ts, 1234567 );

    output::junit_log_formatter formatter;
    std::ostringstream report;
    formatter.log_start( report, 1 );
    formatter.test_unit_start( report, *ts );
    formatter.test_unit_start( report, *tc );
    formatter.test_unit_finish( report, *tc, 1 );
    formatter.test_unit_finish( report, *ts, 1234567 );
    formatter.log_finish( report );

    BOOST_TEST( report.str().find( "time=\"0.000001\"" ) != std::string::npos );
    BOOST_TEST( report.str().find( "time=\"1.234567\"" ) != std::string::npos );
}
