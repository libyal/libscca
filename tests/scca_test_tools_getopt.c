/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_libcerror.h"
#include "scca_test_macros.h"
#include "scca_test_unused.h"

#include "../sccatools/sccatools_getopt.h"

/* Test options containing an option with an argument, an option without an argument,
 * an option without help text and a positional argument
 */
sccatools_option_t scca_test_tools_getopt_options1[] = {
	{ 'a', "alpha", "The alpha option" },
	{ 'b', NULL, "The beta option" },
	{ 'c', "charlie", NULL },
	{ 0, NULL, "The positional argument" } };

sccatools_option_t scca_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source file to process" } };

/* Tests the sccatools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_getopt_wrapped_fprint(
     void )
{
	FILE *stream       = NULL;
	size_t text_length = 0;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	text_length = narrow_string_length(
	               "The text that is wrapped over multiple lines." );

	sccatools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 "The text that is wrapped over multiple lines.",
	 text_length );

	sccatools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 0 );

	sccatools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 "The text that is wrapped over multiple lines.",
	 text_length );

	sccatools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 "The text that is wrapped over multiple lines.",
	 text_length );

	text_length = narrow_string_length(
	               "The text that is wrapped over multiple lines using a small maximum line length." );

	sccatools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "  ",
	 "The text that is wrapped over multiple lines using a small maximum line length.",
	 text_length );

	text_length = narrow_string_length(
	               "The text that is wrapped over multiple lines using a start line index." );

	sccatools_getopt_wrapped_fprint(
	 stream,
	 80,
	 4,
	 "  ",
	 "The text that is wrapped over multiple lines using a start line index.",
	 text_length );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the sccatools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_getopt_usage_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	sccatools_getopt_usage_fprint(
	 NULL,
	 "sccatest",
	 "The description of the test program.",
	 scca_test_tools_getopt_options1,
	 sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ) );

	sccatools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "The description of the test program.",
	 scca_test_tools_getopt_options1,
	 sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ) );

	sccatools_getopt_usage_fprint(
	 stream,
	 "sccatest",
	 "The description of the test program.",
	 NULL,
	 0 );

	sccatools_getopt_usage_fprint(
	 stream,
	 "sccatest",
	 NULL,
	 scca_test_tools_getopt_options1,
	 sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ) );

	sccatools_getopt_usage_fprint(
	 stream,
	 "sccatest",
	 "The description of the test program.",
	 scca_test_tools_getopt_options1,
	 sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ) );

	sccatools_getopt_usage_fprint(
	 stream,
	 "sccatest",
	 "The description of the test program.",
	 scca_test_tools_getopt_options1,
	 0 );

	sccatools_getopt_usage_fprint(
	 stream,
	 "sccatest",
	 "The description of the test program.",
	 scca_test_tools_getopt_options2,
	 sizeof( scca_test_tools_getopt_options2 ) / sizeof( sccatools_option_t ) );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the sccatools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_getopt_get_options_string(
     void )
{
	const system_character_t expected_options_string[] = { 'a', ':', 'b', 0 };
	system_character_t options_string[ 16 ]            = { 0 };
	int result                                         = 0;

	/* Test error cases
	 */
	result = sccatools_getopt_get_options_string(
	          NULL,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ),
	          NULL,
	          0 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ),
	          options_string,
	          1 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ),
	          options_string,
	          2 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ),
	          options_string,
	          3 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test regular cases
	 */
	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          sizeof( scca_test_tools_getopt_options1 ) / sizeof( sccatools_option_t ),
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          options_string,
	          expected_options_string,
	          sizeof( expected_options_string ) );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = sccatools_getopt_get_options_string(
	          scca_test_tools_getopt_options1,
	          0,
	          options_string,
	          sizeof( options_string ) / sizeof( system_character_t ) );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc SCCA_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] SCCA_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc SCCA_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] SCCA_TEST_ATTRIBUTE_UNUSED )
#endif
{
	SCCA_TEST_UNREFERENCED_PARAMETER( argc )
	SCCA_TEST_UNREFERENCED_PARAMETER( argv )

	SCCA_TEST_RUN(
	 "sccatools_getopt_wrapped_fprint",
	 scca_test_tools_getopt_wrapped_fprint );

	SCCA_TEST_RUN(
	 "sccatools_getopt_usage_fprint",
	 scca_test_tools_getopt_usage_fprint );

	SCCA_TEST_RUN(
	 "sccatools_getopt_get_options_string",
	 scca_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
