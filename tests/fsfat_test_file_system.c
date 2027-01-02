/*
 * Library file_system type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_function_hooks.h"
#include "fsfat_test_functions.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_rwlock.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_block_descriptor.h"
#include "../libfsfat/libfsfat_block_tree.h"
#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_directory.h"
#include "../libfsfat/libfsfat_directory_entry.h"
#include "../libfsfat/libfsfat_extent.h"
#include "../libfsfat/libfsfat_file_entry.h"
#include "../libfsfat/libfsfat_file_system.h"
#include "../libfsfat/libfsfat_io_handle.h"
#include "../libfsfat/libfsfat_libcdata.h"
#include "../libfsfat/libfsfat_libfdata.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

/* Builds a synthetic 4096-byte FAT-16 file system image:
 *   0x0000: reserved sector
 *   0x0200: FAT-16 table (cluster 2=0xffff subdir, 3->5 fragmented file, 4=0xffff inner file, 5=0xffff)
 *   0x0400: root directory (volume label, unallocated, VFAT LFN "hello.txt", short "HELLO   TXT", short "SUBDIR")
 *   0x0600: cluster 2 (SUBDIR: ".", "..", "INNER   TXT" -> cluster 4, size 10)
 *   0x0800: cluster 3 (512 bytes 'A' - part 1 of hello.txt)
 *   0x0a00: cluster 4 ("INNER_DATA" - inner.txt)
 *   0x0c00: cluster 5 (88 bytes 'B' - part 2 of hello.txt)
 */
