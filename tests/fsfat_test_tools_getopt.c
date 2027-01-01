/*
 * Tools getopt functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_macros.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/fsfattools_getopt.h"

/* The test options used by the tests
 */
static const fsfattools_option_t fsfat_test_tools_getopt_options[] =
{
	{ 'B', "bodyfile", "output file system information as a bodyfile" },
	{ 'd', NULL, "calculate a MD5 hash of a file entry" },
	{ 'E', "inode_number", "show information about a specific file entry identifier" },
	{ 'F', "path", "show information about a specific file entry path" },
	{ 'h', NULL, "shows this help" },
	{ 'o', "offset", "specify the volume offset in bytes" },
	{ 'v', NULL, NULL },
	{ 0, "source", "the source volume" }
};

/* Tests the fsfattools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 32 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          32 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	FSFAT_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 10 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "B:dE:F:ho:" ),
	                  10 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          0,
	          options_string,
	          32 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = fsfattools_getopt_get_options_string(
	          NULL,
	          8,
	          options_string,
	          32 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          NULL,
	          32 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          2 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          3 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test with an options string that has no room for the argument separator of the first option
	 */
	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test with an options string that has no room for the end of string character
	 */
	result = fsfattools_getopt_get_options_string(
	          fsfat_test_tools_getopt_options,
	          8,
	          options_string,
	          10 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsfattools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsfattools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsfattools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	fsfattools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	fsfattools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	fsfattools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	fsfattools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsfattools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSFAT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test wrapping a text with indentation and embedded newline
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsfattools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox\njumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	FSFAT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	remove(
	 "fsfat_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "fsfat_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the fsfattools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	fsfattools_getopt_usage_fprint(
	 NULL,
	 "fsfattest",
	 "Test description",
	 fsfat_test_tools_getopt_options,
	 8 );

	fsfattools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 fsfat_test_tools_getopt_options,
	 8 );

	fsfattools_getopt_usage_fprint(
	 stdout,
	 "fsfattest",
	 "Test description",
	 NULL,
	 8 );

	/* Test printing usage with description and options
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsfattools_getopt_usage_fprint(
	 file_stream,
	 "fsfattest",
	 "Use fsfattest to test getopt usage output.",
	 fsfat_test_tools_getopt_options,
	 8 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	FSFAT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage: fsfattest",
	                 read_count );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test printing usage without description
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "fsfat_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fsfattools_getopt_usage_fprint(
	 file_stream,
	 "fsfattest_very_long_program_name_for_line_wrapping_tests_in_usage_output",
	 NULL,
	 fsfat_test_tools_getopt_options,
	 8 );

	result = file_stream_close(
	          file_stream );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	remove(
	 "fsfat_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "fsfat_test_tools_getopt.log" );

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
	 "fsfattools_getopt_get_options_string",
	 fsfat_test_tools_getopt_get_options_string );

	FSFAT_TEST_RUN(
	 "fsfattools_getopt_wrapped_fprint",
	 fsfat_test_tools_getopt_wrapped_fprint );

	FSFAT_TEST_RUN(
	 "fsfattools_getopt_usage_fprint",
	 fsfat_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
