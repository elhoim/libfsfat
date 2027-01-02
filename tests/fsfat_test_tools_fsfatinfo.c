/*
 * Tools fsfatinfo test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_functions.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/fsfattools_getopt.h"
#include "../fsfattools/fsfattools_libclocale.h"
#include "../fsfattools/fsfattools_output.h"
#include "../fsfattools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) && !defined( __MINGW32__ )
#include "../libfsfat/libfsfat_volume.h"
#endif

/* The calls of fsfatinfo that can be made to fail
 */
enum FSFAT_TEST_TOOLS_FSFATINFO_CALLS
{
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_NONE,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_LOCALE_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_OUTPUT_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_VOLUME_FPRINT,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_HIERARCHY_FPRINT,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_CLOSE_INPUT,
	FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_FREE
};

static int fsfat_test_tools_fsfatinfo_fail_call = FSFAT_TEST_TOOLS_FSFATINFO_CALL_NONE;

/* Determines if a call should fail and sets the error if so
 * Returns 1 if the call should fail or 0 if not
 */
static int fsfat_test_tools_fsfatinfo_fail(
            int call,
            libcerror_error_t **error )
{
	static char *function = "fsfat_test_tools_fsfatinfo_fail";

	if( fsfat_test_tools_fsfatinfo_fail_call != call )
	{
		return( 0 );
	}
	fsfat_test_tools_fsfatinfo_fail_call = FSFAT_TEST_TOOLS_FSFATINFO_CALL_NONE;

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_GENERIC,
	 "%s: requested failure.",
	 function );

	return( 1 );
}