static int fsfat_test_file_system_build_fat16_image(
            uint8_t *image_data,
            size_t image_data_size )
{
	uint8_t *entry = NULL;

	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}
	/* FAT-16 allocation table at 0x0200
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0200 ] ),
	 0xfff8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0202 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0204 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0206 ] ),
	 5 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0208 ] ),
	 0xffff );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x020a ] ),
	 0xffff );

	/* Root directory at 0x0400
	 * Entry 0 (0x0400): Volume label "TESTVOLUME "
	 */
	entry = &( image_data[ 0x0400 ] );
	if( memory_copy(
	     entry,
	     "TESTVOLUME ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x08;

	/* Entry 1 (0x0420): Unallocated entry
	 */
	entry       = &( image_data[ 0x0420 ] );
	entry[ 0 ]  = 0xe5;

	/* Entry 2 (0x0440): VFAT LFN seq 0x41 -> "hello.txt"
	 */
	entry       = &( image_data[ 0x0440 ] );
	entry[ 0 ]  = 0x41;
	entry[ 1 ]  = 'h';
	entry[ 3 ]  = 'e';
	entry[ 5 ]  = 'l';
	entry[ 7 ]  = 'l';
	entry[ 9 ]  = 'o';
	entry[ 11 ] = 0x0f;
	entry[ 12 ] = 0x00;
	entry[ 13 ] = 0x00;
	entry[ 14 ] = '.';
	entry[ 16 ] = 't';
	entry[ 18 ] = 'x';
	entry[ 20 ] = 't';
	entry[ 22 ] = 0x00;
	entry[ 23 ] = 0x00;
	entry[ 24 ] = 0xff;
	entry[ 25 ] = 0xff;
	entry[ 26 ] = 0x00;
	entry[ 27 ] = 0x00;
	entry[ 28 ] = 0xff;
	entry[ 29 ] = 0xff;
	entry[ 30 ] = 0xff;
	entry[ 31 ] = 0xff;

	/* Entry 3 (0x0460): Short name "HELLO   TXT", cluster 3, size 600
	 */
	entry = &( image_data[ 0x0460 ] );
	if( memory_copy(
	     entry,
	     "HELLO   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x20;
	entry[ 12 ] = 0x18;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 16 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 18 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 24 ] ),
	 0x0021 );
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 28 ] ),
	 600 );

	/* Entry 4 (0x0480): Short name "SUBDIR     ", directory, cluster 2
	 */
	entry = &( image_data[ 0x0480 ] );
	if( memory_copy(
	     entry,
	     "SUBDIR     ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 2 );

	/* Cluster 2 at 0x0600: SUBDIR
	 * Entry 0: "."
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     ".          ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 2 );

	/* Entry 1: ".."
	 */
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x10;

	/* Entry 2 (0x0640): "INNER   TXT", cluster 4, size 10
	 */
	entry = &( image_data[ 0x0640 ] );
	if( memory_copy(
	     entry,
	     "INNER   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	entry[ 11 ] = 0x20;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 28 ] ),
	 10 );

	/* Cluster 3 at 0x0800: 512 bytes of 'A'
	 */
	if( memory_set(
	     &( image_data[ 0x0800 ] ),
	     'A',
	     512 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 4 at 0x0a00: "INNER_DATA"
	 */
	if( memory_copy(
	     &( image_data[ 0x0a00 ] ),
	     "INNER_DATA",
	     10 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 5 at 0x0c00: 88 bytes of 'B'
	 */
	if( memory_set(
	     &( image_data[ 0x0c00 ] ),
	     'B',
	     88 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Builds a synthetic 4096-byte exFAT file system image:
 *   0x0200: exFAT allocation table
 *   0x0400: cluster 2 (root dir: bitmap, upcase, volume label "EXFATVOL", file "exfile.txt" -> cluster 3)
 *   0x0600: cluster 3 ("EXFAT_DATA!!")
 */
static int fsfat_test_file_system_build_exfat_image(
            uint8_t *image_data,
            size_t image_data_size )
{
	uint8_t *entry = NULL;

	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( -1 );
	}

	/* exFAT allocation table at 0x0200
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 ] ),
	 0xfffffff8UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0204 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0208 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x020c ] ),
	 0xffffffffUL );

	/* Root directory at cluster 2 (0x0400)
	 * Entry 0 (0x0400): allocation bitmap (0x81)
	 */
	entry      = &( image_data[ 0x0400 ] );
	entry[ 0 ] = 0x81;

	/* Entry 1 (0x0420): upcase table (0x82)
	 */
	entry      = &( image_data[ 0x0420 ] );
	entry[ 0 ] = 0x82;

	/* Entry 2 (0x0440): volume label (0x83): "EXFATVOL"
	 */
	entry       = &( image_data[ 0x0440 ] );
	entry[ 0 ]  = 0x83;
	entry[ 1 ]  = 8;
	entry[ 2 ]  = 'E';
	entry[ 4 ]  = 'X';
	entry[ 6 ]  = 'F';
	entry[ 8 ]  = 'A';
	entry[ 10 ] = 'T';
	entry[ 12 ] = 'V';
	entry[ 14 ] = 'O';
	entry[ 16 ] = 'L';

	/* Entry 3 (0x0460): file entry (0x85)
	 */
	entry      = &( image_data[ 0x0460 ] );
	entry[ 0 ] = 0x85;
	entry[ 1 ] = 0x02;
	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 4 ] ),
	 0x0020 );

	/* Entry 4 (0x0480): data stream (0xc0), contiguous flag 0x03, cluster 3, size 12, valid 10
	 */
	entry      = &( image_data[ 0x0480 ] );
	entry[ 0 ] = 0xc0;
	entry[ 1 ] = 0x03;
	entry[ 3 ] = 10;
	byte_stream_copy_from_uint64_little_endian(
	 &( entry[ 8 ] ),
	 (uint64_t) 10 );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 20 ] ),
	 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entry[ 24 ] ),
	 (uint64_t) 12 );

	/* Entry 5 (0x04a0): file entry name (0xc1): "exfile.txt"
	 */
	entry       = &( image_data[ 0x04a0 ] );
	entry[ 0 ]  = 0xc1;
	entry[ 2 ]  = 'e';
	entry[ 4 ]  = 'x';
	entry[ 6 ]  = 'f';
	entry[ 8 ]  = 'i';
	entry[ 10 ] = 'l';
	entry[ 12 ] = 'e';
	entry[ 14 ] = '.';
	entry[ 16 ] = 't';
	entry[ 18 ] = 'x';
	entry[ 20 ] = 't';

	/* Cluster 3 at 0x0600: "EXFAT_DATA!!"
	 */
	if( memory_copy(
	     &( image_data[ 0x0600 ] ),
	     "EXFAT_DATA!!",
	     12 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libfsfat_file_system_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_initialize(
     void )
{
	libcerror_error_t *error            = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int result                          = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 6;
	int number_of_memset_fail_tests     = 1;
	int test_number                     = 0;
#endif

	/* Initialize test
	 */
	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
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

	result = libfsfat_file_system_free(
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
	result = libfsfat_file_system_initialize(
	          NULL,
	          io_handle,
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

	file_system = (libfsfat_file_system_t *) 0x12345678UL;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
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

	result = libfsfat_file_system_initialize(
	          &file_system,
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

		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsfat_file_system_free(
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

		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( file_system != NULL )
			{
				libfsfat_file_system_free(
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

	/* Clean up
	 */
	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_file_system_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_free(
     void )
{
	libcerror_error_t *error            = NULL;
	int result                          = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
#endif

	/* Test error cases
	 */
	result = libfsfat_file_system_free(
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

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Initialize test
	 */
	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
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

	/* Test libfsfat_file_system_free with pthread_rwlock_destroy failing in libcthreads_read_write_lock_free
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	if( fsfat_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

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
	/* Clean up
	 */
	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif
	return( 0 );
}

/* Tests the libfsfat_file_system_check_if_cluster_block_first_read function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_check_if_cluster_block_first_read(
     void )
{
	libcerror_error_t *error                  = NULL;
	libfsfat_block_tree_t *cluster_block_tree = NULL;
	libfsfat_file_system_t *file_system       = NULL;
	libfsfat_io_handle_t *io_handle           = NULL;
	int result                                = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_block_tree_initialize(
	          &cluster_block_tree,
	          4096,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular first read
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          cluster_block_tree,
	          2,
	          1024,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test duplicate cluster read (loop detection)
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          cluster_block_tree,
	          2,
	          1024,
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

	/* Test error cases
	 */
	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          NULL,
	          cluster_block_tree,
	          3,
	          1536,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_check_if_cluster_block_first_read(
	          file_system,
	          NULL,
	          3,
	          1536,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfsfat_block_tree_free(
	          &cluster_block_tree,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( cluster_block_tree != NULL )
	{
		libfsfat_block_tree_free(
		 &cluster_block_tree,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_block_descriptor_free,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests FAT-16 file system operations end-to-end
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_fat16_operations(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t utf8_label[ 32 ];
	uint16_t utf16_label[ 32 ];
	uint16_t utf16_path_root[ 2 ]               = { '\\', 0 };
	uint16_t utf16_path_inner[ 18 ]             = { '\\', 'S', 'U', 'B', 'D', 'I', 'R', '\\', 'I', 'N', 'N', 'E', 'R', '.', 'T', 'X', 'T', 0 };
	uint16_t utf16_path_missing[ 9 ]            = { '\\', 'M', 'I', 'S', 'S', 'I', 'N', 'G', 0 };
	uint16_t utf16_path_empty_seg[ 4 ]          = { '\\', '\\', 'A', 0 };

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	size_t label_size                           = 0;
	int number_of_extents                       = 0;
	int result                                  = 0;

	fsfat_test_file_system_build_fat16_image(
	 image_data,
	 4096 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_allocation_table
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_allocation_table error cases (already set, NULL, missing io_handle)
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_allocation_table(
	          NULL,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_root_directory (by range, size > 0)
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases for read_root_directory
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_root_directory(
	          NULL,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test volume label getters
	 */
	result = libfsfat_file_system_get_utf8_volume_label_size(
	          file_system,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 11 );

	result = libfsfat_file_system_get_utf8_volume_label(
	          file_system,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_label,
	  "TESTVOLUME",
	  11 ),
	 0 );

	result = libfsfat_file_system_get_utf16_volume_label_size(
	          file_system,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "label_size",
	 label_size,
	 (size_t) 11 );

	result = libfsfat_file_system_get_utf16_volume_label(
	          file_system,
	          utf16_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Volume label error cases
	 */
	result = libfsfat_file_system_get_utf8_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf8_volume_label(
	          NULL,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf16_volume_label_size(
	          NULL,
	          &label_size,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_utf16_volume_label(
	          NULL,
	          utf16_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory (cache miss then cache hit)
	 */
	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory",
	 directory );

	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_directory(
	          NULL,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory_entry_by_identifier (FAT short name + backward VFAT LFN)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_directory_entry_by_identifier on terminator (returns 0), volume label (-1), unallocated (-1)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x04a0,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0400,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0420,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_root_directory
	 */
	result = libfsfat_file_system_get_root_directory(
	          file_system,
	          file_io_handle,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_root_directory(
	          NULL,
	          file_io_handle,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_identifier (0 = root, 0x0460 = hello.txt)
	 */
	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_identifier(
	          NULL,
	          file_io_handle,
	          0,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf8_path (root, nested file, missing, empty segment, error cases)
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\SUBDIR\\INNER.TXT",
	          17,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\MISSING",
	          8,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\\\A",
	          3,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          NULL,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\",
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf16_path
	 */
	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_root,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_inner,
	          17,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_missing,
	          8,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_empty_seg,
	          3,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          NULL,
	          file_io_handle,
	          utf16_path_root,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          NULL,
	          1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          utf16_path_root,
	          (size_t) SSIZE_MAX + 1,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_data_stream on fragmented chain (cluster 3 -> cluster 5, size 600)
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	result = libcdata_array_get_number_of_entries(
	          data_extents_array,
	          &number_of_extents,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_extents",
	 number_of_extents,
	 2 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases for get_data_stream
	 */
	result = libfsfat_file_system_get_data_stream(
	          NULL,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_UNKNOWN;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          600,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

	/* Clean up
	 */
	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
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
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests exFAT file system operations (cluster root dir, contiguous data stream, entry by identifier)
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_exfat_operations(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t utf8_label[ 32 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	int result                                  = 0;

	fsfat_test_file_system_build_exfat_image(
	 image_data,
	 4096 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0400;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_root_directory by cluster (size == 0)
	 */
	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0,
	          0,
	          2,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_utf8_volume_label(
	          file_system,
	          utf8_label,
	          32,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "memory_compare",
	 memory_compare(
	  utf8_label,
	  "EXFATVOL",
	  9 ),
	 0 );

	/* Test exFAT read_directory_entry_by_identifier (file entry + stream + name)
	 */
	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x0460,
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	result = libfsfat_directory_entry_free(
	          &directory_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_entry_by_utf8_path on exFAT file
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          (const uint8_t *) "\\exfile.txt",
	          11,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_data_stream with exFAT contiguous flag 0x02
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          10,
	          0x03,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "data_stream",
	 data_stream );

	/* Clean up
	 */
	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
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
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests file_system error, corrupted directory, and edge-case paths
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_error_cases(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t invalid_utf8_path[ 3 ]        = { '\\', 0xff, 0x00 };
	uint16_t invalid_utf16_path[ 3 ]      = { '\\', 0xd800, 0 };

	libbfio_handle_t *file_io_handle      = NULL;
	libcdata_array_t *data_extents_array  = NULL;
	libcerror_error_t *error              = NULL;
	libfdata_stream_t *data_stream        = NULL;
	libfsfat_directory_t *directory       = NULL;
	libfsfat_file_entry_t *file_entry     = NULL;
	libfsfat_file_system_t *file_system   = NULL;
	libfsfat_io_handle_t *io_handle       = NULL;
	uint8_t *entry                        = NULL;
	int result                            = 0;

	/* Initialize test with FAT-16 image
	 */
	result = fsfat_test_file_system_build_fat16_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_allocation_table with out-of-range offset
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x2000,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Read valid allocation table and root directory
	 */
	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_root_directory(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_directory error cases: NULL args, already-set directory, unsupported format
	 */
	result = libfsfat_file_system_read_directory(
	          NULL,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	directory = (libfsfat_directory_t *) 0x12345678UL;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	directory = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->file_system_format = 0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test FAT-12 and FAT-32 switch branches in read_directory
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT12;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_directory_free(
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

	/* Test read_directory with duplicate '.' entry
	 */
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     ".          ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory with duplicate '..' entry
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "..         ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory with duplicate volume label entry
	 */
	entry = &( image_data[ 0x0600 ] );
	if( memory_copy(
	     entry,
	     "VOL1       ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry[ 11 ] = 0x08;
	entry = &( image_data[ 0x0620 ] );
	if( memory_copy(
	     entry,
	     "VOL2       ",
	     11 ) == NULL )
	{
		goto on_error;
	}
	entry[ 11 ] = 0x08;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test read_directory_by_range with duplicate '.', '..', volume label, and invalid offset/size
	 */
	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0600,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          -1,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          NULL,
	          file_io_handle,
	          0x0400,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	directory = (libfsfat_directory_t *) 0x12345678UL;

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x0400,
	          512,
	          &directory,
	          &error );

	directory = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_read_directory_by_range(
	          file_system,
	          file_io_handle,
	          0x2000,
	          512,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_directory on failing cluster (2 has duplicate volume label)
	 */
	result = libfsfat_file_system_get_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_identifier with out-of-range offset
	 */
	result = libfsfat_file_system_get_file_entry_by_identifier(
	          file_system,
	          file_io_handle,
	          0x2000,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_file_entry_by_utf8_path / utf16_path with invalid Unicode
	 */
	result = libfsfat_file_system_get_file_entry_by_utf8_path(
	          file_system,
	          file_io_handle,
	          invalid_utf8_path,
	          2,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_file_entry_by_utf16_path(
	          file_system,
	          file_io_handle,
	          invalid_utf16_path,
	          2,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_data_stream edge cases: NULL args, empty size, invalid format, segment_size > size
	 */
	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_get_data_stream(
	          NULL,
	          3,
	          100,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          0,
	          NULL,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          0,
	          data_extents_array,
	          NULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test empty file (size 0)
	 */
	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          0,
	          0,
	          0,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test contiguous exFAT data stream where segment_size > size (size 100 < 512)
	 */
	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          100,
	          1,
	          data_extents_array,
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_stream_free(
	          &data_stream,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exFAT read_directory corrupted entries: orphaned data_stream, duplicate data_stream, orphaned name
	 */
	if( memory_set(
	     &( image_data[ 0x0600 ] ),
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	image_data[ 0x0600 ] = 0xc0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	image_data[ 0x0600 ] = 0xc1;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	image_data[ 0x0600 ] = 0x85;
	image_data[ 0x0601 ] = 2;
	image_data[ 0x0620 ] = 0xc0;
	image_data[ 0x0640 ] = 0xc0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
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
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_file_system_read_directory and read_directory_by_range functions
 * with directory entries that are not valid
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_corrupted_directory(
     void )
{
	/* Per test case: the expected number of file entries of read_directory and
	 * read_directory_by_range, where -1 represents an error, and the first bytes of up to
	 * 3 directory entries: entry type or first character, the second byte and the byte
	 * at offset 11 that contains the attribute flags
	 * A directory read by range has no self or parent entry and no exFAT entry sets
	 */
	int test_cases[ 13 ][ 11 ] = {
		/* Duplicate self "." entry */
		{ -1, 2, '.', ' ', 0x10, '.', ' ', 0x10, 0, 0, 0 },
		/* Duplicate parent ".." entry */
		{ -1, 2, '.', '.', 0x10, '.', '.', 0x10, 0, 0, 0 },
		/* Duplicate volume label */
		{ -1, -1, 'A', 'B', 0x08, 'C', 'D', 0x08, 0, 0, 0 },
		/* VFAT long name with a missing sequence number */
		{ -1, -1, 0x43, 'a', 0x0f, 0x01, 'b', 0x0f, 0, 0, 0 },
		/* VFAT long name that is started again */
		{ 1, 1, 0x41, 'a', 0x0f, 0x41, 'b', 0x0f, 'F', 'G', 0x20 },
		/* VFAT long name without a short name at the end of the directory */
		{ 0, 0, 0x41, 'a', 0x0f, 0, 0, 0, 0, 0, 0 },
		/* exFAT data stream without a file entry */
		{ -1, 0, 0xc0, 0x01, 0, 0, 0, 0, 0, 0, 0 },
		/* exFAT duplicate data stream */
		{ -1, 0, 0x85, 0x02, 0, 0xc0, 0x01, 0, 0xc0, 0x01, 0 },
		/* exFAT file name without a file entry */
		{ -1, 0, 0xc1, 0x00, 0, 0, 0, 0, 0, 0, 0 },
		/* exFAT duplicate volume label */
		{ -1, 0, 0x83, 0x00, 0, 0x83, 0x00, 0, 0, 0, 0 },
		/* Unallocated entry followed by a file */
		{ 1, 1, 0xe5, 'a', 0x20, 'F', 'G', 0x20, 0, 0, 0 },
		/* A single self entry */
		{ 0, 1, '.', ' ', 0x10, 0, 0, 0, 0, 0, 0 },
		/* A single parent entry */
		{ 0, 1, '.', '.', 0x10, 0, 0, 0, 0, 0, 0 } };

	uint8_t image_data[ 4096 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfsfat_directory_t *directory     = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	uint8_t *entry                      = NULL;
	int entry_index                     = 0;
	int function_index                  = 0;
	int is_exfat                        = 0;
	int number_of_file_entries          = 0;
	int result                          = 0;
	int test_number                     = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 13;
	     test_number++ )
	{
		memory_set(
		 image_data,
		 0,
		 4096 );

		byte_stream_copy_from_uint16_little_endian(
		 &( image_data[ 0x0204 ] ),
		 0xffff );

		is_exfat = ( test_cases[ test_number ][ 2 ] == 0x83 )
		        || ( test_cases[ test_number ][ 2 ] == 0x85 )
		        || ( test_cases[ test_number ][ 2 ] == 0xc0 )
		        || ( test_cases[ test_number ][ 2 ] == 0xc1 );

		io_handle->file_system_format = is_exfat ? LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT : LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

		for( entry_index = 0;
		     entry_index < 3;
		     entry_index++ )
		{
			if( test_cases[ test_number ][ 2 + ( entry_index * 3 ) ] == 0 )
			{
				break;
			}
			entry = &( image_data[ 0x0600 + ( entry_index * 32 ) ] );

			if( is_exfat == 0 )
			{
				memory_set(
				 entry,
				 ' ',
				 11 );
			}
			entry[ 0 ]  = (uint8_t) test_cases[ test_number ][ 2 + ( entry_index * 3 ) ];
			entry[ 1 ]  = (uint8_t) test_cases[ test_number ][ 3 + ( entry_index * 3 ) ];
			entry[ 11 ] = (uint8_t) test_cases[ test_number ][ 4 + ( entry_index * 3 ) ];
		}
		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsfat_file_system_read_allocation_table(
		          file_system,
		          file_io_handle,
		          0x0200,
		          512,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( function_index = 0;
		     function_index < 2;
		     function_index++ )
		{
			if( function_index == 0 )
			{
				result = libfsfat_file_system_read_directory(
				          file_system,
				          file_io_handle,
				          2,
				          &directory,
				          &error );
			}
			else
			{
				result = libfsfat_file_system_read_directory_by_range(
				          file_system,
				          file_io_handle,
				          0x0600,
				          512,
				          &directory,
				          &error );
			}
			if( test_cases[ test_number ][ function_index ] >= 0 )
			{
				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libfsfat_directory_get_number_of_file_entries(
				          directory,
				          &number_of_file_entries,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "number_of_file_entries",
				 number_of_file_entries,
				 test_cases[ test_number ][ function_index ] );

				result = libfsfat_directory_free(
				          &directory,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			else
			{
				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				FSFAT_TEST_ASSERT_IS_NULL(
				 "directory",
				 directory );

				FSFAT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
		result = libfsfat_file_system_free(
		          &file_system,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test a directory of which the cluster chain refers to itself
	 */
	memory_set(
	 image_data,
	 0,
	 4096 );

	memory_set(
	 &( image_data[ 0x0600 ] ),
	 0xe5,
	 512 );

	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0204 ] ),
	 2 );

	io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          512,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a directory of which the cluster chain continues outside the allocation table
	 */
	memory_set(
	 &( image_data[ 0x0a00 ] ),
	 0xe5,
	 512 );

	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 0x0204 ] ),
	 4 );

	io_handle->total_number_of_clusters = 4;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_allocation_table(
	          file_system,
	          file_io_handle,
	          0x0200,
	          16,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

	libcerror_error_free(
	 &error );

	/* Test an unsupported file system format
	 */
	io_handle->file_system_format = 0;

	result = libfsfat_file_system_read_directory(
	          file_system,
	          file_io_handle,
	          2,
	          &directory,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "directory",
	 directory );

	libcerror_error_free(
	 &error );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_file_system functions with a file system without an IO handle
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_missing_io_handle(
     void )
{
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	int result                                  = 0;
	int test_number                             = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_read_directory_entry_by_identifier(
	          file_system,
	          NULL,
	          512,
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

	file_system->io_handle = NULL;

	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		switch( test_number )
		{
			case 0:
				result = libfsfat_file_system_read_allocation_table(
				          file_system,
				          NULL,
				          0,
				          512,
				          &error );
				break;

			case 1:
				result = libfsfat_file_system_read_directory(
				          file_system,
				          NULL,
				          2,
				          &directory,
				          &error );
				break;

			case 2:
				result = libfsfat_file_system_read_directory_by_range(
				          file_system,
				          NULL,
				          0,
				          512,
				          &directory,
				          &error );
				break;

			case 3:
				result = libfsfat_file_system_read_directory_entry_by_identifier(
				          file_system,
				          NULL,
				          512,
				          &directory_entry,
				          &error );
				break;

			case 4:
				result = libfsfat_file_system_read_root_directory(
				          file_system,
				          NULL,
				          0,
				          512,
				          0,
				          &error );
				break;

			case 5:
				result = libfsfat_file_system_get_data_stream(
				          file_system,
				          2,
				          512,
				          0,
				          NULL,
				          &data_stream,
				          &error );
				break;

			case 6:
				result = libfsfat_file_system_get_root_directory(
				          file_system,
				          NULL,
				          &file_entry,
				          &error );
				break;

			default:
				result = libfsfat_file_system_get_file_entry_by_identifier(
				          file_system,
				          NULL,
				          512,
				          &file_entry,
				          &error );
				break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "data_stream",
		 data_stream );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "directory",
		 directory );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "directory_entry",
		 directory_entry );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "file_entry",
		 file_entry );
	}
	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_file_system_get_data_stream and read_directory_entry_by_identifier functions
 * with cluster chains and directory entry sets that are not valid
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_entry_sets(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t utf8_name[ 16 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	int entry_index                             = 0;
	int result                                  = 0;
	int test_number                             = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The first cluster is set to offset 0 so that cluster number 4 starts at offset 1024
	 */
	io_handle->bytes_per_sector     = 512;
	io_handle->cluster_block_size   = 512;
	io_handle->first_cluster_offset = 0;
	io_handle->volume_size          = 4096;

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		memory_set(
		 image_data,
		 0,
		 4096 );

		io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
		io_handle->total_number_of_clusters = 16;

		/* exFAT file entry in the last directory entry of cluster 4,
		 * with its data stream and file name in cluster 5
		 */
		image_data[ 0x05e0 ] = 0x85;
		image_data[ 0x05e1 ] = 0x02;

		image_data[ 0x0600 ] = 0xc0;
		image_data[ 0x0601 ] = 0x03;
		image_data[ 0x0603 ] = 2;
		image_data[ 0x0608 ] = 7;
		image_data[ 0x0614 ] = 6;
		image_data[ 0x0618 ] = 9;

		image_data[ 0x0620 ] = 0xc1;
		image_data[ 0x0622 ] = 'a';
		image_data[ 0x0624 ] = 'b';

		/* The next file entry
		 */
		image_data[ 0x0640 ] = 0x85;

		byte_stream_copy_from_uint32_little_endian(
		 &( image_data[ 0x0200 + ( 4 * 4 ) ] ),
		 5 );

		if( test_number == 1 )
		{
			/* Duplicate data stream, followed by the file name and the next file entry
			 */
			memory_copy(
			 &( image_data[ 0x0660 ] ),
			 &( image_data[ 0x0640 ] ),
			 32 );
			memory_copy(
			 &( image_data[ 0x0640 ] ),
			 &( image_data[ 0x0620 ] ),
			 32 );
			memory_copy(
			 &( image_data[ 0x0620 ] ),
			 &( image_data[ 0x0600 ] ),
			 32 );
		}
		else if( test_number == 2 )
		{
			/* Cluster number 8 is outside the allocation table
			 */
			io_handle->total_number_of_clusters = 8;

			byte_stream_copy_from_uint32_little_endian(
			 &( image_data[ 0x0200 + ( 4 * 4 ) ] ),
			 8 );

			memory_copy(
			 &( image_data[ 0x0c00 ] ),
			 &( image_data[ 0x0620 ] ),
			 32 );

			for( entry_index = 1;
			     entry_index < 16;
			     entry_index++ )
			{
				memory_copy(
				 &( image_data[ 0x0c00 + ( entry_index * 32 ) ] ),
				 &( image_data[ 0x0c00 ] ),
				 32 );
			}
		}
		else if( test_number >= 3 )
		{
			io_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;

			memory_set(
			 image_data,
			 0,
			 4096 );

			memory_set(
			 &( image_data[ 0x0440 ] ),
			 ' ',
			 11 );

			image_data[ 0x0440 ] = 'A';
			image_data[ 0x044b ] = 0x20;

			/* VFAT long name entries
			 */
			image_data[ 0x0420 ] = 0x01;
			image_data[ 0x0421 ] = 'b';
			image_data[ 0x042b ] = 0x0f;
			image_data[ 0x0400 ] = 0x43;
			image_data[ 0x040b ] = 0x0f;

			if( test_number == 4 )
			{
				/* Volume label
				 */
				image_data[ 0x044b ] = 0x08;
			}
			else if( test_number == 5 )
			{
				/* Empty entry
				 */
				memory_set(
				 &( image_data[ 0x0440 ] ),
				 0,
				 32 );
			}
			else if( test_number == 6 )
			{
				/* The identifier refers to a VFAT long name entry
				 */
				memory_copy(
				 &( image_data[ 0x0440 ] ),
				 &( image_data[ 0x0420 ] ),
				 32 );
			}
		}
		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsfat_file_system_read_allocation_table(
		          file_system,
		          file_io_handle,
		          0x0200,
		          32,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsfat_file_system_read_directory_entry_by_identifier(
		          file_system,
		          file_io_handle,
		          ( test_number < 3 ) ? 0x05e0 : 0x0440,
		          &directory_entry,
		          &error );

		if( test_number == 0 )
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSFAT_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			FSFAT_TEST_ASSERT_EQUAL_UINT64(
			 "directory_entry->data_size",
			 directory_entry->data_size,
			 (uint64_t) 9 );

			FSFAT_TEST_ASSERT_EQUAL_UINT32(
			 "directory_entry->data_start_cluster",
			 directory_entry->data_start_cluster,
			 (uint32_t) 6 );

			result = libfsfat_directory_entry_get_utf8_name(
			          directory_entry,
			          utf8_name,
			          16,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = memory_compare(
			          utf8_name,
			          "ab",
			          3 );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libfsfat_directory_entry_free(
			          &directory_entry,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			if( test_number == 5 )
			{
				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );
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
			FSFAT_TEST_ASSERT_IS_NULL(
			 "directory_entry",
			 directory_entry );
		}
		result = libfsfat_file_system_free(
		          &file_system,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test get_data_stream with a cluster chain that refers to itself (test 0),
	 * that refers to a cluster outside the allocation table (test 1),
	 * without clusters (test 2) and with an already set data stream (test 3)
	 */
	io_handle->file_system_format   = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->first_cluster_offset = 0x0600;

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		memory_set(
		 image_data,
		 0,
		 4096 );

		byte_stream_copy_from_uint16_little_endian(
		 &( image_data[ 0x0206 ] ),
		 ( test_number == 1 ) ? 4 : 3 );

		/* Cluster number 4 is outside an allocation table of 4 clusters
		 */
		io_handle->total_number_of_clusters = ( test_number == 1 ) ? 4 : 8;

		result = libfsfat_file_system_initialize(
		          &file_system,
		          io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsfat_file_system_read_allocation_table(
		          file_system,
		          file_io_handle,
		          0x0200,
		          8,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_array_initialize(
		          &data_extents_array,
		          0,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number == 2 )
		{
			io_handle->total_number_of_clusters = 0;
		}
		else if( test_number == 3 )
		{
			data_stream = (libfdata_stream_t *) 0x12345678UL;
		}
		result = libfsfat_file_system_get_data_stream(
		          file_system,
		          3,
		          4096,
		          0,
		          data_extents_array,
		          &data_stream,
		          &error );

		if( test_number == 3 )
		{
			FSFAT_TEST_ASSERT_EQUAL_INTPTR(
			 "data_stream",
			 (intptr_t) data_stream,
			 (intptr_t) 0x12345678UL );

			data_stream = NULL;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "data_stream",
		 data_stream );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libcdata_array_free(
		          &data_extents_array,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfsfat_file_system_free(
		          &file_system,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_io_handle_free(
	          &io_handle,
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
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_FSFAT_TEST_MEMORY )

/* Sets up a file system on the FAT-16 or exFAT test image
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_file_system_setup(
            libfsfat_file_system_t **file_system,
            libfsfat_io_handle_t *io_handle,
            libbfio_handle_t *file_io_handle,
            int read_allocation_table,
            int read_root_directory,
            libcerror_error_t **error )
{
	int is_exfat = 0;

	if( libfsfat_file_system_initialize(
	     file_system,
	     io_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( read_allocation_table != 0 )
	{
		if( libfsfat_file_system_read_allocation_table(
		     *file_system,
		     file_io_handle,
		     0x0200,
		     512,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( read_root_directory != 0 )
	{
		is_exfat = io_handle->file_system_format == LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;

		if( libfsfat_file_system_read_root_directory(
		     *file_system,
		     file_io_handle,
		     0x0400,
		     is_exfat ? 0 : 512,
		     is_exfat ? 2 : 0,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Runs one of the file system operations and frees the output
 * Returns the result of the operation or -2 if the output of a failed operation was set
 */
static int fsfat_test_file_system_run_operation(
            int operation,
            libfsfat_file_system_t *file_system,
            libbfio_handle_t *file_io_handle,
            libcerror_error_t **error )
{
	uint16_t utf16_path[ 18 ]                   = { '\\', 'S', 'U', 'B', 'D', 'I', 'R', '\\', 'I', 'N', 'N', 'E', 'R', '.', 'T', 'X', 'T', 0 };
	uint16_t utf16_exfat_path[ 12 ]             = { '\\', 'e', 'x', 'f', 'i', 'l', 'e', '.', 't', 'x', 't', 0 };

	libcdata_array_t *data_extents_array        = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	uint64_t identifier                         = 0x0460;
	int is_exfat                                = 0;
	int result                                  = 0;

	is_exfat = file_system->io_handle->file_system_format == LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;

	switch( operation )
	{
		case 0:
			result = libfsfat_file_system_read_allocation_table(
			          file_system,
			          file_io_handle,
			          0x0200,
			          512,
			          error );
			break;

		case 1:
			result = libfsfat_file_system_read_root_directory(
			          file_system,
			          file_io_handle,
			          0x0400,
			          is_exfat ? 0 : 512,
			          is_exfat ? 2 : 0,
			          error );
			break;

		case 2:
			result = libfsfat_file_system_read_directory(
			          file_system,
			          file_io_handle,
			          2,
			          &directory,
			          error );
			break;

		case 3:
			result = libfsfat_file_system_get_file_entry_by_identifier(
			          file_system,
			          file_io_handle,
			          identifier,
			          &file_entry,
			          error );
			break;

		case 4:
			result = libfsfat_file_system_get_file_entry_by_utf8_path(
			          file_system,
			          file_io_handle,
			          (uint8_t *) ( is_exfat ? "\\exfile.txt" : "\\SUBDIR\\INNER.TXT" ),
			          is_exfat ? 11 : 17,
			          &file_entry,
			          error );
			break;

		case 5:
			result = libfsfat_file_system_get_file_entry_by_utf16_path(
			          file_system,
			          file_io_handle,
			          is_exfat ? utf16_exfat_path : utf16_path,
			          is_exfat ? 11 : 17,
			          &file_entry,
			          error );
			break;

		case 6:
			if( libcdata_array_initialize(
			     &data_extents_array,
			     0,
			     error ) != 1 )
			{
				result = -1;

				break;
			}
			/* The FAT-16 image stores cluster 3 and 5 as a fragmented file
			 * and the exFAT image uses the data stream flags for contiguous data
			 */
			result = libfsfat_file_system_get_data_stream(
			          file_system,
			          3,
			          is_exfat ? 12 : 600,
			          is_exfat ? 0x03 : 0,
			          data_extents_array,
			          &data_stream,
			          error );
			break;

		case 7:
			result = libfsfat_file_system_read_directory_entry_by_identifier(
			          file_system,
			          file_io_handle,
			          identifier,
			          &directory_entry,
			          error );
			break;
	}
	if( ( result != 1 )
	 && ( ( directory != NULL )
	  || ( directory_entry != NULL )
	  || ( file_entry != NULL )
	  || ( data_stream != NULL ) ) )
	{
		result = -2;
	}
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	return( result );
}

/* Tests the libfsfat_file_system functions with failing memory functions and reads
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_memory_failures(
     void )
{
	uint8_t image_data[ 4096 ];

	fsfat_test_failing_io_handle_t failing_io_handle;

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int *attempts_before_fail           = NULL;
	int function_index                  = 0;
	int image_index                     = 0;
	int operation                       = 0;
	int result                          = 0;
	int test_number                     = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->volume_size              = 4096;

	for( image_index = 0;
	     image_index < 2;
	     image_index++ )
	{
		if( image_index == 0 )
		{
			result = fsfat_test_file_system_build_fat16_image(
			          image_data,
			          4096 );

			io_handle->file_system_format   = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
			io_handle->first_cluster_offset = 0x0600;
		}
		else
		{
			result = fsfat_test_file_system_build_exfat_image(
			          image_data,
			          4096 );

			io_handle->file_system_format   = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
			io_handle->first_cluster_offset = 0x0400;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsfat_test_open_failing_file_io_handle(
		          &file_io_handle,
		          &failing_io_handle,
		          image_data,
		          4096,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Function index 4 fails the reads of the file IO handle
		 */
		for( function_index = 0;
		     function_index < 5;
		     function_index++ )
		{
			switch( function_index )
			{
				case 0:
					attempts_before_fail = &fsfat_test_malloc_attempts_before_fail;
					break;

				/* An optimized build can ignore the result of memset and memcpy
				 */
#if defined( OPTIMIZATION_DISABLED )
				case 1:
					attempts_before_fail = &fsfat_test_memset_attempts_before_fail;
					break;

				case 2:
					attempts_before_fail = &fsfat_test_memcpy_attempts_before_fail;
					break;

#endif /* defined( OPTIMIZATION_DISABLED ) */

				case 3:
					attempts_before_fail = &fsfat_test_realloc_attempts_before_fail;
					break;

				case 4:
					attempts_before_fail = &( failing_io_handle.reads_before_fail );
					break;

				default:
					continue;
			}
			for( operation = 0;
			     operation < 8;
			     operation++ )
			{
				/* Creating a file entry with failing memory functions is tested
				 * by fsfat_test_file_entry_initialize
				 */
				if( ( function_index <= 1 )
				 && ( operation >= 3 )
				 && ( operation <= 5 ) )
				{
					continue;
				}
				/* The exFAT image has no sub directory in cluster 2
				 */
				if( ( image_index == 1 )
				 && ( operation == 2 ) )
				{
					continue;
				}
				for( test_number = 0;
				     test_number < 256;
				     test_number++ )
				{
					result = fsfat_test_file_system_setup(
					          &file_system,
					          io_handle,
					          file_io_handle,
					          operation != 0,
					          ( operation == 4 ) || ( operation == 5 ),
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					*attempts_before_fail = test_number;

					result = fsfat_test_file_system_run_operation(
					          operation,
					          file_system,
					          file_io_handle,
					          &error );

					if( *attempts_before_fail != -1 )
					{
						*attempts_before_fail = -1;

						/* All calls of the memory function have been tested
						 */
						FSFAT_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						test_number = 256;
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
					result = libfsfat_file_system_free(
					          &file_system,
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* All calls of the function that fails must have been tested
				 */
				FSFAT_TEST_ASSERT_GREATER_THAN_INT(
				 "test_number",
				 test_number,
				 256 );
			}
		}
		result = fsfat_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fsfat_test_malloc_attempts_before_fail  = -1;
	fsfat_test_memset_attempts_before_fail  = -1;
	fsfat_test_memcpy_attempts_before_fail  = -1;
	fsfat_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Writes a short name directory entry
 */
static void fsfat_test_file_system_set_short_name_entry(
             uint8_t *entry,
             char first_character,
             uint8_t attribute_flags,
             uint16_t cluster_number,
             uint32_t data_size )
{
	memory_set(
	 entry,
	 ' ',
	 11 );

	entry[ 0 ]  = (uint8_t) first_character;
	entry[ 11 ] = attribute_flags;

	byte_stream_copy_from_uint16_little_endian(
	 &( entry[ 26 ] ),
	 cluster_number );
	byte_stream_copy_from_uint32_little_endian(
	 &( entry[ 28 ] ),
	 data_size );
}

/* Writes the 18 VFAT long name entries of a long name
 */
static void fsfat_test_file_system_set_long_name_entries(
             uint8_t *data )
{
	int entry_index = 0;

	for( entry_index = 0;
	     entry_index < 18;
	     entry_index++ )
	{
		data[ entry_index * 32 ]          = (uint8_t) ( 18 - entry_index );
		data[ ( entry_index * 32 ) + 1 ]  = 'a';
		data[ ( entry_index * 32 ) + 11 ] = 0x0f;
	}
	data[ 0 ] |= 0x40;
}

/* Builds a FAT-32 image of 24576 bytes with arrays of more than 16 elements:
 *   0x0200: allocation table, directory cluster chain 2 -> 3 -> 4 and
 *           a file that is fragmented into 18 clusters: 10, 12, ... 44
 *   0x0400: root directory: 18 long name entries, short name, volume label and 20 files
 */
static void fsfat_test_file_system_build_large_fat32_image(
             uint8_t *image_data )
{
	int cluster_number = 0;
	int entry_index    = 0;

	memory_set(
	 image_data,
	 0,
	 24576 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 + ( 2 * 4 ) ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 + ( 3 * 4 ) ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 + ( 4 * 4 ) ] ),
	 0x0fffffffUL );

	for( cluster_number = 10;
	     cluster_number < 44;
	     cluster_number += 2 )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( image_data[ 0x0200 + ( cluster_number * 4 ) ] ),
		 cluster_number + 2 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 + ( 44 * 4 ) ] ),
	 0x0fffffffUL );

	fsfat_test_file_system_set_long_name_entries(
	 &( image_data[ 0x0400 ] ) );

	fsfat_test_file_system_set_short_name_entry(
	 &( image_data[ 0x0400 + ( 18 * 32 ) ] ),
	 'A',
	 0x20,
	 10,
	 18 * 512 );

	fsfat_test_file_system_set_short_name_entry(
	 &( image_data[ 0x0400 + ( 19 * 32 ) ] ),
	 'V',
	 0x08,
	 0,
	 0 );

	for( entry_index = 0;
	     entry_index < 20;
	     entry_index++ )
	{
		fsfat_test_file_system_set_short_name_entry(
		 &( image_data[ 0x0400 + ( ( 20 + entry_index ) * 32 ) ] ),
		 (char) ( 'B' + entry_index ),
		 0x20,
		 0,
		 0 );
	}
}

/* Builds an image of 8192 bytes with a cluster size of 2048 bytes and a directory in cluster 3
 * at offset 2048, if the first cluster offset is 0, with either:
 *   an exFAT file entry set with file name entries followed by 17 file entries, or
 *   a FAT file with 18 long name entries
 */
static void fsfat_test_file_system_build_large_cluster_image(
             uint8_t *image_data,
             int number_of_name_entries )
{
	int entry_index = 0;

	memory_set(
	 image_data,
	 0,
	 8192 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 0x0200 + ( 3 * 4 ) ] ),
	 0xffffffffUL );

	if( number_of_name_entries != 0 )
	{
		image_data[ 2048 ]      = 0x85;
		image_data[ 2048 + 32 ] = 0xc0;

		for( entry_index = 2;
		     entry_index < ( 2 + number_of_name_entries );
		     entry_index++ )
		{
			image_data[ 2048 + ( entry_index * 32 ) ]     = 0xc1;
			image_data[ 2048 + ( entry_index * 32 ) + 2 ] = 'a';
		}
		for( entry_index = 2 + number_of_name_entries;
		     entry_index < ( 19 + number_of_name_entries );
		     entry_index++ )
		{
			image_data[ 2048 + ( entry_index * 32 ) ] = 0x85;
		}
	}
	else
	{
		fsfat_test_file_system_set_long_name_entries(
		 &( image_data[ 2048 ] ) );

		fsfat_test_file_system_set_short_name_entry(
		 &( image_data[ 2048 + ( 18 * 32 ) ] ),
		 'A',
		 0x20,
		 0,
		 0 );
	}
}

/* Tests the libfsfat_file_system functions on large directories and fragmented files
 * with failing memory functions and reads
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_large_directory_failures(
     void )
{
	uint8_t image_data[ 24576 ];

	fsfat_test_failing_io_handle_t failing_io_handle;

	libbfio_handle_t *file_io_handle            = NULL;
	libcdata_array_t *data_extents_array        = NULL;
	libcerror_error_t *error                    = NULL;
	libfdata_stream_t *data_stream              = NULL;
	libfsfat_directory_t *directory             = NULL;
	libfsfat_directory_entry_t *directory_entry = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	libfsfat_file_system_t *file_system         = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
	int *attempts_before_fail                   = NULL;
	int expected_number_of_entries              = 0;
	int function_index                          = 0;
	int image_operation                         = 0;
	int number_of_entries                       = 0;
	int number_of_name_entries                  = 0;
	int operation                               = 0;
	int result                                  = 0;
	int test_number                             = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector         = 512;
	io_handle->total_number_of_clusters = 64;

	result = fsfat_test_open_failing_file_io_handle(
	          &file_io_handle,
	          &failing_io_handle,
	          image_data,
	          24576,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Operations: 0 to 2 and 6 use the FAT-32 image, 3, 4 and 7 the exFAT image and 5 and 8
	 * the FAT image with a cluster size of 2048 bytes
	 */
	for( operation = 0;
	     operation < 9;
	     operation++ )
	{
		/* Operations 7 and 8 use the images of operations 4 and 5
		 */
		image_operation = ( operation >= 7 ) ? operation - 3 : operation;

		if( ( operation < 3 )
		 || ( operation == 6 ) )
		{
			fsfat_test_file_system_build_large_fat32_image(
			 image_data );

			if( operation == 6 )
			{
				/* The fragmented file consists of 17 clusters, so that the array
				 * of extents is resized when the last extent is added
				 */
				byte_stream_copy_from_uint32_little_endian(
				 &( image_data[ 0x0200 + ( 42 * 4 ) ] ),
				 0x0fffffffUL );
			}
			io_handle->file_system_format   = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;
			io_handle->cluster_block_size   = 512;
			io_handle->first_cluster_offset = 0x0400;
		}
		else
		{
			/* A directory is read with 17 file name entries, which is the maximum
			 * of the format, and a file entry with 9
			 */
			number_of_name_entries = ( operation == 3 ) ? 17 : ( ( image_operation == 4 ) ? 9 : 0 );

			fsfat_test_file_system_build_large_cluster_image(
			 image_data,
			 number_of_name_entries );

			io_handle->file_system_format   = ( image_operation < 5 ) ? LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT : LIBFSFAT_FILE_SYSTEM_FORMAT_FAT32;
			io_handle->cluster_block_size   = 2048;
			io_handle->first_cluster_offset = 0;
		}
		io_handle->volume_size = 24576;

		for( function_index = 0;
		     function_index < 5;
		     function_index++ )
		{
			/* Creating a file entry with failing memory functions is tested
			 * by fsfat_test_file_entry_initialize
			 */
			if( ( function_index <= 1 )
			 && ( ( operation == 4 )
			  || ( operation == 5 ) ) )
			{
				continue;
			}
			switch( function_index )
			{
				case 0:
					attempts_before_fail = &fsfat_test_malloc_attempts_before_fail;
					break;

				/* An optimized build can ignore the result of memset and memcpy
				 */
#if defined( OPTIMIZATION_DISABLED )
				case 1:
					attempts_before_fail = &fsfat_test_memset_attempts_before_fail;
					break;

				case 2:
					attempts_before_fail = &fsfat_test_memcpy_attempts_before_fail;
					break;

#endif /* defined( OPTIMIZATION_DISABLED ) */

				case 3:
					attempts_before_fail = &fsfat_test_realloc_attempts_before_fail;
					break;

				case 4:
					attempts_before_fail = &( failing_io_handle.reads_before_fail );
					break;

				default:
					continue;
			}
			for( test_number = 0;
			     test_number < 512;
			     test_number++ )
			{
				result = fsfat_test_file_system_setup(
				          &file_system,
				          io_handle,
				          file_io_handle,
				          1,
				          0,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libcdata_array_initialize(
				          &data_extents_array,
				          0,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				switch( operation )
				{
					case 0:
						result = libfsfat_file_system_read_directory(
						          file_system,
						          file_io_handle,
						          2,
						          &directory,
						          &error );
						break;

					case 1:
						result = libfsfat_file_system_read_directory_by_range(
						          file_system,
						          file_io_handle,
						          0x0400,
						          3 * 512,
						          &directory,
						          &error );
						break;

					case 2:
						result = libfsfat_file_system_get_data_stream(
						          file_system,
						          10,
						          18 * 512,
						          0,
						          data_extents_array,
						          &data_stream,
						          &error );
						break;

					case 3:
						result = libfsfat_file_system_read_directory(
						          file_system,
						          file_io_handle,
						          3,
						          &directory,
						          &error );
						break;

					case 4:
						result = libfsfat_file_system_get_file_entry_by_identifier(
						          file_system,
						          file_io_handle,
						          2048,
						          &file_entry,
						          &error );
						break;

					case 5:
						result = libfsfat_file_system_get_file_entry_by_identifier(
						          file_system,
						          file_io_handle,
						          2048 + ( 18 * 32 ),
						          &file_entry,
						          &error );
						break;

					case 6:
						result = libfsfat_file_system_get_data_stream(
						          file_system,
						          10,
						          17 * 512,
						          0,
						          data_extents_array,
						          &data_stream,
						          &error );
						break;

					default:
						result = libfsfat_file_system_read_directory_entry_by_identifier(
						          file_system,
						          file_io_handle,
						          ( operation == 7 ) ? 2048 : 2048 + ( 18 * 32 ),
						          &directory_entry,
						          &error );
						break;
				}
				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					/* Check the number of files and extents of the complete read
					 */
					if( ( operation == 0 )
					 || ( operation == 1 )
					 || ( operation == 3 ) )
					{
						result = libfsfat_directory_get_number_of_file_entries(
						          directory,
						          &number_of_entries,
						          &error );

						FSFAT_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						expected_number_of_entries = ( operation == 3 ) ? 18 : 21;

						FSFAT_TEST_ASSERT_EQUAL_INT(
						 "number_of_entries",
						 number_of_entries,
						 expected_number_of_entries );
					}
					else if( ( operation == 2 )
					      || ( operation == 6 ) )
					{
						result = libcdata_array_get_number_of_entries(
						          data_extents_array,
						          &number_of_entries,
						          &error );

						FSFAT_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						expected_number_of_entries = ( operation == 2 ) ? 18 : 17;

						FSFAT_TEST_ASSERT_EQUAL_INT(
						 "number_of_entries",
						 number_of_entries,
						 expected_number_of_entries );
					}
					test_number = 512;
				}
				else
				{
					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					FSFAT_TEST_ASSERT_IS_NULL(
					 "directory",
					 directory );

					FSFAT_TEST_ASSERT_IS_NULL(
					 "directory_entry",
					 directory_entry );

					FSFAT_TEST_ASSERT_IS_NULL(
					 "file_entry",
					 file_entry );

					FSFAT_TEST_ASSERT_IS_NULL(
					 "data_stream",
					 data_stream );

					FSFAT_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				if( directory != NULL )
				{
					result = libfsfat_directory_free(
					          &directory,
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( directory_entry != NULL )
				{
					result = libfsfat_directory_entry_free(
					          &directory_entry,
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( file_entry != NULL )
				{
					result = libfsfat_file_entry_free(
					          &file_entry,
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( data_stream != NULL )
				{
					result = libfdata_stream_free(
					          &data_stream,
					          &error );

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				result = libcdata_array_free(
				          &data_extents_array,
				          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libfsfat_file_system_free(
				          &file_system,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			/* All calls of the function that fails must have been tested
			 */
			FSFAT_TEST_ASSERT_GREATER_THAN_INT(
			 "test_number",
			 test_number,
			 512 );
		}
	}
	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fsfat_test_malloc_attempts_before_fail  = -1;
	fsfat_test_memset_attempts_before_fail  = -1;
	fsfat_test_memcpy_attempts_before_fail  = -1;
	fsfat_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory != NULL )
	{
		libfsfat_directory_free(
		 &directory,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libfsfat_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( data_stream != NULL )
	{
		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsfat_file_system_get_data_stream function on contiguous exFAT data
 * with an extents array that is full and fails to be resized
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_get_data_stream_full_extents_array(
     void )
{
	libcdata_array_t *data_extents_array = NULL;
	libcerror_error_t *error             = NULL;
	libfdata_stream_t *data_stream       = NULL;
	libfsfat_file_system_t *file_system  = NULL;
	libfsfat_io_handle_t *io_handle      = NULL;
	int entry_index                      = 0;
	int result                           = 0;
	int test_number                      = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->volume_size              = 4096;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &data_extents_array,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The array grows in steps of 16 entries
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		result = libcdata_array_append_entry(
		          data_extents_array,
		          &entry_index,
		          NULL,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	fsfat_test_realloc_attempts_before_fail = 0;

	result = libfsfat_file_system_get_data_stream(
	          file_system,
	          3,
	          512,
	          0x03,
	          data_extents_array,
	          &data_stream,
	          &error );

	if( fsfat_test_realloc_attempts_before_fail != -1 )
	{
		fsfat_test_realloc_attempts_before_fail = -1;

		libfdata_stream_free(
		 &data_stream,
		 NULL );
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "data_stream",
		 data_stream );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = libcdata_array_free(
	          &data_extents_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_file_system_free(
	          &file_system,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fsfat_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_extents_array != NULL )
	{
		libcdata_array_free(
		 &data_extents_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsfat_extent_free,
		 NULL );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

/* Tests the libfsfat_file_system_initialize function with clock_gettime failing
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_initialize_clock_failure(
     void )
{
	libcerror_error_t *error            = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int result                          = 0;

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fsfat_test_clock_gettime_attempts_before_fail = 0;

	result = libfsfat_file_system_initialize(
	          &file_system,
	          io_handle,
	          &error );

	if( fsfat_test_clock_gettime_attempts_before_fail != -1 )
	{
		fsfat_test_clock_gettime_attempts_before_fail = -1;

		libfsfat_file_system_free(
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
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

#if defined( HAVE_FSFAT_TEST_MEMORY )

/* Tests the libfsfat_file_system_get_directory function, which reads a directory and
 * stores it in the cache, with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_file_system_get_directory_failures(
     void )
{
	uint8_t image_data[ 4096 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libfsfat_directory_t *directory     = NULL;
	libfsfat_file_system_t *file_system = NULL;
	libfsfat_io_handle_t *io_handle     = NULL;
	int *attempts_before_fail           = NULL;
	int function_index                  = 0;
	int result                          = 0;
	int test_number                     = 0;

	result = fsfat_test_file_system_build_fat16_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_io_handle_initialize(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->file_system_format       = LIBFSFAT_FILE_SYSTEM_FORMAT_FAT16;
	io_handle->bytes_per_sector         = 512;
	io_handle->cluster_block_size       = 512;
	io_handle->total_number_of_clusters = 8;
	io_handle->first_cluster_offset     = 0x0600;
	io_handle->volume_size              = 4096;

	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		switch( function_index )
		{
			case 0:
				attempts_before_fail = &fsfat_test_malloc_attempts_before_fail;
				break;

			/* An optimized build can ignore the result of memset and memcpy
			 */
#if defined( OPTIMIZATION_DISABLED )
			case 1:
				attempts_before_fail = &fsfat_test_memset_attempts_before_fail;
				break;

			case 2:
				attempts_before_fail = &fsfat_test_memcpy_attempts_before_fail;
				break;

#endif /* defined( OPTIMIZATION_DISABLED ) */

			case 3:
				attempts_before_fail = &fsfat_test_realloc_attempts_before_fail;
				break;

			default:
				continue;
		}
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			result = fsfat_test_file_system_setup(
			          &file_system,
			          io_handle,
			          file_io_handle,
			          1,
			          0,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*attempts_before_fail = test_number;

			result = libfsfat_file_system_get_directory(
			          file_system,
			          file_io_handle,
			          2,
			          &directory,
			          &error );

			if( *attempts_before_fail != -1 )
			{
				*attempts_before_fail = -1;

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				test_number = 256;
			}
			else
			{
				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				FSFAT_TEST_ASSERT_IS_NULL(
				 "directory",
				 directory );

				FSFAT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			/* The directory is managed by the cache of the file system
			 */
			directory = NULL;

			result = libfsfat_file_system_free(
			          &file_system,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		/* All calls of the function that fails must have been tested
		 */
		FSFAT_TEST_ASSERT_GREATER_THAN_INT(
		 "test_number",
		 test_number,
		 256 );
	}
	result = libfsfat_io_handle_free(
	          &io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	fsfat_test_malloc_attempts_before_fail  = -1;
	fsfat_test_memset_attempts_before_fail  = -1;
	fsfat_test_memcpy_attempts_before_fail  = -1;
	fsfat_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		libfsfat_file_system_free(
		 &file_system,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsfat_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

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

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_initialize",
	 fsfat_test_file_system_initialize );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_free",
	 fsfat_test_file_system_free );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_check_if_cluster_block_first_read",
	 fsfat_test_file_system_check_if_cluster_block_first_read );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_fat16_operations",
	 fsfat_test_file_system_fat16_operations );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_exfat_operations",
	 fsfat_test_file_system_exfat_operations );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_error_cases",
	 fsfat_test_file_system_error_cases );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_corrupted_directory",
	 fsfat_test_file_system_corrupted_directory );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_missing_io_handle",
	 fsfat_test_file_system_missing_io_handle );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_entry_sets",
	 fsfat_test_file_system_entry_sets );

#if defined( HAVE_FSFAT_TEST_MEMORY )

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_memory_failures",
	 fsfat_test_file_system_memory_failures );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_large_directory_failures",
	 fsfat_test_file_system_large_directory_failures );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_get_data_stream_full_extents_array",
	 fsfat_test_file_system_get_data_stream_full_extents_array );

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_get_directory_failures",
	 fsfat_test_file_system_get_directory_failures );

#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME )

	FSFAT_TEST_RUN(
	 "libfsfat_file_system_initialize_clock_failure",
	 fsfat_test_file_system_initialize_clock_failure );

#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_CLOCK_GETTIME ) */

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );
#endif
}
