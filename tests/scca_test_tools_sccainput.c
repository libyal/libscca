/*
 * Tools sccainput functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_libcerror.h"
#include "scca_test_libscca.h"
#include "scca_test_macros.h"
#include "scca_test_unused.h"

#include "../sccatools/sccainput.h"

/* Tests the sccainput_determine_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_sccainput_determine_ascii_codepage(
     void )
{
	const system_character_t *valid_strings[] = {
		_SYSTEM_STRING( "ascii" ),
		_SYSTEM_STRING( "windows-874" ),
		_SYSTEM_STRING( "windows_874" ),
		_SYSTEM_STRING( "windows-932" ),
		_SYSTEM_STRING( "windows-936" ),
		_SYSTEM_STRING( "windows-1250" ),
		_SYSTEM_STRING( "windows-1251" ),
		_SYSTEM_STRING( "windows-1252" ),
		_SYSTEM_STRING( "windows-1253" ),
		_SYSTEM_STRING( "windows-1254" ),
		_SYSTEM_STRING( "windows-1255" ),
		_SYSTEM_STRING( "windows-1256" ),
		_SYSTEM_STRING( "windows-1257" ),
		_SYSTEM_STRING( "windows-1258" ),
#if defined( HAVE_ISO_CODEPAGES )
		_SYSTEM_STRING( "iso-8859-1" ),
		_SYSTEM_STRING( "iso_8859_2" ),
		_SYSTEM_STRING( "iso-8859-3" ),
		_SYSTEM_STRING( "iso-8859-4" ),
		_SYSTEM_STRING( "iso-8859-5" ),
		_SYSTEM_STRING( "iso-8859-6" ),
		_SYSTEM_STRING( "iso-8859-7" ),
		_SYSTEM_STRING( "iso-8859-8" ),
		_SYSTEM_STRING( "iso-8859-9" ),
		_SYSTEM_STRING( "iso-8859-10" ),
		_SYSTEM_STRING( "iso-8859-11" ),
		_SYSTEM_STRING( "iso-8859-13" ),
		_SYSTEM_STRING( "iso-8859-14" ),
		_SYSTEM_STRING( "iso-8859-15" ),
		_SYSTEM_STRING( "iso-8859-16" ),
#endif
		NULL };
	int expected_codepages[]                  = {
		LIBSCCA_CODEPAGE_ASCII,
		LIBSCCA_CODEPAGE_WINDOWS_874,
		LIBSCCA_CODEPAGE_WINDOWS_874,
		LIBSCCA_CODEPAGE_WINDOWS_932,
		LIBSCCA_CODEPAGE_WINDOWS_936,
		LIBSCCA_CODEPAGE_WINDOWS_1250,
		LIBSCCA_CODEPAGE_WINDOWS_1251,
		LIBSCCA_CODEPAGE_WINDOWS_1252,
		LIBSCCA_CODEPAGE_WINDOWS_1253,
		LIBSCCA_CODEPAGE_WINDOWS_1254,
		LIBSCCA_CODEPAGE_WINDOWS_1255,
		LIBSCCA_CODEPAGE_WINDOWS_1256,
		LIBSCCA_CODEPAGE_WINDOWS_1257,
		LIBSCCA_CODEPAGE_WINDOWS_1258,
#if defined( HAVE_ISO_CODEPAGES )
		LIBSCCA_CODEPAGE_ISO_8859_1,
		LIBSCCA_CODEPAGE_ISO_8859_2,
		LIBSCCA_CODEPAGE_ISO_8859_3,
		LIBSCCA_CODEPAGE_ISO_8859_4,
		LIBSCCA_CODEPAGE_ISO_8859_5,
		LIBSCCA_CODEPAGE_ISO_8859_6,
		LIBSCCA_CODEPAGE_ISO_8859_7,
		LIBSCCA_CODEPAGE_ISO_8859_8,
		LIBSCCA_CODEPAGE_ISO_8859_9,
		LIBSCCA_CODEPAGE_ISO_8859_10,
		LIBSCCA_CODEPAGE_ISO_8859_11,
		LIBSCCA_CODEPAGE_ISO_8859_13,
		LIBSCCA_CODEPAGE_ISO_8859_14,
		LIBSCCA_CODEPAGE_ISO_8859_15,
		LIBSCCA_CODEPAGE_ISO_8859_16,
#endif
		0 };
	const system_character_t *invalid_strings[] = {
		_SYSTEM_STRING( "" ),
		_SYSTEM_STRING( "unknown" ),
		_SYSTEM_STRING( "windows+874" ),
		_SYSTEM_STRING( "windows-999" ),
		_SYSTEM_STRING( "windows-9999" ),
		_SYSTEM_STRING( "iso+8859-1" ),
		_SYSTEM_STRING( "iso-8859+1" ),
		_SYSTEM_STRING( "iso-8859-0" ),
		_SYSTEM_STRING( "iso-8859-99" ),
		NULL };

	libcerror_error_t *error = NULL;
	int ascii_codepage       = 0;
	int result               = 0;
	int string_index         = 0;

	/* Test error cases
	 */
	result = sccainput_determine_ascii_codepage(
	          NULL,
	          &ascii_codepage,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = sccainput_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	for( string_index = 0;
	     valid_strings[ string_index ] != NULL;
	     string_index++ )
	{
		ascii_codepage = 0;

		result = sccainput_determine_ascii_codepage(
		          valid_strings[ string_index ],
		          &ascii_codepage,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "ascii_codepage",
		 ascii_codepage,
		 expected_codepages[ string_index ] );
	}
	/* Test unsupported values
	 */
	for( string_index = 0;
	     invalid_strings[ string_index ] != NULL;
	     string_index++ )
	{
		result = sccainput_determine_ascii_codepage(
		          invalid_strings[ string_index ],
		          &ascii_codepage,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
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
	 "sccainput_determine_ascii_codepage",
	 scca_test_tools_sccainput_determine_ascii_codepage );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
