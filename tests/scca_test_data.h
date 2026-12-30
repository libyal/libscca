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

#if !defined( _SCCA_TEST_DATA_H )
#define _SCCA_TEST_DATA_H

#include <common.h>
#include <types.h>

#include "scca_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* Format variants for scca_test_data_generate_prefetch_file
 */
enum SCCA_TEST_PREFETCH_VARIANTS
{
	SCCA_TEST_PREFETCH_VARIANT_V17		= 1,
	SCCA_TEST_PREFETCH_VARIANT_V23		= 2,
	SCCA_TEST_PREFETCH_VARIANT_V26		= 3,
	SCCA_TEST_PREFETCH_VARIANT_V30_1	= 4,
	SCCA_TEST_PREFETCH_VARIANT_V30_2	= 5,
	SCCA_TEST_PREFETCH_VARIANT_V31		= 6
};

uint8_t *scca_test_data_compress_lzxpress_huffman(
          const uint8_t *uncompressed_data,
          size_t uncompressed_data_size,
          size_t *compressed_data_size,
          libcerror_error_t **error );

uint8_t *scca_test_data_generate_prefetch_file(
          int variant,
          int compressed,
          size_t *file_size,
          libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _SCCA_TEST_DATA_H ) */
