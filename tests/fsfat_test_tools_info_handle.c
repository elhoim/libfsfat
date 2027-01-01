/*
 * Tools info_handle type test program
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

#include "fsfat_test_function_hooks.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_rwlock.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/digest_hash.h"
#include "../fsfattools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )
#include "../libfsfat/libfsfat_volume.h"
#endif

/* Writes a buffer to a file
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_write_image_file(
            const system_character_t *filename,
            const uint8_t *image_data,
            size_t image_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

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
	               image_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != image_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Builds a minimal synthetic FAT-12 volume image with files and a subdirectory
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_build_fat12_image(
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

	/* FAT-12 table: clusters 0, 1 reserved; clusters 2, 3, 4 EOF
	 */
	image_data[ 512 ] = 0xf8;
	image_data[ 513 ] = 0xff;
	image_data[ 514 ] = 0xff;
	image_data[ 515 ] = 0xff;
	image_data[ 516 ] = 0xff;
	image_data[ 517 ] = 0xff;
	image_data[ 518 ] = 0xff;
	image_data[ 519 ] = 0x0f;

	/* Root directory entry 0: Volume label "TESTVOL"
	 */
	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "TESTVOL    ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	/* Root directory entry 1: Read-only file "HELLO.TXT" with timestamps, cluster 2, size 5
	 */
	if( memory_copy(
	     &( image_data[ 1056 ] ),
	     "HELLO   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1056 + 11 ] = 0x21;
	image_data[ 1056 + 13 ] = 50;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 14 ] ),
	 0x6000 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 16 ] ),
	 0x5221 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 18 ] ),
	 0x5221 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 22 ] ),
	 0x6000 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 24 ] ),
	 0x5221 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 26 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1056 + 28 ] ),
	 5 );

	/* Root directory entry 2: Directory "SUBDIR", cluster 3
	 */
	if( memory_copy(
	     &( image_data[ 1088 ] ),
	     "SUBDIR     ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1088 + 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1088 + 26 ] ),
	 3 );

	/* Cluster 2 (offset 1536): "Hello"
	 */
	if( memory_copy(
	     &( image_data[ 1536 ] ),
	     "Hello",
	     5 ) == NULL )
	{
		return( -1 );
	}
	/* Cluster 3 (offset 2048): SUBDIR entries (., .., INNER.TXT)
	 */
	if( memory_copy(
	     &( image_data[ 2048 ] ),
	     ".          ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 2048 + 11 ] = 0x10;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 2048 + 26 ] ),
	 3 );

	if( memory_copy(
	     &( image_data[ 2080 ] ),
	     "..         ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 2080 + 11 ] = 0x10;

	if( memory_copy(
	     &( image_data[ 2112 ] ),
	     "INNER   TXT",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 2112 + 11 ] = 0x20;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 2112 + 26 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 2112 + 28 ] ),
	 5 );

	/* Cluster 4 (offset 2560): "Inner"
	 */
	if( memory_copy(
	     &( image_data[ 2560 ] ),
	     "Inner",
	     5 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Builds a minimal synthetic FAT-16 volume image
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_build_fat16_image(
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
	 4200 );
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

	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 512 ] ),
	 0xfff8 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 514 ] ),
	 0xffff );

	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "FAT16VOL   ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	return( 1 );
}

