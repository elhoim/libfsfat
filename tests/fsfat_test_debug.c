/*
 * Debug functions test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_unused.h"

#include "../libfsfat/libfsfat_debug.h"
#include "../libfsfat/libfsfat_definitions.h"
#include "../libfsfat/libfsfat_libfdatetime.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Test data
 */
uint8_t fsfat_test_debug_read_offsets_data1[ 4 ] = {
	0x79, 0x42, 0xdb, 0x4c };

/* Tests the libfsfat_debug_print_exfat_cluster_type function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_exfat_cluster_type(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_exfat_cluster_type(
	 0x00000000UL );
	libfsfat_debug_print_exfat_cluster_type(
	 0x00000001UL );
	libfsfat_debug_print_exfat_cluster_type(
	 0x00000002UL );
	libfsfat_debug_print_exfat_cluster_type(
	 0xfffffff0UL );
	libfsfat_debug_print_exfat_cluster_type(
	 0xfffffff7UL );
	libfsfat_debug_print_exfat_cluster_type(
	 0xfffffff8UL );

	return( 1 );
}

/* Tests the libfsfat_debug_print_exfat_directory_entry_type function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_exfat_directory_entry_type(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_exfat_directory_entry_type(
	 0x00 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0x81 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0x82 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0x83 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0x85 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0xc0 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0xc1 );
	libfsfat_debug_print_exfat_directory_entry_type(
	 0xff );

	return( 1 );
}

/* Tests the libfsfat_debug_print_fat12_cluster_type function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_fat12_cluster_type(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_fat12_cluster_type(
	 0x0000 );
	libfsfat_debug_print_fat12_cluster_type(
	 0x0001 );
	libfsfat_debug_print_fat12_cluster_type(
	 0x0002 );
	libfsfat_debug_print_fat12_cluster_type(
	 0x0ff0 );
	libfsfat_debug_print_fat12_cluster_type(
	 0x0ff7 );
	libfsfat_debug_print_fat12_cluster_type(
	 0x0ff8 );

	return( 1 );
}

/* Tests the libfsfat_debug_print_fat16_cluster_type function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_fat16_cluster_type(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_fat16_cluster_type(
	 0x0000 );
	libfsfat_debug_print_fat16_cluster_type(
	 0x0001 );
	libfsfat_debug_print_fat16_cluster_type(
	 0x0002 );
	libfsfat_debug_print_fat16_cluster_type(
	 0xfff0 );
	libfsfat_debug_print_fat16_cluster_type(
	 0xfff7 );
	libfsfat_debug_print_fat16_cluster_type(
	 0xfff8 );

	return( 1 );
}

/* Tests the libfsfat_debug_print_fat32_cluster_type function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_fat32_cluster_type(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_fat32_cluster_type(
	 0x00000000UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x00000001UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x00000002UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x0ffffff0UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x0ffffff7UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x0ffffff8UL );
	libfsfat_debug_print_fat32_cluster_type(
	 0x10000000UL );

	return( 1 );
}

/* Tests the libfsfat_debug_print_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_file_attribute_flags(
     void )
{
	/* Test invocation of function only
	 */
	libfsfat_debug_print_file_attribute_flags(
	 0x0000 );
	libfsfat_debug_print_file_attribute_flags(
	 LIBFSFAT_FILE_ATTRIBUTE_FLAG_READ_ONLY
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_HIDDEN
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_SYSTEM
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_VOLUME_LABEL
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_DIRECTORY
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_ARCHIVE
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_DEVICE );

	return( 1 );
}

/* Tests the libfsfat_debug_print_fat_date_time_value function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_fat_date_time_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfsfat_debug_print_fat_date_time_value(
	          "fsfat_test_debug_print_fat_date_time_value",
	          "test_time",
	          0x5221,
	          0x6000,
	          50,
	          0x80,
	          LIBFDATETIME_STRING_FORMAT_TYPE_ISO8601 | LIBFDATETIME_STRING_FORMAT_FLAG_DATE_TIME,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsfat_debug_print_fat_date_time_value(
	          "fsfat_test_debug_print_fat_date_time_value",
	          "test_time",
	          0x5221,
	          0x6000,
	          50,
	          0x80,
	          0xffffffffUL,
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

/* Tests the libfsfat_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 4 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libfsfat_debug_print_read_offsets(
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

	/* Test regular cases
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          fsfat_test_debug_read_offsets_data1,
	          sizeof( fsfat_test_debug_read_offsets_data1 ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer(
	              file_io_handle,
	              buffer,
	              sizeof( buffer ),
	              &error );

	FSFAT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsfat_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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
#if defined( HAVE_DEBUG_OUTPUT )
	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_exfat_cluster_type",
	 fsfat_test_debug_print_exfat_cluster_type );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_exfat_directory_entry_type",
	 fsfat_test_debug_print_exfat_directory_entry_type );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_fat12_cluster_type",
	 fsfat_test_debug_print_fat12_cluster_type );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_fat16_cluster_type",
	 fsfat_test_debug_print_fat16_cluster_type );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_fat32_cluster_type",
	 fsfat_test_debug_print_fat32_cluster_type );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_file_attribute_flags",
	 fsfat_test_debug_print_file_attribute_flags );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_fat_date_time_value",
	 fsfat_test_debug_print_fat_date_time_value );

	FSFAT_TEST_RUN(
	 "libfsfat_debug_print_read_offsets",
	 fsfat_test_debug_print_read_offsets );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
#else
	return( EXIT_SUCCESS );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#else
	return( EXIT_SUCCESS );
#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */
}
