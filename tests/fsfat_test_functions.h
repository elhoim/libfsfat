/*
 * Functions for testing
 *
 * Copyright (C) 2021-2026, Joachim Metz <joachim.metz@gmail.com>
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

#if !defined( _FSFAT_TEST_FUNCTIONS_H )
#define _FSFAT_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

int fsfat_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int fsfat_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int fsfat_test_system_string_copy_from_64_bit_in_decimal(
     const system_character_t *string,
     size_t string_size,
     uint64_t *value_64bit,
     libcerror_error_t **error );

int fsfat_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

typedef struct fsfat_test_failing_io_handle fsfat_test_failing_io_handle_t;

struct fsfat_test_failing_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the handle is open
	 */
	int is_open;

	/* The number of reads before a read fails, where -1 represents never
	 */
	int reads_before_fail;

	/* Value to indicate determining if the handle is open should fail
	 */
	int fail_is_open;

	/* Value to indicate closing the handle should fail
	 */
	int fail_close;

	/* Value to indicate retrieving the size should fail
	 */
	int fail_get_size;
};

int fsfat_test_open_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     fsfat_test_failing_io_handle_t *io_handle,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int fsfat_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error );

int fsfat_test_write_file(
     const system_character_t *filename,
     const uint8_t *data,
     size_t data_size );

int fsfat_test_write_fat12_image(
     const system_character_t *filename );

int fsfat_test_file_contains_string(
     const char *filename,
     const char *expected_string );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _FSFAT_TEST_FUNCTIONS_H ) */

