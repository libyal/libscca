/*
 * Library compressed_blocks_stream functions test program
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
#include "scca_test_libscca.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"
#include "scca_test_unused.h"

#include "../libscca/libscca_compressed_block.h"
#include "../libscca/libscca_compressed_blocks_stream.h"
#include "../libscca/libscca_definitions.h"
#include "../libscca/libscca_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

/* Tests the libscca_compressed_blocks_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_compressed_blocks_stream_initialize(
     void )
{
	/* Two LZXPRESS Huffman compressed blocks of 8 bytes each: "ABCDEFGH" + "12345678"
	 * Each block consists of a 256-byte code size table, where each of
	 * the 256 literal symbols has a code size of 8 and the remaining
	 * 256 match symbols a code size of 0, followed by the 8-byte
	 * code stream
	 */
	uint8_t compressed_data[ 528 ] = { 0 };
	uint8_t code_size_table[ 256 ] = { 0 };
	uint8_t read_buffer[ 16 ]      = { 0 };

	libcerror_error_t *error                    = NULL;
	libscca_io_handle_t *io_handle              = NULL;
	libbfio_handle_t *file_io_handle            = NULL;
	libfcache_cache_t *compressed_blocks_cache  = NULL;
	libfdata_list_t *compressed_blocks_list     = NULL;
	libfdata_stream_t *compressed_blocks_stream = NULL;
	void *memcpy_result                         = NULL;
	ssize_t read_count                          = 0;
	int element_index                           = 0;
	int table_index                             = 0;
	int result                                  = 0;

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

	memcpy_result = memory_copy(
	                 &( compressed_data[ 264 ] ),
	                 code_size_table,
	                 sizeof( uint8_t ) * 256 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memcpy_result = memory_copy(
	                 &( compressed_data[ 520 ] ),
	                 "\x32\x31\x34\x33\x36\x35\x38\x37",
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

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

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

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_list",
	 compressed_blocks_list );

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

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_cache",
	 compressed_blocks_cache );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: empty list
	 */
	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: stream already set
	 */
	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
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

	/* Notice on_error freed compressed_blocks_stream when it was non-NULL
	 */
	SCCA_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	/* Append two compressed blocks and test reading through the stream
	 */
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

	result = libfdata_list_append_element_with_mapped_size(
	          compressed_blocks_list,
	          &element_index,
	          0,
	          264,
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

	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          compressed_data,
	          528,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libfdata_stream_read_buffer_at_offset(
	              compressed_blocks_stream,
	              (intptr_t *) file_io_handle,
	              read_buffer,
	              16,
	              0,
	              0,
	              &error );

	SCCA_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          "ABCDEFGH12345678",
	          16 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	result = libfdata_stream_free(
	          &compressed_blocks_stream,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_stream",
	 compressed_blocks_stream );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_compressed_blocks_stream_initialize(
	          NULL,
	          compressed_blocks_list,
	          compressed_blocks_cache,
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

	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          NULL,
	          compressed_blocks_cache,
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

	/* Test libscca_compressed_blocks_stream_initialize with malloc failing
	 */
	scca_test_malloc_attempts_before_fail = 0;

	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	if( scca_test_malloc_attempts_before_fail != -1 )
	{
		scca_test_malloc_attempts_before_fail = -1;

		if( compressed_blocks_stream != NULL )
		{
			libfdata_stream_free(
			 &compressed_blocks_stream,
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
		 "compressed_blocks_stream",
		 compressed_blocks_stream );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libscca_compressed_blocks_stream_initialize with memset failing
	 */
	scca_test_memset_attempts_before_fail = 0;

	result = libscca_compressed_blocks_stream_initialize(
	          &compressed_blocks_stream,
	          compressed_blocks_list,
	          compressed_blocks_cache,
	          &error );

	if( scca_test_memset_attempts_before_fail != -1 )
	{
		scca_test_memset_attempts_before_fail = -1;

		if( compressed_blocks_stream != NULL )
		{
			libfdata_stream_free(
			 &compressed_blocks_stream,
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
		 "compressed_blocks_stream",
		 compressed_blocks_stream );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &compressed_blocks_cache,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "compressed_blocks_cache",
	 compressed_blocks_cache );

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
	 "compressed_blocks_list",
	 compressed_blocks_list );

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
	 "io_handle",
	 io_handle );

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
	if( compressed_blocks_stream != NULL )
	{
		libfdata_stream_free(
		 &compressed_blocks_stream,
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
	 "libscca_compressed_blocks_stream_initialize",
	 scca_test_compressed_blocks_stream_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
