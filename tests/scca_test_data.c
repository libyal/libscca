/*
 * Synthetic SCCA test data helpers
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
#include <byte_stream.h>
#include <memory.h>
#include <types.h>

#include "scca_test_data.h"
#include "scca_test_libcerror.h"

#include "../libscca/scca_file_header.h"
#include "../libscca/scca_file_information.h"
#include "../libscca/scca_file_metrics_array.h"
#include "../libscca/scca_trace_chain_array.h"
#include "../libscca/scca_volume_information.h"

/* Writes a UTF-16LE string from an ASCII string (including NUL terminator)
 */
static void scca_test_data_write_utf16_string(
             uint8_t *destination,
             const char *ascii_string,
             size_t character_count )
{
	size_t character_index = 0;

	for( character_index = 0;
	     character_index < character_count;
	     character_index++ )
	{
		destination[ character_index * 2 ]         = (uint8_t) ascii_string[ character_index ];
		destination[ ( character_index * 2 ) + 1 ] = 0;
	}
}

/* Compresses data into a single LZXPRESS Huffman block using a canonical
 * code where 0x00 is 1 bit (0) and 0x01..0xff plus EOF (256) are 9 bits
 * Returns the allocated compressed buffer or NULL on error
 */
uint8_t *scca_test_data_compress_lzxpress_huffman(
          const uint8_t *uncompressed_data,
          size_t uncompressed_data_size,
          size_t *compressed_data_size,
          libcerror_error_t **error )
{
	uint8_t *compressed_data = NULL;
	static char *function    = "scca_test_data_compress_lzxpress_huffman";
	size_t buffer_size       = 0;
	size_t byte_index        = 0;
	size_t output_offset     = 0;
	uint32_t bit_buffer      = 0;
	uint32_t code_value      = 0;
	int bit_count            = 0;
	int code_length          = 0;

	if( uncompressed_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid uncompressed data.",
		 function );

		return( NULL );
	}
	if( compressed_data_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid compressed data size.",
		 function );

		return( NULL );
	}
	/* Worst case: 256-byte table + 9 bits per byte + EOF + 4 bytes alignment
	 */
	buffer_size = 256 + ( ( uncompressed_data_size * 9 ) / 8 ) + 16;

	compressed_data = (uint8_t *) memory_allocate(
	                               buffer_size );

	if( compressed_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create compressed data.",
		 function );

		return( NULL );
	}
	if( memory_set(
	     compressed_data,
	     0,
	     buffer_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear compressed data.",
		 function );

		memory_free(
		 compressed_data );

		return( NULL );
	}
	/* Code size table: symbol 0 = 1 bit, symbols 1..256 = 9 bits
	 */
	compressed_data[ 0 ] = 0x91;

	for( byte_index = 1;
	     byte_index < 128;
	     byte_index++ )
	{
		compressed_data[ byte_index ] = 0x99;
	}
	compressed_data[ 128 ] = 0x09;

	output_offset = 256;
	bit_buffer    = 0;
	bit_count     = 0;

	for( byte_index = 0;
	     byte_index <= uncompressed_data_size;
	     byte_index++ )
	{
		if( byte_index == uncompressed_data_size )
		{
			/* Symbol 256 (EOF)
			 */
			code_value  = 0x1ff;
			code_length = 9;
		}
		else if( uncompressed_data[ byte_index ] == 0 )
		{
			code_value  = 0;
			code_length = 1;
		}
		else
		{
			code_value  = 0x100 | (uint32_t) ( uncompressed_data[ byte_index ] - 1 );
			code_length = 9;
		}
		bit_buffer = ( bit_buffer << code_length ) | code_value;
		bit_count += code_length;

		while( bit_count >= 16 )
		{
			bit_count -= 16;

			byte_stream_copy_from_uint16_little_endian(
			 &( compressed_data[ output_offset ] ),
			 (uint16_t) ( ( bit_buffer >> bit_count ) & 0xffff ) );

			output_offset += 2;
		}
	}
	if( bit_count > 0 )
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( compressed_data[ output_offset ] ),
		 (uint16_t) ( ( bit_buffer << ( 16 - bit_count ) ) & 0xffff ) );

		output_offset += 2;
	}
	/* Ensure at least two 16-bit trailing words for the Huffman decoder lookahead
	 */
	output_offset += 4;

	*compressed_data_size = output_offset;

	return( compressed_data );
}

