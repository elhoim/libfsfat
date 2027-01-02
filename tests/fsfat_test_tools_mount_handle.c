/*
 * Tools mount handle test program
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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_libcerror.h"
#include "fsfat_test_libcpath.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/mount_handle.h"

/* Builds a minimal synthetic FAT-12 volume image and writes it to a file
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_mount_handle_write_fat12_image(
            const system_character_t *filename )
{
	uint8_t image_data[ 4096 ];

	FILE *file_stream  = NULL;
	size_t write_count = 0;

	if( memory_set(
	     image_data,
	     0,
	     4096 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 0 ] = 0xeb;
	image_data[ 1 ] = 0x3c;
	image_data[ 2 ] = 0x90;

	if( memory_copy(
	     &( image_data[ 3 ] ),
	     "MSDOS5.0",
	     8 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 11 ] ),
	 512 );
	image_data[ 13 ] = 1;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 14 ] ),
	 1 );
	image_data[ 16 ] = 1;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 17 ] ),
	 16 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 19 ] ),
	 8 );
	image_data[ 21 ] = 0xf8;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 22 ] ),
	 1 );
	image_data[ 38 ] = 0x29;
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 39 ] ),
	 0x12345678UL );
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	image_data[ 512 ] = 0xf8;
	image_data[ 513 ] = 0xff;
	image_data[ 514 ] = 0xff;
	image_data[ 515 ] = 0xff;
	image_data[ 516 ] = 0x0f;

	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "TESTVOL    ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	if( memory_copy(
	     &( image_data[ 1056 ] ),
	     "HELLO   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1056 + 11 ] = 0x20;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 26 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1056 + 28 ] ),
	 5 );

	if( memory_copy(
	     &( image_data[ 1536 ] ),
	     "Hello",
	     5 ) == NULL )
	{
		return( -1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               4096 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != 4096 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the mount_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+42" ),
	          4,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 42 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a45" ),
	          6,
	          &value_64bit,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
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
		fsfat_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_signal_abort, set_file_system_index, set_offset, open, close and get_file_entry_by_path functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_handle_open_and_query(
     void )
{
	system_character_t path_root[ 2 ]          = { LIBCPATH_SEPARATOR, 0 };
	system_character_t path_file[ 11 ]         = { LIBCPATH_SEPARATOR, 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T', 0 };
	system_character_t path_trailing_sep[ 12 ] = { LIBCPATH_SEPARATOR, 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T', LIBCPATH_SEPARATOR, 0 };
	system_character_t path_missing[ 11 ]      = { LIBCPATH_SEPARATOR, 'N', 'O', 'S', 'U', 'C', 'H', '.', 'T', 'X', 0 };

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *saved_fs    = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int test_number                  = 0;
#endif

	result = fsfat_test_tools_mount_handle_write_fat12_image(
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test set_file_system_index
	 */
	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_file_system_index(
	          NULL,
	          _SYSTEM_STRING( "1" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "abc" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_file_system_index(
	          mount_handle,
	          _SYSTEM_STRING( "101" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test set_offset
	 */
	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "abc" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_mount_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test signal_abort and close error cases with NULL file_system / unopened handle
	 */
	saved_fs                  = mount_handle->file_system;
	mount_handle->file_system = NULL;

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mount_handle->file_system = saved_fs;
	saved_fs                  = NULL;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSFAT_TEST_MEMORY )
	/* Test mount_handle_open with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ),
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( result == 1 )
			{
				mount_handle_close(
				 mount_handle,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Test open regular case
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path regular cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path_root,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path_file,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path_trailing_sep,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          path_missing,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          path_file,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "relative" ),
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test close
	 */
#if defined( HAVE_FSFAT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          path_file,
		          &file_entry,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	result = mount_handle_close(
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "fsfat_test_tools_mount_handle.raw" );

	return( 1 );

on_error:
	if( ( mount_handle != NULL )
	 && ( saved_fs != NULL ) )
	{
		mount_handle->file_system = saved_fs;
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "fsfat_test_tools_mount_handle.raw" );

	return( 0 );
}

/* Tests the mount_handle_open function with an invalid volume offset and the
 * mount_handle_get_file_entry_by_path function with a nested path and failing allocations
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_handle_offset_and_paths(
     void )
{
#if defined( HAVE_FSFAT_TEST_MEMORY )
	system_character_t file_path[ 11 ]   = { LIBCPATH_SEPARATOR, 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T', 0 };
#endif
	system_character_t nested_path[ 13 ] = { LIBCPATH_SEPARATOR, 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T', LIBCPATH_SEPARATOR, 'A', 0 };

	libcerror_error_t *error             = NULL;
	mount_file_entry_t *file_entry       = NULL;
	mount_handle_t *mount_handle         = NULL;
	int result                           = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_failures               = 0;
	int test_number                      = 0;
#endif

	result = fsfat_test_tools_mount_handle_write_fat12_image(
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open with a negative volume offset
	 */
	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "-1" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a path below a file
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          nested_path,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	/* Fail the last 2 allocations, which are those of the mount file entry and its name
	 */
	for( test_number = 63;
	     ( test_number >= 0 ) && ( number_of_failures < 2 );
	     test_number-- )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          file_path,
		          &file_entry,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
			continue;
		}
		number_of_failures++;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 number_of_failures,
	 2 );

#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	result = mount_handle_close(
	          mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "fsfat_test_tools_mount_handle.raw" );

	return( 1 );

on_error:
#if defined( HAVE_FSFAT_TEST_MEMORY )
	fsfat_test_malloc_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "fsfat_test_tools_mount_handle.raw" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSFAT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSFAT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSFAT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSFAT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( argc )
	FSFAT_TEST_UNREFERENCED_PARAMETER( argv )

	FSFAT_TEST_RUN(
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 fsfat_test_tools_mount_handle_system_string_copy_from_64_bit_in_decimal );

	FSFAT_TEST_RUN(
	 "mount_handle_initialize",
	 fsfat_test_tools_mount_handle_initialize );

	FSFAT_TEST_RUN(
	 "mount_handle_open_and_query",
	 fsfat_test_tools_mount_handle_open_and_query );

	FSFAT_TEST_RUN(
	 "mount_handle_offset_and_paths",
	 fsfat_test_tools_mount_handle_offset_and_paths );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