/* Builds a minimal synthetic FAT-32 volume image
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_build_fat32_image(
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
	image_data[ 1 ] = 0x58;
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
	image_data[ 21 ] = 0xf8;
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 32 ] ),
	 66000UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 36 ] ),
	 1UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 44 ] ),
	 2UL );
	image_data[ 66 ] = 0x29;
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 67 ] ),
	 0x12345678UL );
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 ] ),
	 0x0ffffff8UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 516 ] ),
	 0x0fffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 520 ] ),
	 0x0fffffffUL );

	if( memory_copy(
	     &( image_data[ 1024 ] ),
	     "FAT32VOL   ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1024 + 11 ] = 0x08;

	return( 1 );
}

/* Builds a minimal synthetic exFAT volume image
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_build_exfat_image(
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
	image_data[ 1 ] = 0x76;
	image_data[ 2 ] = 0x90;

	if( memory_copy(
	     &( image_data[ 3 ] ),
	     "EXFAT   ",
	     8 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 72 ] ),
	 (uint64_t) 8 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 80 ] ),
	 1UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 84 ] ),
	 1UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 88 ] ),
	 2UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 92 ] ),
	 6UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 96 ] ),
	 2UL );
	image_data[ 108 ] = 9;
	image_data[ 109 ] = 0;
	image_data[ 110 ] = 1;
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	/* exFAT allocation table (sector 1, offset 512)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 ] ),
	 0xfffffff8UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 516 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 520 ] ),
	 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 524 ] ),
	 0xffffffffUL );

	/* Root directory (cluster 2, offset 1024): volume label "EXVOL"
	 */
	image_data[ 1024 ]     = 0x83;
	image_data[ 1024 + 1 ] = 5;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1024 + 2 ] ),
	 'E' );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1024 + 4 ] ),
	 'X' );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1024 + 6 ] ),
	 'V' );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1024 + 8 ] ),
	 'O' );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1024 + 10 ] ),
	 'L' );

	/* File entry (0x85) at offset 1056
	 */
	image_data[ 1056 ]     = 0x85;
	image_data[ 1056 + 1 ] = 2;
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 4 ] ),
	 0x0020 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 8 ] ),
	 0x6000 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 10 ] ),
	 0x5221 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 12 ] ),
	 0x6000 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 14 ] ),
	 0x5221 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 16 ] ),
	 0x6000 );
	byte_stream_copy_from_uint16_little_endian(
	 &( image_data[ 1056 + 18 ] ),
	 0x5221 );

	/* Data stream (0xc0) at offset 1088
	 */
	image_data[ 1088 ]     = 0xc0;
	image_data[ 1088 + 1 ] = 0x03;
	image_data[ 1088 + 3 ] = 9;
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 1088 + 8 ] ),
	 (uint64_t) 5 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1088 + 20 ] ),
	 3UL );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 1088 + 24 ] ),
	 (uint64_t) 5 );

	/* File name (0xc1) at offset 1120: "exfat.txt"
	 */
	image_data[ 1120 ]      = 0xc1;
	image_data[ 1120 + 2 ]  = 'e';
	image_data[ 1120 + 4 ]  = 'x';
	image_data[ 1120 + 6 ]  = 'f';
	image_data[ 1120 + 8 ]  = 'a';
	image_data[ 1120 + 10 ] = 't';
	image_data[ 1120 + 12 ] = '.';
	image_data[ 1120 + 14 ] = 't';
	image_data[ 1120 + 16 ] = 'x';
	image_data[ 1120 + 18 ] = 't';

	/* Cluster 3 (offset 1536): "ExFAT"
	 */
	if( memory_copy(
	     &( image_data[ 1536 ] ),
	     "ExFAT",
	     5 ) == NULL )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the digest_hash_copy_to_string function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_digest_hash_copy_to_string(
     void )
{
	uint8_t digest_hash[ 16 ] = {
		0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
		0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10 };
	char string[ 33 ];

	libcerror_error_t *error = NULL;
	int compare_result       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          33,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compare_result = narrow_string_compare(
	                  string,
	                  "0123456789abcdeffedcba9876543210",
	                  32 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test error cases
	 */
	result = digest_hash_copy_to_string(
	          NULL,
	          16,
	          string,
	          33,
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

	result = digest_hash_copy_to_string(
	          digest_hash,
	          (size_t) SSIZE_MAX + 1,
	          string,
	          33,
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

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          NULL,
	          33,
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

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          (size_t) SSIZE_MAX + 1,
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

	result = digest_hash_copy_to_string(
	          digest_hash,
	          16,
	          string,
	          32,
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

/* Tests the info_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+99" ),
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
	 (uint64_t) 99 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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
	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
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

	result = info_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x45" ),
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          0,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	info_handle = NULL;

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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		if( fsfat_test_memset_attempts_before_fail != -1 )
		{
			fsfat_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_free(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	/* Test freeing with bodyfile stream and fclose hook failure
	 */
#if defined( FSFAT_TEST_FUNCTION_HOOKS )
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fsfat_test_fclose_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	if( fsfat_test_fclose_attempts_before_fail != -1 )
	{
		fsfat_test_fclose_attempts_before_fail = -1;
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
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );
#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );

	return( 0 );
}

/* Tests helper printing and setter functions on info_handle
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_helpers(
     void )
{
	system_character_t control_string[ 5 ] = { 'a', 0x01, 0x7f, 'b', 0 };
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t invalid_utf8[ 3 ]   = { 'a', (system_character_t) 0xff, 0 };
#endif
	FILE *notify_stream                    = NULL;
	info_handle_t *info_handle             = NULL;
	libcerror_error_t *error               = NULL;
	int result                             = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int test_number                        = 0;
#endif

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* Test info_handle_file_attribute_flags_fprint
	 */
	info_handle_file_attribute_flags_fprint(
	 LIBFSFAT_FILE_ATTRIBUTE_FLAG_READ_ONLY
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_HIDDEN
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_SYSTEM
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_DIRECTORY
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_ARCHIVE
	 | LIBFSFAT_FILE_ATTRIBUTE_FLAG_DEVICE,
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	/* Test signal_abort
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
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

	/* Test set_volume_offset
	 */
	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "0" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_volume_offset(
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

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "bad" ),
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

	/* Test set_bodyfile error cases
	 */
	result = info_handle_set_bodyfile(
	          NULL,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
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

	result = info_handle_set_bodyfile(
	          info_handle,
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

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "/nonexistent_dir_fsfat_test/body.txt" ),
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

	/* Test info_handle_fat_timestamp_value_fprint
	 */
	result = info_handle_fat_timestamp_value_fprint(
	          NULL,
	          "Test",
	          0,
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

	result = info_handle_fat_timestamp_value_fprint(
	          info_handle,
	          "Test",
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_fat_timestamp_value_fprint(
	          info_handle,
	          "Test",
	          123456789000ULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->file_system_format = LIBFSFAT_FILE_SYSTEM_FORMAT_EXFAT;

	result = info_handle_fat_timestamp_value_fprint(
	          info_handle,
	          "Test",
	          123456789000ULL,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->file_system_format = 0;

	/* Test info_handle_name_value_fprint
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          4,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          NULL,
	          control_string,
	          4,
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

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          4,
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

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          (size_t) ( ( SSIZE_MAX - 1 ) / ( sizeof( system_character_t ) * 4 ) ) + 1,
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

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_name_value_fprint(
	          info_handle,
	          invalid_utf8,
	          2,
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
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( HAVE_FSFAT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 1;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_name_value_fprint(
		          info_handle,
		          control_string,
		          4,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_fat_timestamp_value_fprint(
		          info_handle,
		          "Test",
		          123456789000ULL,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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

	/* Test set_bodyfile regular and already-set cases
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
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

	result = info_handle_name_value_fprint(
	          info_handle,
	          control_string,
	          4,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test close_input without open input and with NULL
	 */
	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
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
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "fsfat_test_tools_info_handle.log" );
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "fsfat_test_tools_info_handle.log" );
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );

	return( 0 );
}

/* Tests info_handle with synthetic FAT-12, FAT-16, FAT-32 and exFAT volumes
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_volumes(
     void )
{
	uint8_t image_data[ 4096 ];
	char md5_string[ 33 ];

	FILE *notify_stream               = NULL;
	info_handle_t *info_handle        = NULL;
	libcerror_error_t *error          = NULL;
	libfsfat_file_entry_t *file_entry = NULL;
	libfsfat_file_entry_t *root_entry = NULL;
	int result                        = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY )
	int test_number                   = 0;
#endif

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* Test NULL handle error cases on main fprint/open functions
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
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

	result = info_handle_file_entry_calculate_md5(
	          NULL,
	          NULL,
	          md5_string,
	          33,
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

	result = info_handle_file_entry_value_with_name_fprint(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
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

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          1,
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

	result = info_handle_file_entry_fprint_by_identifier(
	          NULL,
	          0,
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

	result = info_handle_file_entry_fprint_by_path(
	          NULL,
	          _SYSTEM_STRING( "\\HELLO.TXT" ),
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

	result = info_handle_file_system_hierarchy_fprint(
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

	result = info_handle_volume_fprint(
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

	/* Build and test FAT-12 volume (standard notify output + by path + by identifier + MD5)
	 */
	result = fsfat_test_tools_info_handle_build_fat12_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_tools_info_handle_write_image_file(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	/* Test error cases when input_volume is not opened
	 */
	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          1056,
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

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\HELLO.TXT" ),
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

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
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

	result = info_handle_volume_fprint(
	          info_handle,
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

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          NULL,
	          md5_string,
	          33,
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

	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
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

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          1,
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
	/* Test info_handle_open_input with malloc failing
	 */
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;

			if( info_handle->input_volume != NULL )
			{
				info_handle_close_input(
				 info_handle,
				 NULL );

				libfsfat_volume_free(
				 &( info_handle->input_volume ),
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

	/* Test open_input with nonexistent file
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_info_handle.raw" ),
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

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          1056,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint_by_identifier(
	          info_handle,
	          999999,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\HELLO.TXT" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_fprint_by_path(
	          info_handle,
	          _SYSTEM_STRING( "\\NOSUCH.TXT" ),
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

	/* Test hierarchy_fprint_file_entry error cases
	 */
	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          NULL,
	          1,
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

	result = info_handle_file_system_hierarchy_fprint_file_entry(
	          info_handle,
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          (size_t) SSIZE_MAX,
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

	/* Test info_handle_file_entry_calculate_md5 directly
	 */
	result = libfsfat_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          1056,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test info_handle_file_entry_value_with_name_fprint with both path and name
	 */
	result = info_handle_file_entry_value_with_name_fprint(
	          info_handle,
	          file_entry,
	          _SYSTEM_STRING( "\\" ),
	          1,
	          _SYSTEM_STRING( "HELLO.TXT" ),
	          9,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_input when already opened later after queries
	 */
	result = libfsfat_volume_get_root_directory(
	          info_handle->input_volume,
	          &root_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test calculate_md5 on root directory (missing data stream -> seek fails)
	 */
	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          root_entry,
	          md5_string,
	          33,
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
	/* Test malloc failures across fprint and MD5 functions in notify mode
	 */
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_calculate_md5(
		          info_handle,
		          file_entry,
		          md5_string,
		          33,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "\\" ),
		          1,
		          _SYSTEM_STRING( "HELLO.TXT" ),
		          9,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint_file_entry(
		          info_handle,
		          root_entry,
		          _SYSTEM_STRING( "\\" ),
		          1,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_identifier(
		          info_handle,
		          1056,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			if( result == -1 )
			{
				FSFAT_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
	}
	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_fprint_by_path(
		          info_handle,
		          _SYSTEM_STRING( "\\HELLO.TXT" ),
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 6;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint(
		          info_handle,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          33,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          md5_string,
	          4,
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

	/* Test bodyfile output with MD5 enabled
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FSFAT_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          _SYSTEM_STRING( "\\" ),
		          1,
		          _SYSTEM_STRING( "HELLO.TXT" ),
		          9,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_system_hierarchy_fprint_file_entry(
		          info_handle,
		          root_entry,
		          _SYSTEM_STRING( "\\" ),
		          1,
		          &error );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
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

	result = libfsfat_file_entry_free(
	          &root_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	/* Test bodyfile output with MD5 disabled
	 */
	info_handle->calculate_md5 = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal_abort with open volume
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_input when input_volume is still set
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test FAT-16 volume_fprint
	 */
	result = fsfat_test_tools_info_handle_build_fat16_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_tools_info_handle_write_image_file(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test FAT-32 volume_fprint
	 */
	result = fsfat_test_tools_info_handle_build_fat32_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_tools_info_handle_write_image_file(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exFAT volume_fprint and bodyfile hierarchy
	 */
	result = fsfat_test_tools_info_handle_build_exfat_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_tools_info_handle_write_image_file(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_body.txt" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "fsfat_test_tools_info_handle.raw" );
	remove(
	 "fsfat_test_tools_info_handle.log" );
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );

	return( 1 );

on_error:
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	remove(
	 "fsfat_test_tools_info_handle.raw" );
	remove(
	 "fsfat_test_tools_info_handle.log" );
	remove(
	 "fsfat_test_tools_info_handle_body.txt" );

	return( 0 );
}

/* Builds one of the test images and writes it to a file
 * Image type 0 is FAT-12, 1 is FAT-16, 2 is FAT-32 and 3 is exFAT
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_write_image_type(
            const system_character_t *filename,
            int image_type,
            uint8_t *image_data,
            size_t image_data_size )
{
	int result = 0;

	switch( image_type )
	{
		case 0:
			result = fsfat_test_tools_info_handle_build_fat12_image(
			          image_data,
			          image_data_size );
			break;

		case 1:
			result = fsfat_test_tools_info_handle_build_fat16_image(
			          image_data,
			          image_data_size );
			break;

		case 2:
			result = fsfat_test_tools_info_handle_build_fat32_image(
			          image_data,
			          image_data_size );
			break;

		default:
			result = fsfat_test_tools_info_handle_build_exfat_image(
			          image_data,
			          image_data_size );
			break;
	}
	if( result != 1 )
	{
		return( -1 );
	}
	return( fsfat_test_tools_info_handle_write_image_file(
	         filename,
	         image_data,
	         image_data_size ) );
}

/* Tests the info_handle_volume_fprint function on the different file system formats,
 * the open function with an invalid volume offset and errors of the print functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_formats_and_errors(
     void )
{
	uint8_t image_data[ 4096 ];
	char file_system_string[ 2048 ];

	const char *expected_file_system_strings[ 4 ] = {
		"File system\t\t: FAT-12",
		"File system\t\t: FAT-16",
		"File system\t\t: FAT-32",
		"File system\t\t: exFAT" };

	FILE *notify_stream                           = NULL;
	info_handle_t *info_handle                    = NULL;
	libcerror_error_t *error                      = NULL;
	libfsfat_file_entry_t *file_entry             = NULL;
	size_t read_size                              = 0;
	int image_type                                = 0;
	int result                                    = 0;

	for( image_type = 0;
	     image_type < 4;
	     image_type++ )
	{
		result = fsfat_test_tools_info_handle_write_image_type(
		          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
		          image_type,
		          image_data,
		          4096 );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		notify_stream = file_stream_open(
		                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.log" ),
		                 FILE_STREAM_OPEN_WRITE );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "notify_stream",
		 notify_stream );

		info_handle->notify_stream = notify_stream;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = file_stream_close(
		          notify_stream );

		notify_stream = NULL;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		notify_stream = file_stream_open(
		                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.log" ),
		                 FILE_STREAM_OPEN_READ );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "notify_stream",
		 notify_stream );

		read_size = file_stream_read(
		             notify_stream,
		             file_system_string,
		             2047 );

		file_system_string[ read_size ] = 0;

		result = file_stream_close(
		          notify_stream );

		notify_stream = NULL;

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSFAT_TEST_ASSERT_IS_NOT_NULL(
		 "file_system_string",
		 narrow_string_search_string(
		  file_system_string,
		  expected_file_system_strings[ image_type ],
		  read_size ) );

		result = info_handle_free(
		          &info_handle,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test open with a negative volume offset
	 */
	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->volume_offset = -1;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the bodyfile of an exFAT volume
	 */
	result = fsfat_test_tools_info_handle_write_image_type(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
	          3,
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.body" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test printing a name that is not valid UTF-8
	 */
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_name_value_fprint(
	          info_handle,
	          "\xff",
	          1,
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
#endif
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.body" ),
	                 FILE_STREAM_OPEN_READ );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	read_size = file_stream_read(
	             notify_stream,
	             file_system_string,
	             2047 );

	file_system_string[ read_size ] = 0;

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_system_string",
	 narrow_string_search_string(
	  file_system_string,
	  "exfat.txt",
	  read_size ) );

	/* Test calculating the MD5 of a file of which the size exceeds its cluster chain
	 */
	result = fsfat_test_tools_info_handle_build_fat12_image(
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1056 + 28 ] ),
	 5000 );

	result = fsfat_test_tools_info_handle_write_image_file(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_formats.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          1056,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_file_entry_calculate_md5(
	          info_handle,
	          file_entry,
	          file_system_string,
	          33,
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

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "fsfat_test_tools_info_handle_formats.body" );
	remove(
	 "fsfat_test_tools_info_handle_formats.log" );
	remove(
	 "fsfat_test_tools_info_handle_formats.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "fsfat_test_tools_info_handle_formats.body" );
	remove(
	 "fsfat_test_tools_info_handle_formats.log" );
	remove(
	 "fsfat_test_tools_info_handle_formats.raw" );

	return( 0 );
}

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

/* Runs one of the info handle operations
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_info_handle_run_operation(
            int operation,
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	int result = 0;

	switch( operation )
	{
		case 0:
			result = info_handle_volume_fprint(
			          info_handle,
			          error );
			break;

		case 1:
			result = info_handle_file_system_hierarchy_fprint(
			          info_handle,
			          error );
			break;

		case 2:
			result = info_handle_file_entry_fprint_by_identifier(
			          info_handle,
			          1056,
			          error );
			break;

		case 3:
			result = info_handle_file_entry_fprint_by_path(
			          info_handle,
			          _SYSTEM_STRING( "\\HELLO.TXT" ),
			          error );
			break;

		default:
			result = info_handle_close_input(
			          info_handle,
			          error );

			result = ( result == 0 ) ? 1 : -1;

			break;
	}
	return( result );
}

/* Tests the info_handle functions with failing locks
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_failures(
     void )
{
	uint8_t image_data[ 4096 ];

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int *attempts_before_fail  = NULL;
	int function_index         = 0;
	int operation              = 0;
	int result                 = 0;
	int test_number            = 0;

	result = fsfat_test_tools_info_handle_write_image_type(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_failures.raw" ),
	          0,
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_failures.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* Function index: 0 read lock, 1 write lock and 2 destroy of a lock
	 */
	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		switch( function_index )
		{
			case 0:
				attempts_before_fail = &fsfat_test_pthread_rwlock_rdlock_attempts_before_fail;
				break;

			case 1:
				attempts_before_fail = &fsfat_test_pthread_rwlock_wrlock_attempts_before_fail;
				break;

			default:
				attempts_before_fail = &fsfat_test_pthread_rwlock_destroy_attempts_before_fail;
				break;
		}
		for( operation = 0;
		     operation < 5;
		     operation++ )
		{
			/* A failing destroy of a lock while closing is tested
			 * by fsfat_test_tools_info_handle_print_errors
			 */
			if( ( function_index == 2 )
			 && ( operation == 4 ) )
			{
				continue;
			}
			for( test_number = 0;
			     test_number < 128;
			     test_number++ )
			{
				result = info_handle_initialize(
				          &info_handle,
				          0,
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				info_handle->notify_stream = notify_stream;

				result = info_handle_open_input(
				          info_handle,
				          _SYSTEM_STRING( "fsfat_test_tools_info_handle_failures.raw" ),
				          &error );

				FSFAT_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*attempts_before_fail = test_number;

				result = fsfat_test_tools_info_handle_run_operation(
				          operation,
				          info_handle,
				          &error );

				if( *attempts_before_fail != -1 )
				{
					*attempts_before_fail = -1;

					FSFAT_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					test_number = 128;
				}
				else if( ( result == 0 )
				      && ( ( operation == 2 )
				       || ( operation == 3 ) ) )
				{
					/* A file entry that cannot be read is reported and is not an error
					 */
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

					FSFAT_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				result = info_handle_free(
				          &info_handle,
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
			 128 );
		}
	}
	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "fsfat_test_tools_info_handle_failures.log" );
	remove(
	 "fsfat_test_tools_info_handle_failures.raw" );

	return( 1 );

on_error:
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail  = -1;
	fsfat_test_pthread_rwlock_wrlock_attempts_before_fail  = -1;
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "fsfat_test_tools_info_handle_failures.log" );
	remove(
	 "fsfat_test_tools_info_handle_failures.raw" );

	return( 0 );
}

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

/* Tests error paths of the info_handle functions that require an opened volume
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_info_handle_print_errors(
     void )
{
	uint8_t image_data[ 4096 ];

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 )
	char md5_string[ 33 ];
#endif

	FILE *notify_stream                         = NULL;
	info_handle_t *info_handle                  = NULL;
	libcerror_error_t *error                    = NULL;
	libfsfat_file_entry_t *file_entry           = NULL;
	int result                                  = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER ) || defined( FSFAT_TEST_FUNCTION_HOOKS ) || defined( HAVE_FSFAT_TEST_MEMORY ) || defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	int test_number                             = 0;
#endif

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )
	libfsfat_internal_volume_t *internal_volume = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
#endif

	result = fsfat_test_tools_info_handle_write_image_type(
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_errors.raw" ),
	          0,
	          image_data,
	          4096 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 _SYSTEM_STRING( "fsfat_test_tools_info_handle_errors.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_errors.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT )

	/* Test signal abort with a volume without an IO handle
	 */
	internal_volume            = (libfsfat_internal_volume_t *) info_handle->input_volume;
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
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

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) */

	/* Test printing a bodyfile entry with a path and a name that are not valid UTF-8
	 */
	result = info_handle_set_bodyfile(
	          info_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_info_handle_errors.body" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsfat_volume_get_file_entry_by_identifier(
	          info_handle->input_volume,
	          1056,
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		result = info_handle_file_entry_value_with_name_fprint(
		          info_handle,
		          file_entry,
		          ( test_number == 0 ) ? "\xff" : "\\",
		          1,
		          "\xff",
		          1,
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
	}
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 )

	/* Test calculating the MD5 with the update and finalize of the digest failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fsfat_test_evp_digest_attempts_before_fail = test_number;

		result = info_handle_file_entry_calculate_md5(
		          info_handle,
		          file_entry,
		          md5_string,
		          33,
		          &error );

		if( fsfat_test_evp_digest_attempts_before_fail != -1 )
		{
			fsfat_test_evp_digest_attempts_before_fail = -1;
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
	/* Test printing the file system hierarchy with the calculation of the MD5 failing
	 */
	fsfat_test_evp_digest_attempts_before_fail = 0;

	result = info_handle_file_system_hierarchy_fprint(
	          info_handle,
	          &error );

	if( fsfat_test_evp_digest_attempts_before_fail != -1 )
	{
		fsfat_test_evp_digest_attempts_before_fail = -1;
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
#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 ) */

	result = libfsfat_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_FSFAT_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test printing a timestamp with the allocation and the clear of the POSIX time failing,
	 * where an optimized build can replace both by a single function
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		if( test_number == 0 )
		{
			fsfat_test_malloc_attempts_before_fail = 0;
		}
		else
		{
			fsfat_test_memset_attempts_before_fail = 0;
		}
		result = info_handle_fat_timestamp_value_fprint(
		          info_handle,
		          "Timestamp",
		          1,
		          &error );

		if( ( fsfat_test_malloc_attempts_before_fail != -1 )
		 || ( fsfat_test_memset_attempts_before_fail != -1 ) )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
			fsfat_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test free with each of the destroys of a lock failing
	 */
	for( test_number = 0;
	     test_number < 16;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "fsfat_test_tools_info_handle_errors.raw" ),
		          &error );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fsfat_test_pthread_rwlock_destroy_attempts_before_fail = test_number;

		result = info_handle_free(
		          &info_handle,
		          &error );

		if( fsfat_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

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

		if( info_handle != NULL )
		{
			result = info_handle_free(
			          &info_handle,
			          &error );

			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	FSFAT_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 16 );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	remove(
	 "fsfat_test_tools_info_handle_errors.body" );
	remove(
	 "fsfat_test_tools_info_handle_errors.log" );
	remove(
	 "fsfat_test_tools_info_handle_errors.raw" );

	return( 1 );

on_error:
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;
#endif
#if defined( FSFAT_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 )
	fsfat_test_evp_digest_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		libfsfat_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "fsfat_test_tools_info_handle_errors.body" );
	remove(
	 "fsfat_test_tools_info_handle_errors.log" );
	remove(
	 "fsfat_test_tools_info_handle_errors.raw" );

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
	 "digest_hash_copy_to_string",
	 fsfat_test_tools_digest_hash_copy_to_string );

	FSFAT_TEST_RUN(
	 "info_handle_system_string_copy_from_64_bit_in_decimal",
	 fsfat_test_tools_info_handle_system_string_copy_from_64_bit_in_decimal );

	FSFAT_TEST_RUN(
	 "info_handle_initialize",
	 fsfat_test_tools_info_handle_initialize );

	FSFAT_TEST_RUN(
	 "info_handle_free",
	 fsfat_test_tools_info_handle_free );

	FSFAT_TEST_RUN(
	 "info_handle_helpers",
	 fsfat_test_tools_info_handle_helpers );

	FSFAT_TEST_RUN(
	 "info_handle_formats_and_errors",
	 fsfat_test_tools_info_handle_formats_and_errors );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	FSFAT_TEST_RUN(
	 "info_handle_failures",
	 fsfat_test_tools_info_handle_failures );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	FSFAT_TEST_RUN(
	 "info_handle_print_errors",
	 fsfat_test_tools_info_handle_print_errors );

	FSFAT_TEST_RUN(
	 "info_handle_volumes",
	 fsfat_test_tools_info_handle_volumes );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