/* Generates a synthetic Windows Prefetch File (SCCA) image in memory
 * Returns the allocated buffer or NULL on error
 */
uint8_t *scca_test_data_generate_prefetch_file(
          int variant,
          int compressed,
          size_t *file_size,
          libcerror_error_t **error )
{
	const char *device_path             = "\\DEVICE\\HARDDISKVOLUME1";
	const char *directory1              = "\\WINDOWS";
	const char *executable_name         = "TEST.EXE";
	const char *filename1               = "\\VOLUME{01}\\WINDOWS\\SYSTEM32\\NTDLL.DLL";
	const char *filename2               = "\\VOLUME{01}\\TEST.EXE";
	uint8_t *compressed_block_data      = NULL;
	uint8_t *file_data                  = NULL;
	uint8_t *uncompressed_data          = NULL;
	static char *function               = "scca_test_data_generate_prefetch_file";
	size_t compressed_block_size        = 0;
	size_t device_path_offset           = 0;
	size_t directory_strings_offset     = 0;
	size_t file_information_size        = 0;
	size_t file_metrics_array_offset    = 0;
	size_t file_metrics_entry_size      = 0;
	size_t file_references_offset       = 0;
	size_t file_references_size         = 0;
	size_t filename_strings_offset      = 0;
	size_t filename_strings_size        = 0;
	size_t trace_chain_array_offset     = 0;
	size_t trace_chain_entry_size       = 0;
	size_t uncompressed_size            = 0;
	size_t volume_information_size      = 0;
	size_t volumes_information_offset   = 0;
	size_t volumes_information_size     = 0;
	uint32_t format_version             = 0;

	if( file_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file size.",
		 function );

		return( NULL );
	}
	switch( variant )
	{
		case SCCA_TEST_PREFETCH_VARIANT_V17:
			format_version          = 17;
			file_information_size   = sizeof( scca_file_information_v17_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v17_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v17_t );
			volume_information_size = sizeof( scca_volume_information_v17_t );
			break;

		case SCCA_TEST_PREFETCH_VARIANT_V23:
			format_version          = 23;
			file_information_size   = sizeof( scca_file_information_v23_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v23_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v17_t );
			volume_information_size = sizeof( scca_volume_information_v23_t );
			break;

		case SCCA_TEST_PREFETCH_VARIANT_V26:
			format_version          = 26;
			file_information_size   = sizeof( scca_file_information_v26_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v23_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v17_t );
			volume_information_size = sizeof( scca_volume_information_v23_t );
			break;

		case SCCA_TEST_PREFETCH_VARIANT_V30_1:
			format_version          = 30;
			file_information_size   = sizeof( scca_file_information_v30_1_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v23_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v30_t );
			volume_information_size = sizeof( scca_volume_information_v30_t );
			break;

		case SCCA_TEST_PREFETCH_VARIANT_V30_2:
			format_version          = 30;
			file_information_size   = sizeof( scca_file_information_v30_2_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v23_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v30_t );
			volume_information_size = sizeof( scca_volume_information_v30_t );
			break;

		case SCCA_TEST_PREFETCH_VARIANT_V31:
			format_version          = 31;
			file_information_size   = sizeof( scca_file_information_v30_2_t );
			file_metrics_entry_size = sizeof( scca_file_metrics_array_entry_v23_t );
			trace_chain_entry_size  = sizeof( scca_trace_chain_array_entry_v30_t );
			volume_information_size = sizeof( scca_volume_information_v30_t );
			break;

		default:
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
			 LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE,
			 "%s: unsupported prefetch variant.",
			 function );

			return( NULL );
	}
	/* Layout:
	 *   0: file_header (84 bytes)
	 *  84: file_information (file_information_size bytes)
	 *      file_metrics_array (2 entries)
	 *      trace_chain_array (2 entries)
	 *      filename_strings (2 UTF-16LE NUL-terminated strings)
	 *      volumes_information (1 volume entry + device path + file references + directory strings + padding)
	 *      optional zero padding when compressed so uncompressed size > compressed block size
	 */
	file_metrics_array_offset  = sizeof( scca_file_header_t ) + file_information_size;
	trace_chain_array_offset   = file_metrics_array_offset + ( 2 * file_metrics_entry_size );
	filename_strings_offset    = trace_chain_array_offset + ( 2 * trace_chain_entry_size );
	filename_strings_size      = ( ( 38 + 1 ) * 2 ) + ( ( 20 + 1 ) * 2 );
	volumes_information_offset = filename_strings_offset + filename_strings_size;

	device_path_offset         = volume_information_size;
	file_references_offset     = device_path_offset + ( ( 23 + 1 ) * 2 );
	file_references_size       = 32;
	directory_strings_offset   = file_references_offset + file_references_size;
	volumes_information_size   = directory_strings_offset + 2 + ( ( 8 + 1 ) * 2 ) + 32;

	uncompressed_size = volumes_information_offset + volumes_information_size;

	if( compressed != 0 )
	{
		/* Pad with trailing zeros so compressed block is strictly smaller than uncompressed size
		 */
		uncompressed_size += 1024;
	}
	uncompressed_data = (uint8_t *) memory_allocate(
	                                 uncompressed_size );

	if( uncompressed_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create uncompressed data.",
		 function );

		return( NULL );
	}
	if( memory_set(
	     uncompressed_data,
	     0,
	     uncompressed_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear uncompressed data.",
		 function );

		memory_free(
		 uncompressed_data );

		return( NULL );
	}
	/* Fill file header
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_header_t *) uncompressed_data )->format_version,
	 format_version );

	if( memory_copy(
	     ( (scca_file_header_t *) uncompressed_data )->signature,
	     "SCCA",
	     4 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy signature.",
		 function );

		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_header_t *) uncompressed_data )->unknown1,
	 0x00000011 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_header_t *) uncompressed_data )->file_size,
	 (uint32_t) uncompressed_size );

	scca_test_data_write_utf16_string(
	 ( (scca_file_header_t *) uncompressed_data )->executable_filename,
	 executable_name,
	 9 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_header_t *) uncompressed_data )->prefetch_hash,
	 0x12345678 );

	/* Fill file information (common leading 36 bytes across all versions)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->metrics_array_offset,
	 (uint32_t) file_metrics_array_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->number_of_file_metrics_entries,
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->trace_chain_array_offset,
	 (uint32_t) trace_chain_array_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->number_of_trace_chain_array_entries,
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->filename_strings_offset,
	 (uint32_t) filename_strings_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->filename_strings_size,
	 (uint32_t) filename_strings_size );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->volumes_information_offset,
	 (uint32_t) volumes_information_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->number_of_volumes,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->volumes_information_size,
	 (uint32_t) volumes_information_size );

	/* Version-specific last_run_time and run_count fields
	 */
	if( variant == SCCA_TEST_PREFETCH_VARIANT_V17 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->last_run_time,
		 (uint64_t) 0x01d0000000000000ULL );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_information_v17_t *) &( uncompressed_data[ 84 ] ) )->run_count,
		 5 );
	}
	else if( variant == SCCA_TEST_PREFETCH_VARIANT_V23 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 ( (scca_file_information_v23_t *) &( uncompressed_data[ 84 ] ) )->last_run_time,
		 (uint64_t) 0x01d0000000000000ULL );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_information_v23_t *) &( uncompressed_data[ 84 ] ) )->run_count,
		 5 );
	}
	else if( ( variant == SCCA_TEST_PREFETCH_VARIANT_V26 )
	      || ( variant == SCCA_TEST_PREFETCH_VARIANT_V30_1 ) )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( ( (scca_file_information_v26_t *) &( uncompressed_data[ 84 ] ) )->last_run_time[ 0 ] ),
		 (uint64_t) 0x01d0000000000000ULL );

		byte_stream_copy_from_uint64_little_endian(
		 &( ( (scca_file_information_v26_t *) &( uncompressed_data[ 84 ] ) )->last_run_time[ 8 ] ),
		 (uint64_t) 0x01d0000100000000ULL );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_information_v26_t *) &( uncompressed_data[ 84 ] ) )->run_count,
		 5 );
	}
	else
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( ( (scca_file_information_v30_2_t *) &( uncompressed_data[ 84 ] ) )->last_run_time[ 0 ] ),
		 (uint64_t) 0x01d0000000000000ULL );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_information_v30_2_t *) &( uncompressed_data[ 84 ] ) )->run_count,
		 5 );
	}
	/* Fill file metrics array (2 entries)
	 */
	if( variant == SCCA_TEST_PREFETCH_VARIANT_V17 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->trace_chain_index,
		 0 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->number_of_trace_chain_entries,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->filename_string_offset,
		 0 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->filename_string_numbers_of_characters,
		 38 );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->trace_chain_index,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->number_of_trace_chain_entries,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->filename_string_offset,
		 78 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v17_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->filename_string_numbers_of_characters,
		 20 );
	}
	else
	{
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->trace_chain_index,
		 0 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->number_of_trace_chain_entries,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->filename_string_offset,
		 0 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->filename_string_numbers_of_characters,
		 38 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset ] ) )->file_reference,
		 (uint64_t) 0x000100000000002aULL );

		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->trace_chain_index,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->number_of_trace_chain_entries,
		 1 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->filename_string_offset,
		 78 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->filename_string_numbers_of_characters,
		 20 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (scca_file_metrics_array_entry_v23_t *) &( uncompressed_data[ file_metrics_array_offset + file_metrics_entry_size ] ) )->file_reference,
		 (uint64_t) 0x000200000000002bULL );
	}
	/* Fill filename strings
	 */
	scca_test_data_write_utf16_string(
	 &( uncompressed_data[ filename_strings_offset ] ),
	 filename1,
	 39 );

	scca_test_data_write_utf16_string(
	 &( uncompressed_data[ filename_strings_offset + 78 ] ),
	 filename2,
	 21 );

	/* Fill volume information
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->device_path_offset,
	 (uint32_t) device_path_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->device_path_number_of_characters,
	 24 );

	byte_stream_copy_from_uint64_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->creation_time,
	 (uint64_t) 0x01cf000000000000ULL );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->serial_number,
	 0x11223344 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->file_references_offset,
	 (uint32_t) file_references_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->file_references_size,
	 (uint32_t) file_references_size );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->directory_strings_array_offset,
	 (uint32_t) directory_strings_offset );

	byte_stream_copy_from_uint32_little_endian(
	 ( (scca_volume_information_v17_t *) &( uncompressed_data[ volumes_information_offset ] ) )->number_of_directory_strings,
	 2 );

	scca_test_data_write_utf16_string(
	 &( uncompressed_data[ volumes_information_offset + device_path_offset ] ),
	 device_path,
	 24 );

	/* File references header: version 3, 1 entry
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( uncompressed_data[ volumes_information_offset + file_references_offset ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( uncompressed_data[ volumes_information_offset + file_references_offset + 4 ] ),
	 1 );

	byte_stream_copy_from_uint64_little_endian(
	 &( uncompressed_data[ volumes_information_offset + file_references_offset + 16 ] ),
	 (uint64_t) 0x0001000000000005ULL );

	/* Directory string entry: length 8 + UTF-16LE "\\WINDOWS\0"
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( uncompressed_data[ volumes_information_offset + directory_strings_offset ] ),
	 8 );

	scca_test_data_write_utf16_string(
	 &( uncompressed_data[ volumes_information_offset + directory_strings_offset + 2 ] ),
	 directory1,
	 9 );

	if( compressed == 0 )
	{
		*file_size = uncompressed_size;

		return( uncompressed_data );
	}
	/* Wrap in Windows 10 MAM\x04 compressed Prefetch format
	 */
	compressed_block_data = scca_test_data_compress_lzxpress_huffman(
	                         uncompressed_data,
	                         uncompressed_size,
	                         &compressed_block_size,
	                         error );

	if( compressed_block_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_COMPRESSION,
		 LIBCERROR_COMPRESSION_ERROR_COMPRESS_FAILED,
		 "%s: unable to compress prefetch data.",
		 function );

		goto on_error;
	}
	file_data = (uint8_t *) memory_allocate(
	                         8 + compressed_block_size );

	if( file_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create file data.",
		 function );

		goto on_error;
	}
	if( memory_copy(
	     file_data,
	     "MAM\x04",
	     4 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy MAM signature.",
		 function );

		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4 ] ),
	 (uint32_t) uncompressed_size );

	if( memory_copy(
	     &( file_data[ 8 ] ),
	     compressed_block_data,
	     compressed_block_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy compressed block data.",
		 function );

		goto on_error;
	}
	memory_free(
	 compressed_block_data );

	memory_free(
	 uncompressed_data );

	*file_size = 8 + compressed_block_size;

	return( file_data );

on_error:
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	if( compressed_block_data != NULL )
	{
		memory_free(
		 compressed_block_data );
	}
	if( uncompressed_data != NULL )
	{
		memory_free(
		 uncompressed_data );
	}
	return( NULL );
}
