// Copyright 2026 Boost.Test contributors
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Check the log output produced by failing std::optional assertions.
// This is a run-fail test: the outer test reports an error only when the
// expected assertions failed and their log output matches the baseline.
// Otherwise it exits successfully, making the run-fail target fail.

#define BOOST_TEST_MODULE cxx_std_optional_support_fail
#include <boost/test/unit_test.hpp>
#include <boost/test/unit_test_log.hpp>
#include <boost/test/framework.hpp>
#include <boost/test/results_collector.hpp>
#include <boost/test/unit_test_parameters.hpp>

#include <iostream>
#include <optional>
#include <string>

#include "../framework-ts/logger-for-tests.hpp"

namespace utf = boost::unit_test;

namespace {

#line 40
void optional_failures()
{
    std::optional<int> a = 1, b = 2;
    BOOST_TEST(a == b);
    BOOST_TEST(std::make_optional(5) == std::nullopt);
    BOOST_TEST(std::optional<int>{} == std::make_optional(5));

    std::optional<double> x = 1.00, y = 0.90;
    BOOST_TEST(x == y, boost::test_tools::tolerance(0.02));
    BOOST_TEST(x == 0.90, boost::test_tools::tolerance(0.02));
}
#line 50

std::string get_pattern_file_name()
{
    const std::string pattern_name = "cxx17-optional-support-fail.pattern";
    for( int i = 0; i < utf::framework::master_test_suite().argc; ++i ) {
        std::string const arg = utf::framework::master_test_suite().argv[i];
        if( arg.find( pattern_name ) != std::string::npos )
            return arg;
    }
    return utf::runtime_config::save_pattern()
        ? pattern_name
        : "./baseline-outputs/" + pattern_name;
}

} // namespace

BOOST_AUTO_TEST_CASE( log_output_matches_pattern )
{
    std::string const pattern_file_name = get_pattern_file_name();
    output_test_stream_for_loggers test_output( pattern_file_name,
                                                !utf::runtime_config::save_pattern(),
                                                true,
                                                __FILE__ );

    utf::test_suite* ts = BOOST_TEST_SUITE( "optional failures" );
    ts->add( BOOST_TEST_CASE( &optional_failures ) );
    ts->p_default_status.value = utf::test_unit::RS_ENABLED;

    {
        log_setup_teardown holder( test_output, utf::OF_CLF, utf::log_successful_tests );
        utf::framework::finalize_setup_phase( ts->p_id );
        utf::framework::run( ts->p_id, false );
    }

    boost::test_tools::assertion_result match_result = test_output.match_pattern( true );
    bool const matched = static_cast<bool>( match_result );
    bool const failed = utf::results_collector.results( ts->p_id ).result_code() != 0;

    if( failed && matched ) {
        // The inner assertions were expected to fail and their log output matched
        // the baseline: report a failure so that this run-fail test succeeds.
        BOOST_ERROR( "expected std::optional assertion failures" );
    }
    else {
        // Do not fail the test module, so that run-fail considers the test as failed.
        boost::test_tools::assertion_result const& const_match_result = match_result;
        std::cerr << "Unexpected result: failed=" << failed
                  << ", matched=" << matched;
        if( !matched )
            std::cerr << "\n" << const_match_result.message();
        std::cerr << std::endl;
    }
}
