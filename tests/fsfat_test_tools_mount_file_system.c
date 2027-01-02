/*
 * Tools mount file system test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_function_hooks.h"
#include "fsfat_test_functions.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libcpath.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/mount_file_system.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )
#include "../libfsfat/libfsfat_volume.h"
#endif

#if !defined( LIBFSFAT_HAVE_BFIO )

LIBFSFAT_EXTERN \
int libfsfat_volume_open_file_io_handle(
     libfsfat_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsfat_error_t **error );

#endif /* !defined( LIBFSFAT_HAVE_BFIO ) */

/* Builds a minimal synthetic FAT-12 volume image in memory
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_mount_file_system_build_fat12_image(
            uint8_t *image_data,
            size_t image_size )
{
	if( memory_set(
	     image_data,
	     0,
	     image_size ) == NULL )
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

	/* FAT-12 allocation table
	 */
	image_data[ 512 ] = 0xf8;
	image_data[ 513 ] = 0xff;
	image_data[ 514 ] = 0xff;
	image_data[ 515 ] = 0xff;
	image_data[ 516 ] = 0x0f;

	/* Root directory: Volume label "TESTVOL"
	 */
	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "TESTVOL    ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	/* Root directory: File "HELLO.TXT", cluster 2, size 5
	 */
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
	return( 1 );
}

/* Tests the mount_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_system",
	 file_system );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_system",
	 file_system );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_file_system_initialize(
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

	file_system = (mount_file_system_t *) 0x12345678UL;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	file_system = NULL;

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

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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

		result = mount_file_system_initialize(
		          &file_system,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				mount_file_system_free(
				 &file_system,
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
			 "file_system",
			 file_system );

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
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_free(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = mount_file_system_free(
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

	/* Test regular case with NULL pointer value
	 */
	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_file_system_signal_abort, set_volume, get_volume and get_mounted_timestamp functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_volume_and_timestamp(
     void )
{
	libcerror_error_t *error         = NULL;
	libfsfat_volume_t *volume        = NULL;
	libfsfat_volume_t *out_volume    = NULL;
	mount_file_system_t *file_system = NULL;
	uint64_t mounted_timestamp       = 0;
	int result                       = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal_abort without and with volume
	 */
	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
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

	/* Test set_volume and get_volume
	 */
	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_volume(
	          file_system,
	          &out_volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "out_volume",
	 out_volume );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_volume(
	          NULL,
	          volume,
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

	result = mount_file_system_get_volume(
	          NULL,
	          &out_volume,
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

	result = mount_file_system_get_volume(
	          file_system,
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

	/* Test get_mounted_timestamp
	 */
	result = mount_file_system_get_mounted_timestamp(
	          file_system,
	          &mounted_timestamp,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "mounted_timestamp",
	 mounted_timestamp,
	 (uint64_t) 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_get_mounted_timestamp(
	          NULL,
	          &mounted_timestamp,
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

	result = mount_file_system_get_mounted_timestamp(
	          file_system,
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

	/* Clean up
	 */
	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_file_system_get_file_entry_by_path and get_filename_from_file_entry functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_file_entries(
     void )
{
	uint8_t fat12_data[ 4096 ];

	system_character_t path_file[ 11 ]     = { LIBCPATH_SEPARATOR, 'H', 'E', 'L', 'L', 'O', '.', 'T', 'X', 'T', 0 };
	system_character_t path_missing[ 11 ]  = { LIBCPATH_SEPARATOR, 'N', 'O', 'S', 'U', 'C', 'H', '.', 'T', 'X', 0 };
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libfsfat_file_entry_t *file_entry      = NULL;
	libfsfat_file_entry_t *root_entry      = NULL;
	libfsfat_volume_t *volume              = NULL;
	mount_file_system_t *file_system       = NULL;
	system_character_t *filename           = NULL;
	size_t filename_size                   = 0;
	int result                             = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 2;
	int test_number                        = 0;
#endif

	result = fsfat_test_tools_mount_file_system_build_fat12_image(
	          fat12_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          fat12_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBFSFAT_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_get_file_entry_by_path regular cases
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          path_file,
	          10,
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

	/* Test missing path
	 */
	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          path_missing,
	          10,
	          &root_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "root_entry",
	 root_entry );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_file_system_get_file_entry_by_path error cases
	 */
	result = mount_file_system_get_file_entry_by_path(
	          NULL,
	          path_file,
	          10,
	          &root_entry,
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

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          NULL,
	          10,
	          &root_entry,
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

	result = mount_file_system_get_file_entry_by_path(
	          file_system,
	          path_file,
	          10,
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

	/* Test mount_file_system_get_filename_from_file_entry regular cases
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          file_entry,
	          &filename,
	          &filename_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "filename",
	 filename );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 filename );

	filename = NULL;

	/* Test mount_file_system_get_filename_from_file_entry error cases
	 */
	result = mount_file_system_get_filename_from_file_entry(
	          NULL,
	          file_entry,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          NULL,
	          &filename,
	          &filename_size,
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

	result = mount_file_system_get_filename_from_file_entry(
	          file_system,
	          file_entry,
	          NULL,
	          &filename_size,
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
	     test_number < 3;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_get_file_entry_by_path(
		          file_system,
		          path_file,
		          10,
		          &root_entry,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( root_entry != NULL )
			{
				libfsfat_file_entry_free(
				 &root_entry,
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
			 "root_entry",
			 root_entry );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = mount_file_system_get_filename_from_file_entry(
		          file_system,
		          file_entry,
		          &filename,
		          &filename_size,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( filename != NULL )
			{
				memory_free(
				 filename );

				filename = NULL;
			}
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "filename",
			 filename );

			FSFAT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_close(
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( filename != NULL )
	{
		memory_free(
		 filename );
	}
	if( root_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &root_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

/* Tests the mount_file_system_initialize function with clock_gettime failing
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_initialize_clock_failure(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

	fsfat_test_clock_gettime_attempts_before_fail = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	if( fsfat_test_clock_gettime_attempts_before_fail != -1 )
	{
		fsfat_test_clock_gettime_attempts_before_fail = -1;

		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_system",
		 file_system );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	fsfat_test_clock_gettime_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Tests the mount_file_system_signal_abort function with a volume that cannot be signalled
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_file_system_signal_abort_failure(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfsfat_internal_volume_t *internal_volume = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	libfsfat_volume_t *volume                   = NULL;
	mount_file_system_t *file_system            = NULL;
	int result                                  = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_volume_initialize(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_volume(
	          file_system,
	          volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume            = (libfsfat_internal_volume_t *) volume;
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = mount_file_system_signal_abort(
	          file_system,
	          &error );

	internal_volume->io_handle = io_handle;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsfat_volume_free(
	          &volume,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libfsfat_volume_free(
		 &volume,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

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
	 "mount_file_system_initialize",
	 fsfat_test_tools_mount_file_system_initialize );

	FSFAT_TEST_RUN(
	 "mount_file_system_free",
	 fsfat_test_tools_mount_file_system_free );

	FSFAT_TEST_RUN(
	 "mount_file_system_volume_and_timestamp",
	 fsfat_test_tools_mount_file_system_volume_and_timestamp );

	FSFAT_TEST_RUN(
	 "mount_file_system_file_entries",
	 fsfat_test_tools_mount_file_system_file_entries );

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

	FSFAT_TEST_RUN(
	 "mount_file_system_initialize_clock_failure",
	 fsfat_test_tools_mount_file_system_initialize_clock_failure );

#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	FSFAT_TEST_RUN(
	 "mount_file_system_signal_abort_failure",
	 fsfat_test_tools_mount_file_system_signal_abort_failure );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