static int fsfat_test_tools_fsfatinfo_locale_initialize(
            const char *domain_name,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_LOCALE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( libclocale_initialize(
	         domain_name,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_output_initialize(
            int stdio_mode,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_OUTPUT_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( fsfattools_output_initialize(
	         stdio_mode,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_info_handle_initialize(
            info_handle_t **info_handle,
            uint8_t calculate_md5,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_initialize(
	         info_handle,
	         calculate_md5,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_volume_fprint(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_VOLUME_FPRINT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_volume_fprint(
	         info_handle,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_hierarchy_fprint(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_HIERARCHY_FPRINT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_file_system_hierarchy_fprint(
	         info_handle,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_close_input(
            info_handle_t *info_handle,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_CLOSE_INPUT,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_close_input(
	         info_handle,
	         error ) );
}

static int fsfat_test_tools_fsfatinfo_info_handle_free(
            info_handle_t **info_handle,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatinfo_fail(
	     FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_FREE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( info_handle_free(
	         info_handle,
	         error ) );
}

/* Include the tool with its main function renamed and with calls that can be made to fail
 */
#define libclocale_initialize				fsfat_test_tools_fsfatinfo_locale_initialize
#define fsfattools_output_initialize			fsfat_test_tools_fsfatinfo_output_initialize
#define info_handle_initialize				fsfat_test_tools_fsfatinfo_info_handle_initialize
#define info_handle_volume_fprint			fsfat_test_tools_fsfatinfo_volume_fprint
#define info_handle_file_system_hierarchy_fprint	fsfat_test_tools_fsfatinfo_hierarchy_fprint
#define info_handle_close_input				fsfat_test_tools_fsfatinfo_close_input
#define info_handle_free				fsfat_test_tools_fsfatinfo_info_handle_free

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define wmain						fsfatinfo_test_main
#else
#define main						fsfatinfo_test_main
#endif

#include "../fsfattools/fsfatinfo.c"

#undef libclocale_initialize
#undef fsfattools_output_initialize
#undef info_handle_initialize
#undef info_handle_volume_fprint
#undef info_handle_file_system_hierarchy_fprint
#undef info_handle_close_input
#undef info_handle_free

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#undef wmain
#else
#undef main
#endif

/* Runs the main function of fsfatinfo with stdout and stderr redirected to files
 * Returns the exit status of the main function or -1 on error
 */
static int fsfat_test_tools_fsfatinfo_run_main(
            int argc,
            system_character_t * const argv[] )
{
	int result = 0;

	if( freopen(
	     "fsfat_test_tools_fsfatinfo.out",
	     "w",
	     stdout ) == NULL )
	{
		return( -1 );
	}
	if( freopen(
	     "fsfat_test_tools_fsfatinfo.err",
	     "w",
	     stderr ) == NULL )
	{
		return( -1 );
	}
	/* Restart the option parsing
	 */
	optind = 1;

	result = fsfatinfo_test_main(
	          argc,
	          argv );

	fflush(
	 stdout );
	fflush(
	 stderr );

	return( result );
}

/* Tests the main function of fsfatinfo
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_fsfatinfo_main(
     void )
{
	/* The arguments, the call that fails, the expected exit status and strings in stdout and stderr
	 */
	struct
	{
		system_character_t *arguments[ 6 ];
		int number_of_arguments;
		int fail_call;
		int exit_status;
		const char *output;
		const char *error_output;
	}
	test_cases[ ] = {
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-h" ) },
		  2, 0, EXIT_SUCCESS, "Usage: fsfatinfo", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-V" ) },
		  2, 0, EXIT_SUCCESS, "Copyright", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-Z" ) },
		  2, 0, EXIT_FAILURE, "Usage: fsfatinfo", "Invalid argument: -Z" },
		{ { _SYSTEM_STRING( "fsfatinfo" ) },
		  1, 0, EXIT_FAILURE, "Usage: fsfatinfo", "Missing source volume." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, 0, EXIT_SUCCESS, "Label\t\t\t: TESTVOL", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-H" ), _SYSTEM_STRING( "-v" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_SUCCESS, "HELLO.TXT", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-E" ), _SYSTEM_STRING( "1056" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_SUCCESS, "File entry: 1056 information:", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-F" ), _SYSTEM_STRING( "\\HELLO.TXT" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_SUCCESS, "HELLO.TXT", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-o" ), _SYSTEM_STRING( "0" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_SUCCESS, "FAT-12", NULL },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-o" ), _SYSTEM_STRING( "x" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_SUCCESS, "FAT-12", "Unsupported volume offset defaulting to: 0." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.missing" ) },
		  2, 0, EXIT_FAILURE, NULL, "Unable to open: fsfat_test_tools_fsfatinfo.missing." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-B" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.missing/body" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_FAILURE, NULL, "Unable to set bodyfile." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-E" ), _SYSTEM_STRING( "x" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_FAILURE, NULL, "Unable to copy file entry identifier string to 64-bit decimal." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-E" ), _SYSTEM_STRING( "4294967296" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_FAILURE, NULL, "Invalid file entry identifier value out of bounds." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-E" ), _SYSTEM_STRING( "99999" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_FAILURE, NULL, "Unable to print file entry: 99999." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-F" ), _SYSTEM_STRING( "\\MISSING" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  4, 0, EXIT_FAILURE, NULL, "Unable to print file entry information." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_LOCALE_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize locale values." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_OUTPUT_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize output settings." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize info handle." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_VOLUME_FPRINT, EXIT_FAILURE, NULL, "Unable to print volume information." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-H" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  3, FSFAT_TEST_TOOLS_FSFATINFO_CALL_HIERARCHY_FPRINT, EXIT_FAILURE, NULL, "Unable to print file system hierarchy." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_CLOSE_INPUT, EXIT_FAILURE, NULL, "Unable to close info handle." },
		{ { _SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) },
		  2, FSFAT_TEST_TOOLS_FSFATINFO_CALL_INFO_HANDLE_FREE, EXIT_FAILURE, NULL, "Unable to free info handle." } };

	int number_of_test_cases = (int) ( sizeof( test_cases ) / sizeof( test_cases[ 0 ] ) );
	int result               = 0;
	int test_number          = 0;

	for( test_number = 0;
	     test_number < number_of_test_cases;
	     test_number++ )
	{
		fsfat_test_tools_fsfatinfo_fail_call = test_cases[ test_number ].fail_call;

		result = fsfat_test_tools_fsfatinfo_run_main(
		          test_cases[ test_number ].number_of_arguments,
		          test_cases[ test_number ].arguments );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_cases[ test_number ].exit_status );

		/* The requested failure must have happened
		 */
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "fsfat_test_tools_fsfatinfo_fail_call",
		 fsfat_test_tools_fsfatinfo_fail_call,
		 FSFAT_TEST_TOOLS_FSFATINFO_CALL_NONE );

		result = fsfat_test_file_contains_string(
		          "fsfat_test_tools_fsfatinfo.out",
		          test_cases[ test_number ].output );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsfat_test_file_contains_string(
		          "fsfat_test_tools_fsfatinfo.err",
		          test_cases[ test_number ].error_output );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The info handle is freed on success and on failure
		 */
		FSFAT_TEST_ASSERT_IS_NULL(
		 "fsfatinfo_info_handle",
		 fsfatinfo_info_handle );
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "test case: %d\n",
	 test_number );

	return( 0 );
}

/* Tests the main function of fsfatinfo writing a bodyfile with MD5 hashes
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_fsfatinfo_main_bodyfile(
     void )
{
	system_character_t *arguments[ 6 ] = {
		_SYSTEM_STRING( "fsfatinfo" ), _SYSTEM_STRING( "-B" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.body" ),
		_SYSTEM_STRING( "-d" ), _SYSTEM_STRING( "-H" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) };

	int result = 0;

	result = fsfat_test_tools_fsfatinfo_run_main(
	          6,
	          arguments );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	/* The MD5 of "Hello"
	 */
	result = fsfat_test_file_contains_string(
	          "fsfat_test_tools_fsfatinfo.body",
	          "8b1a9953c4611296a827abf8c47804d7|\\HELLO.TXT|" );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the fsfatinfo_signal_handler function, which closes stdin
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_fsfatinfo_signal_handler(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) && !defined( __MINGW32__ )
	libfsfat_internal_volume_t *internal_volume = NULL;
	libfsfat_io_handle_t *io_handle             = NULL;
#endif

	if( freopen(
	     "fsfat_test_tools_fsfatinfo.err",
	     "w",
	     stderr ) == NULL )
	{
		return( 0 );
	}
	libcnotify_stream_set(
	 stderr,
	 NULL );

	/* The input is opened before stdin is closed, so that it does not use its file descriptor
	 */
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
	          _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test without an info handle
	 */
	fsfatinfo_abort = 0;

	fsfatinfo_signal_handler(
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfatinfo_abort",
	 fsfatinfo_abort,
	 1 );

	fsfatinfo_info_handle = info_handle;

#if defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) && !defined( __MINGW32__ )

	/* Test with a volume without an IO handle, which cannot be signalled to abort
	 */
	internal_volume            = (libfsfat_internal_volume_t *) fsfatinfo_info_handle->input_volume;
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	/* Stdin is already closed at this point, which the Windows runtime library can
	 * treat as an invalid parameter and then ends the program
	 */
	fsfatinfo_signal_handler(
	 0 );

	internal_volume->io_handle = io_handle;

	fflush(
	 stderr );

	result = fsfat_test_file_contains_string(
	          "fsfat_test_tools_fsfatinfo.err",
	          "unable to signal info handle to abort." );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_file_contains_string(
	          "fsfat_test_tools_fsfatinfo.err",
	          "unable to close stdin." );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBFSFAT_DLL_IMPORT ) && !defined( __MINGW32__ ) */

	fsfatinfo_info_handle = NULL;

	result = info_handle_free(
	          &info_handle,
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
	fsfatinfo_info_handle = NULL;

	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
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
	int result = 0;

	FSFAT_TEST_UNREFERENCED_PARAMETER( argc )
	FSFAT_TEST_UNREFERENCED_PARAMETER( argv )

	result = fsfat_test_write_fat12_image(
	          _SYSTEM_STRING( "fsfat_test_tools_fsfatinfo.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_RUN(
	 "fsfatinfo_main",
	 fsfat_test_tools_fsfatinfo_main );

	FSFAT_TEST_RUN(
	 "fsfatinfo_main_bodyfile",
	 fsfat_test_tools_fsfatinfo_main_bodyfile );

	FSFAT_TEST_RUN(
	 "fsfatinfo_signal_handler",
	 fsfat_test_tools_fsfatinfo_signal_handler );

	/* Close the redirected streams before removing their files
	 */
	fclose(
	 stdout );
	fclose(
	 stderr );

	remove(
	 "fsfat_test_tools_fsfatinfo.body" );
	remove(
	 "fsfat_test_tools_fsfatinfo.out" );
	remove(
	 "fsfat_test_tools_fsfatinfo.err" );
	remove(
	 "fsfat_test_tools_fsfatinfo.raw" );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
