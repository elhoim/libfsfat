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

#include "fsfat_test_functions.h"
#include "fsfat_test_libbfio.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libclocale.h"
#include "fsfat_test_libuna.h"
#include "fsfat_test_unused.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsfat_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsfat_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Copies a string of a decimal value to a 64-bit value
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_system_string_copy_from_64_bit_in_decimal(
     const system_character_t *string,
     size_t string_size,
     uint64_t *value_64bit,
     libcerror_error_t **error )
{
	static char *function              = "fsfat_test_system_string_copy_from_64_bit_in_decimal";
	size_t string_index                = 0;
	system_character_t character_value = 0;
	uint8_t maximum_string_index       = 20;
	int8_t sign                        = 1;

	if( string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid string.",
		 function );

		return( -1 );
	}
	if( string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	if( value_64bit == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid value 64-bit.",
		 function );

		return( -1 );
	}
	*value_64bit = 0;

	if( string[ string_index ] == (system_character_t) '-' )
	{
		string_index++;
		maximum_string_index++;

		sign = -1;
	}
	else if( string[ string_index ] == (system_character_t) '+' )
	{
		string_index++;
		maximum_string_index++;
	}
	while( string_index < string_size )
	{
		if( string[ string_index ] == 0 )
		{
			break;
		}
		if( string_index > (size_t) maximum_string_index )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
			 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_LARGE,
			 "%s: string too large.",
			 function );

			return( -1 );
		}
		*value_64bit *= 10;

		if( ( string[ string_index ] >= (system_character_t) '0' )
		 && ( string[ string_index ] <= (system_character_t) '9' ) )
		{
			character_value = (system_character_t) ( string[ string_index ] - (system_character_t) '0' );
		}
		else
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE,
			 "%s: unsupported character value: %" PRIc_SYSTEM " at index: %d.",
			 function,
			 string[ string_index ],
			 string_index );

			return( -1 );
		}
		*value_64bit += character_value;

		string_index++;
	}
	if( sign == -1 )
	{
		*value_64bit *= (uint64_t) -1;
	}
	return( 1 );
}

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "fsfat_test_open_file_io_handle";

	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Opens the failing IO handle
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_failing_io_handle_open(
            intptr_t *io_handle,
            int access_flags FSFAT_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( access_flags )
	FSFAT_TEST_UNREFERENCED_PARAMETER( error )

	( (fsfat_test_failing_io_handle_t *) io_handle )->is_open = 1;

	return( 1 );
}

/* Closes the failing IO handle
 * Returns 0 if successful or -1 on error
 */
static int fsfat_test_failing_io_handle_close(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	static char *function = "fsfat_test_failing_io_handle_close";

	if( ( (fsfat_test_failing_io_handle_t *) io_handle )->fail_close != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		return( -1 );
	}
	( (fsfat_test_failing_io_handle_t *) io_handle )->is_open = 0;

	return( 0 );
}

/* Reads data from the failing IO handle
 * Returns the number of bytes read or -1 on error
 */
