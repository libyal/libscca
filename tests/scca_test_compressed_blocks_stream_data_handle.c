/*
 * Library compressed_blocks_stream_data_handle type test program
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

#include "scca_test_functions.h"
#include "scca_test_libbfio.h"
#include "scca_test_libcerror.h"
#include "scca_test_libfcache.h"
#include "scca_test_libfdata.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"
#include "scca_test_unused.h"

#include "../libscca/libscca_compressed_block.h"
#include "../libscca/libscca_compressed_blocks_stream.h"
#include "../libscca/libscca_definitions.h"
#include "../libscca/libscca_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

/* Tests the libscca_compressed_blocks_stream_data_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_blocks_stream_data_handle_initialize(
     void )
{
	libcerror_error_t *error                                    = NULL;
	libscca_compressed_blocks_stream_data_handle_t *data_handle = NULL;
	int result                                                  = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int number_of_malloc_fail_tests                             = 1;
	int number_of_memset_fail_tests                             = 1;
	int test_number                                             = 0;
#endif

	/* Test regular cases
	 */
	result = libscca_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_blocks_stream_data_handle_free(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_compressed_blocks_stream_data_handle_initialize(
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

	data_handle = (libscca_compressed_blocks_stream_data_handle_t *) 0x12345678UL;

	result = libscca_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	data_handle = NULL;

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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libscca_compressed_blocks_stream_data_handle_initialize with malloc failing
		 */
		scca_test_malloc_attempts_before_fail = test_number;

		result = libscca_compressed_blocks_stream_data_handle_initialize(
		          &data_handle,
		          &error );

		if( scca_test_malloc_attempts_before_fail != -1 )
		{
			scca_test_malloc_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libscca_compressed_blocks_stream_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

			SCCA_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libscca_compressed_blocks_stream_data_handle_initialize with memset failing
		 */
		scca_test_memset_attempts_before_fail = test_number;

		result = libscca_compressed_blocks_stream_data_handle_initialize(
		          &data_handle,
		          &error );

		if( scca_test_memset_attempts_before_fail != -1 )
		{
			scca_test_memset_attempts_before_fail = -1;

			if( data_handle != NULL )
			{
				libscca_compressed_blocks_stream_data_handle_free(
				 &data_handle,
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
			 "data_handle",
			 data_handle );

			SCCA_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_handle != NULL )
	{
		libscca_compressed_blocks_stream_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_compressed_blocks_stream_data_handle_free function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_blocks_stream_data_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libscca_compressed_blocks_stream_data_handle_free(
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

/* Tests the libscca_compressed_blocks_stream_data_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_blocks_stream_data_handle_read_segment_data(
     void )
{
	/* One LZXPRESS Huffman compressed block mapping to "ABCDEFGH" (8 bytes)
	 * consisting of a 256-byte code size table, where each of the 256
	 * literal symbols has a code size of 8 and the remaining 256 match
	 * symbols a code size of 0, followed by the 8-byte code stream
	 */
	uint8_t compressed_data[ 264 ] = { 0 };
	uint8_t code_size_table[ 256 ] = { 0 };
	uint8_t segment_data[ 16 ]     = { 0 };

	libcerror_error_t *error                                    = NULL;
	libscca_compressed_blocks_stream_data_handle_t *data_handle = NULL;
	libscca_io_handle_t *io_handle                              = NULL;
	libbfio_handle_t *file_io_handle                            = NULL;
	libfcache_cache_t *compressed_blocks_cache                  = NULL;
	libfdata_list_t *compressed_blocks_list                     = NULL;
	void *memcpy_result                                         = NULL;
	ssize_t read_count                                          = 0;
	int element_index                                           = 0;
	int table_index                                             = 0;
	int result                                                  = 0;

	/* Initialize test
	 */
	for( table_index = 0;
	     table_index < 128;
	     table_index++ )
	{
		code_size_table[ table_index ] = 0x88;
	}
	memcpy_result = memory_copy(
	                 compressed_data,
	                 code_size_table,
	                 sizeof( uint8_t ) * 256 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	/* The code stream contains one 8-bit code per byte, the codes are
	 * consumed most-significant bit first from 16-bit little-endian
	 * words, hence the decoded literal bytes are stored as swapped
	 * byte pairs
	 */
	memcpy_result = memory_copy(
	                 &( compressed_data[ 256 ] ),
	                 "\x42\x41\x44\x43\x46\x45\x48\x47",
	                 sizeof( uint8_t ) * 8 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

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

	io_handle->file_type = LIBSCCA_FILE_TYPE_COMPRESSED_WINDOWS10;

	result = libfdata_list_initialize(
	          &compressed_blocks_list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libscca_compressed_block_read_element_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element_with_mapped_size(
	          compressed_blocks_list,
	          &element_index,
	          0,
	          0,
	          264,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          8,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &compressed_blocks_cache,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->compressed_blocks_list  = compressed_blocks_list;
	data_handle->compressed_blocks_cache = compressed_blocks_cache;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          compressed_data,
	          264,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: read partial block (4 bytes)
	 */
	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
	              0,
	              0,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "ABCD",
	          4 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test regular case: read requesting more than remaining block size (clamps to 4 bytes)
	 */
	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              16,
	              0,
	              0,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 4 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "EFGH",
	          4 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              NULL,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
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

	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              NULL,
	              4,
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

	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              (size_t) SSIZE_MAX + 1,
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

	/* Test reading past end of list (current_offset == 8)
	 */
	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              0,
	              0,
	              segment_data,
	              4,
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

	/* Test reading the second (re-mapped) element and past the end of the list
	 */
	result = libfdata_list_append_element_with_mapped_size(
	          compressed_blocks_list,
	          &element_index,
	          0,
	          0,
	          264,
	          LIBFDATA_RANGE_FLAG_IS_COMPRESSED,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_handle->current_offset = 8;

	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              1,
	              0,
	              segment_data,
	              8,
	              0,
	              0,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          segment_data,
	          "ABCDEFGH",
	          8 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test reading past end of list (current_offset == 24)
	 */
	data_handle->current_offset = 24;

	read_count = libscca_compressed_blocks_stream_data_handle_read_segment_data(
	              data_handle,
	              (intptr_t *) file_io_handle,
	              1,
	              0,
	              segment_data,
	              4,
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

	/* Clean up
	 */
	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_compressed_blocks_stream_data_handle_free(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &compressed_blocks_cache,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_free(
	          &compressed_blocks_list,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_io_handle_free(
	          &io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( data_handle != NULL )
	{
		libscca_compressed_blocks_stream_data_handle_free(
		 &data_handle,
		 NULL );
	}
	if( compressed_blocks_cache != NULL )
	{
		libfcache_cache_free(
		 &compressed_blocks_cache,
		 NULL );
	}
	if( compressed_blocks_list != NULL )
	{
		libfdata_list_free(
		 &compressed_blocks_list,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libscca_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_compressed_blocks_stream_data_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_blocks_stream_data_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error                                    = NULL;
	libscca_compressed_blocks_stream_data_handle_t *data_handle = NULL;
	off64_t offset                                              = 0;
	int result                                                  = 0;

	/* Initialize test
	 */
	result = libscca_compressed_blocks_stream_data_handle_initialize(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	offset = libscca_compressed_blocks_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) 16 );

	SCCA_TEST_ASSERT_EQUAL_INT64(
	 "data_handle->current_offset",
	 data_handle->current_offset,
	 (off64_t) 16 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libscca_compressed_blocks_stream_data_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libscca_compressed_blocks_stream_data_handle_seek_segment_offset(
	          data_handle,
	          NULL,
	          0,
	          0,
	          -1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (off64_t) -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libscca_compressed_blocks_stream_data_handle_free(
	          &data_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_handle != NULL )
	{
		libscca_compressed_blocks_stream_data_handle_free(
		 &data_handle,
		 NULL );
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
	 "libscca_compressed_blocks_stream_data_handle_initialize",
	 scca_test_compressed_blocks_stream_data_handle_initialize );

	SCCA_TEST_RUN(
	 "libscca_compressed_blocks_stream_data_handle_free",
	 scca_test_compressed_blocks_stream_data_handle_free );

	SCCA_TEST_RUN(
	 "libscca_compressed_blocks_stream_data_handle_read_segment_data",
	 scca_test_compressed_blocks_stream_data_handle_read_segment_data );

	SCCA_TEST_RUN(
	 "libscca_compressed_blocks_stream_data_handle_seek_segment_offset",
	 scca_test_compressed_blocks_stream_data_handle_seek_segment_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
