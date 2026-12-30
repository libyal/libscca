/*
 * Library compressed_block type test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_data.h"
#include "scca_test_functions.h"
#include "scca_test_libbfio.h"
#include "scca_test_libcerror.h"
#include "scca_test_libfcache.h"
#include "scca_test_libfdata.h"
#include "scca_test_libscca.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"
#include "scca_test_unused.h"

#include "../libscca/libscca_compressed_block.h"
#include "../libscca/libscca_definitions.h"
#include "../libscca/libscca_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

/* Tests the libscca_compressed_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_block_initialize(
     void )
{
	libcerror_error_t *error                     = NULL;
	libscca_compressed_block_t *compressed_block = NULL;
	int result                                   = 0;

	/* Test compressed_block initialization
	 */
	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_block",
	 compressed_block );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_block_free(
	          &compressed_block,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "compressed_block",
	 compressed_block );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_compressed_block_initialize(
	          NULL,
	          4096,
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

	compressed_block = (libscca_compressed_block_t *) 0x12345678UL;

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	compressed_block = NULL;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          0,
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

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          (size_t) SIZE_MAX + 1,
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

#if defined( HAVE_SCCA_TEST_MEMORY )

	/* Test libscca_compressed_block_initialize with malloc failing
	 */
	scca_test_malloc_attempts_before_fail = 0;

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	if( scca_test_malloc_attempts_before_fail != -1 )
	{
		scca_test_malloc_attempts_before_fail = -1;

		if( compressed_block != NULL )
		{
			libscca_compressed_block_free(
			 &compressed_block,
			 NULL );
		}
	}
	else
	{
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "compressed_block",
		 compressed_block );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libscca_compressed_block_initialize with memset failing
	 */
	scca_test_memset_attempts_before_fail = 0;

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          4096,
	          &error );

	if( scca_test_memset_attempts_before_fail != -1 )
	{
		scca_test_memset_attempts_before_fail = -1;

		if( compressed_block != NULL )
		{
			libscca_compressed_block_free(
			 &compressed_block,
			 NULL );
		}
	}
	else
	{
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "compressed_block",
		 compressed_block );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_block != NULL )
	{
		libscca_compressed_block_free(
		 &compressed_block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_compressed_block_free function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libscca_compressed_block_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libscca_compressed_block_read_file_io_handle and
 * libscca_compressed_block_read_element_data functions
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_block_read(
     void )
{
	uint8_t uncompressed_data[ 64 ]                = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 0 };
	uint8_t invalid_data[ 16 ]                     = { 0 };
	libbfio_handle_t *file_io_handle               = NULL;
	libcerror_error_t *error                       = NULL;
	libfcache_cache_t *cache                       = NULL;
	libfdata_list_t *list                          = NULL;
	libfdata_list_element_t *element               = NULL;
	libscca_compressed_block_t *compressed_block   = NULL;
	libscca_io_handle_t *io_handle                 = NULL;
	uint8_t *compressed_data                       = NULL;
	size_t compressed_data_size                    = 0;
	ssize_t read_count                             = 0;
	int element_index                              = 0;
	int result                                     = 0;

	/* Initialize test
	 */
	compressed_data = scca_test_data_compress_lzxpress_huffman(
	                   uncompressed_data,
	                   64,
	                   &compressed_data_size,
	                   &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_data",
	 compressed_data );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          compressed_data,
	          compressed_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_block_initialize(
	          &compressed_block,
	          64,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular read_file_io_handle
	 */
	read_count = libscca_compressed_block_read_file_io_handle(
	              compressed_block,
	              file_io_handle,
	              0,
	              compressed_data_size,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) compressed_data_size );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_file_io_handle error cases
	 */
	read_count = libscca_compressed_block_read_file_io_handle(
	              NULL,
	              file_io_handle,
	              0,
	              compressed_data_size,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libscca_compressed_block_read_file_io_handle(
	              compressed_block,
	              file_io_handle,
	              0,
	              0,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libscca_compressed_block_read_file_io_handle(
	              compressed_block,
	              file_io_handle,
	              0,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libscca_compressed_block_read_file_io_handle(
	              compressed_block,
	              NULL,
	              0,
	              compressed_data_size,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test read_element_data error cases
	 */
	result = libscca_io_handle_initialize(
	          &io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_block_read_element_data(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          compressed_data_size,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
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

	io_handle->file_type = LIBSCCA_FILE_TYPE_UNCOMPRESSED;

	result = libscca_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          compressed_data_size,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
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

	io_handle->file_type = LIBSCCA_FILE_TYPE_COMPRESSED_WINDOWS10;

	result = libscca_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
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

	result = libscca_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          compressed_data_size,
	          0,
	          0,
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

	result = libscca_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          compressed_data_size,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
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

	/* Test read_element_data with valid list element and cache
	 */
	result = libfdata_list_initialize(
	          &list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libscca_compressed_block_read_element_data,
	          NULL,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &cache,
	          1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element_with_mapped_size(
	          list,
	          &element_index,
	          0,
	          0,
	          (size64_t) compressed_data_size,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          64,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_list_element_by_index(
	          list,
	          0,
	          &element,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_block_read_element_data(
	          io_handle,
	          file_io_handle,
	          element,
	          (libfdata_cache_t *) cache,
	          0,
	          0,
	          (size64_t) compressed_data_size,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test corrupt compressed block decompression failure
	 */
	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libscca_compressed_block_read_file_io_handle(
	              compressed_block,
	              file_io_handle,
	              0,
	              16,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_list_free(
	          &list,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_io_handle_free(
	          &io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_compressed_block_free(
	          &compressed_block,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 compressed_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( list != NULL )
	{
		libfdata_list_free(
		 &list,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libscca_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( compressed_block != NULL )
	{
		libscca_compressed_block_free(
		 &compressed_block,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( compressed_data != NULL )
	{
		memory_free(
		 compressed_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

	SCCA_TEST_RUN(
	 "libscca_compressed_block_initialize",
	 scca_test_compressed_block_initialize );

	SCCA_TEST_RUN(
	 "libscca_compressed_block_free",
	 scca_test_compressed_block_free );

	SCCA_TEST_RUN(
	 "libscca_compressed_block_read",
	 scca_test_compressed_block_read );

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