static ssize_t fsfat_test_failing_io_handle_read(
                intptr_t *io_handle,
                uint8_t *buffer,
                size_t size,
                libcerror_error_t **error )
{
	fsfat_test_failing_io_handle_t *failing_io_handle = NULL;
	static char *function                             = "fsfat_test_failing_io_handle_read";

	failing_io_handle = (fsfat_test_failing_io_handle_t *) io_handle;

	if( failing_io_handle->reads_before_fail == 0 )
	{
		failing_io_handle->reads_before_fail = -1;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "%s: unable to read data.",
		 function );

		return( -1 );
	}
	else if( failing_io_handle->reads_before_fail > 0 )
	{
		failing_io_handle->reads_before_fail--;
	}
	if( ( failing_io_handle->offset < 0 )
	 || ( (size64_t) failing_io_handle->offset >= (size64_t) failing_io_handle->data_size ) )
	{
		return( 0 );
	}
	if( size > ( failing_io_handle->data_size - (size_t) failing_io_handle->offset ) )
	{
		size = failing_io_handle->data_size - (size_t) failing_io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( failing_io_handle->data[ failing_io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	failing_io_handle->offset += (off64_t) size;

	return( (ssize_t) size );
}

/* Seeks an offset in the failing IO handle
 * Returns the offset if successful or -1 on error
 */
static off64_t fsfat_test_failing_io_handle_seek_offset(
                intptr_t *io_handle,
                off64_t offset,
                int whence,
                libcerror_error_t **error FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	fsfat_test_failing_io_handle_t *failing_io_handle = NULL;

	FSFAT_TEST_UNREFERENCED_PARAMETER( error )

	failing_io_handle = (fsfat_test_failing_io_handle_t *) io_handle;

	if( whence == SEEK_CUR )
	{
		offset += failing_io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) failing_io_handle->data_size;
	}
	failing_io_handle->offset = offset;

	return( offset );
}

/* Determines if the failing IO handle exists
 * Returns 1 if the IO handle exists
 */
static int fsfat_test_failing_io_handle_exists(
            intptr_t *io_handle FSFAT_TEST_ATTRIBUTE_UNUSED,
            libcerror_error_t **error FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( io_handle )
	FSFAT_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* Determines if the failing IO handle is open
 * Returns 1 if open or 0 if not
 */
static int fsfat_test_failing_io_handle_is_open(
            intptr_t *io_handle,
            libcerror_error_t **error )
{
	static char *function = "fsfat_test_failing_io_handle_is_open";

	if( ( (fsfat_test_failing_io_handle_t *) io_handle )->fail_is_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "%s: unable to determine if handle is open.",
		 function );

		return( -1 );
	}
	return( ( (fsfat_test_failing_io_handle_t *) io_handle )->is_open );
}

/* Retrieves the size of the failing IO handle
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_failing_io_handle_get_size(
            intptr_t *io_handle,
            size64_t *size,
            libcerror_error_t **error )
{
	static char *function = "fsfat_test_failing_io_handle_get_size";

	if( ( (fsfat_test_failing_io_handle_t *) io_handle )->fail_get_size != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "%s: unable to retrieve size.",
		 function );

		return( -1 );
	}
	*size = (size64_t) ( (fsfat_test_failing_io_handle_t *) io_handle )->data_size;

	return( 1 );
}

/* Creates and opens a file IO handle for test data of which the reads can be made to fail
 * The IO handle is managed by the caller
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_open_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     fsfat_test_failing_io_handle_t *io_handle,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "fsfat_test_open_failing_file_io_handle";

	io_handle->data              = data;
	io_handle->data_size         = data_size;
	io_handle->offset            = 0;
	io_handle->is_open           = 0;
	io_handle->reads_before_fail = -1;
	io_handle->fail_is_open      = 0;
	io_handle->fail_close        = 0;
	io_handle->fail_get_size     = 0;

	if( libbfio_handle_initialize(
	     file_io_handle,
	     (intptr_t *) io_handle,
	     NULL,
	     NULL,
	     &fsfat_test_failing_io_handle_open,
	     &fsfat_test_failing_io_handle_close,
	     &fsfat_test_failing_io_handle_read,
	     NULL,
	     &fsfat_test_failing_io_handle_seek_offset,
	     &fsfat_test_failing_io_handle_exists,
	     &fsfat_test_failing_io_handle_is_open,
	     &fsfat_test_failing_io_handle_get_size,
	     LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		libbfio_handle_free(
		 file_io_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int fsfat_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "fsfat_test_close_file_io_handle";
	int result            = 0;

	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Writes data to a file
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_write_file(
     const system_character_t *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               L"wb" );
#else
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );
#endif
	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != data_size )
	{
		return( -1 );
	}
	return( 1 );
}

/* Builds a minimal synthetic FAT-12 volume image and writes it to a file
 * The root directory contains HELLO.TXT (5 bytes) and the empty sub directory SUB
 * Returns 1 if successful or -1 on error
 */
int fsfat_test_write_fat12_image(
     const system_character_t *filename )
{
	uint8_t image_data[ 4096 ];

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
	image_data[ 516 ] = 0xff;
	image_data[ 517 ] = 0xff;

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

	/* Creation date and time: 1980-01-01 00:00:04, access date: 1980-01-02,
	 * modification date and time: 1980-01-01 00:00:02
	 */
	image_data[ 1056 + 14 ] = 0x02;
	image_data[ 1056 + 16 ] = 0x21;
	image_data[ 1056 + 18 ] = 0x22;
	image_data[ 1056 + 22 ] = 0x01;
	image_data[ 1056 + 24 ] = 0x21;

	if( memory_copy(
	     &( image_data[ 1088 ] ),
	     "SUB        ",
	     11 ) == NULL )
	{
		return( -1 );
	}
	image_data[ 1088 + 11 ] = 0x10;
	image_data[ 1088 + 26 ] = 3;

	if( memory_copy(
	     &( image_data[ 1536 ] ),
	     "Hello",
	     5 ) == NULL )
	{
		return( -1 );
	}
	return( fsfat_test_write_file(
	         filename,
	         image_data,
	         4096 ) );
}

/* Determines if the first 8191 bytes of a text file contain a string
 * An expected string of NULL matches any file
 * Returns 1 if the file contains the string, 0 if not or -1 on error
 */
int fsfat_test_file_contains_string(
     const char *filename,
     const char *expected_string )
{
	char file_data[ 8192 ];

	FILE *file_stream = NULL;
	size_t read_size  = 0;

	if( expected_string == NULL )
	{
		return( 1 );
	}
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	read_size = file_stream_read(
	             file_stream,
	             file_data,
	             8191 );

	file_data[ read_size ] = 0;

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( narrow_string_search_string(
	     file_data,
	     expected_string,
	     read_size ) == NULL )
	{
		return( 0 );
	}
	return( 1 );
}

