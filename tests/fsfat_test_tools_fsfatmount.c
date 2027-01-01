/*
 * Tools fsfatmount test program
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

#include "fsfat_test_functions.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/fsfattools_getopt.h"
#include "../fsfattools/fsfattools_libclocale.h"
#include "../fsfattools/fsfattools_output.h"
#include "../fsfattools/mount_fuse.h"
#include "../fsfattools/mount_handle.h"

/* The tests replace the libfuse functions that are used by fsfatmount and therefore
 * do not mount anything
 */
#if defined( HAVE_LIBFUSE3 )

/* The calls of fsfatmount that can be made to fail
 */
enum FSFAT_TEST_TOOLS_FSFATMOUNT_CALLS
{
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_NONE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_LOCALE_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OUTPUT_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MOUNT_HANDLE_INITIALIZE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_PROGRAM,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_OPTION,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_VALUE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MEMORY_SET,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_NEW,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_MOUNT,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_DAEMONIZE,
	FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_LOOP
};

static int fsfat_test_tools_fsfatmount_fail_call = FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_NONE;

/* The values passed to the libfuse functions
 */
static struct fuse_operations fsfat_test_tools_fsfatmount_operations;
static char fsfat_test_tools_fsfatmount_arguments[ 3 ][ 32 ];
static char fsfat_test_tools_fsfatmount_mount_point[ 32 ];
static void *fsfat_test_tools_fsfatmount_private_data              = NULL;
static int fsfat_test_tools_fsfatmount_number_of_arguments         = 0;
static int fsfat_test_tools_fsfatmount_number_of_daemonize_calls   = 0;
static int fsfat_test_tools_fsfatmount_number_of_unmount_calls     = 0;
static int fsfat_test_tools_fsfatmount_number_of_destroy_calls     = 0;
static int fsfat_test_tools_fsfatmount_number_of_free_args_calls   = 0;
static int fsfat_test_tools_fsfatmount_fuse_handle                 = 0;

/* The mount handle is defined by fsfatmount
 */
extern mount_handle_t *fsfatmount_mount_handle;

/* Determines if a call should fail
 * Returns 1 if the call should fail or 0 if not
 */
static int fsfat_test_tools_fsfatmount_should_fail(
            int call )
{
	if( fsfat_test_tools_fsfatmount_fail_call != call )
	{
		return( 0 );
	}
	fsfat_test_tools_fsfatmount_fail_call = FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_NONE;

	return( 1 );
}

/* Determines if a call should fail and sets the error if so
 * Returns 1 if the call should fail or 0 if not
 */
static int fsfat_test_tools_fsfatmount_fail(
            int call,
            libcerror_error_t **error )
{
	static char *function = "fsfat_test_tools_fsfatmount_fail";

	if( fsfat_test_tools_fsfatmount_should_fail(
	     call ) == 0 )
	{
		return( 0 );
	}
	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_GENERIC,
	 "%s: requested failure.",
	 function );

	return( 1 );
}

static int fsfat_test_tools_fsfatmount_locale_initialize(
            const char *domain_name,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatmount_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_LOCALE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( libclocale_initialize(
	         domain_name,
	         error ) );
}

static int fsfat_test_tools_fsfatmount_output_initialize(
            int stdio_mode,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatmount_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OUTPUT_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( fsfattools_output_initialize(
	         stdio_mode,
	         error ) );
}

static int fsfat_test_tools_fsfatmount_mount_handle_initialize(
            mount_handle_t **mount_handle,
            libcerror_error_t **error )
{
	if( fsfat_test_tools_fsfatmount_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MOUNT_HANDLE_INITIALIZE,
	     error ) != 0 )
	{
		return( -1 );
	}
	return( mount_handle_initialize(
	         mount_handle,
	         error ) );
}

/* Closes the volume of the mount handle, which fsfatmount frees without closing it
 * after a failure before the fuse handle is created
 */
static void fsfat_test_tools_fsfatmount_close_mount_handle(
             void )
{
	mount_handle_close(
	 fsfatmount_mount_handle,
	 NULL );
}

static int fsfat_test_tools_fsfatmount_opt_add_arg(
            struct fuse_args *arguments FSFAT_TEST_ATTRIBUTE_UNUSED,
            const char *argument )
{
	size_t argument_length = 0;

	FSFAT_TEST_UNREFERENCED_PARAMETER( arguments )

	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_PROGRAM + fsfat_test_tools_fsfatmount_number_of_arguments ) != 0 )
	{
		fsfat_test_tools_fsfatmount_close_mount_handle();

		return( -1 );
	}
	argument_length = narrow_string_length(
	                   argument );

	if( ( fsfat_test_tools_fsfatmount_number_of_arguments >= 3 )
	 || ( argument_length >= 32 ) )
	{
		return( -1 );
	}
	narrow_string_copy(
	 fsfat_test_tools_fsfatmount_arguments[ fsfat_test_tools_fsfatmount_number_of_arguments ],
	 argument,
	 argument_length + 1 );

	fsfat_test_tools_fsfatmount_number_of_arguments++;

	return( 0 );
}

static void fsfat_test_tools_fsfatmount_opt_free_args(
             struct fuse_args *arguments FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( arguments )

	fsfat_test_tools_fsfatmount_number_of_free_args_calls++;
}

static void *fsfat_test_tools_fsfatmount_memory_set(
              void *buffer,
              int value,
              size_t size )
{
	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MEMORY_SET ) != 0 )
	{
		fsfat_test_tools_fsfatmount_close_mount_handle();

		return( NULL );
	}
	return( memory_set(
	         buffer,
	         value,
	         size ) );
}

static struct fuse *fsfat_test_tools_fsfatmount_fuse_new(
                     struct fuse_args *arguments FSFAT_TEST_ATTRIBUTE_UNUSED,
                     const struct fuse_operations *operations,
                     size_t operations_size,
                     void *private_data )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( arguments )

	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_NEW ) != 0 )
	{
		fsfat_test_tools_fsfatmount_close_mount_handle();

		return( NULL );
	}
	if( operations_size != sizeof( struct fuse_operations ) )
	{
		return( NULL );
	}
	fsfat_test_tools_fsfatmount_operations   = *operations;
	fsfat_test_tools_fsfatmount_private_data = private_data;

	return( (struct fuse *) &fsfat_test_tools_fsfatmount_fuse_handle );
}

static int fsfat_test_tools_fsfatmount_fuse_mount(
            struct fuse *fuse_handle FSFAT_TEST_ATTRIBUTE_UNUSED,
            const char *mount_point )
{
	size_t mount_point_length = 0;

	FSFAT_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	mount_point_length = narrow_string_length(
	                      mount_point );

	if( mount_point_length < 32 )
	{
		narrow_string_copy(
		 fsfat_test_tools_fsfatmount_mount_point,
		 mount_point,
		 mount_point_length + 1 );
	}
	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_MOUNT ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

static int fsfat_test_tools_fsfatmount_fuse_daemonize(
            int foreground FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( foreground )

	fsfat_test_tools_fsfatmount_number_of_daemonize_calls++;

	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_DAEMONIZE ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

static int fsfat_test_tools_fsfatmount_fuse_loop(
            struct fuse *fuse_handle FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	if( fsfat_test_tools_fsfatmount_should_fail(
	     FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_LOOP ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

static void fsfat_test_tools_fsfatmount_fuse_unmount(
             struct fuse *fuse_handle FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fsfat_test_tools_fsfatmount_number_of_unmount_calls++;
}

static void fsfat_test_tools_fsfatmount_fuse_destroy(
             struct fuse *fuse_handle FSFAT_TEST_ATTRIBUTE_UNUSED )
{
	FSFAT_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	fsfat_test_tools_fsfatmount_number_of_destroy_calls++;

	/* Like libfuse invoke the destroy operation
	 */
	if( fsfat_test_tools_fsfatmount_operations.destroy != NULL )
	{
		fsfat_test_tools_fsfatmount_operations.destroy(
		 fsfat_test_tools_fsfatmount_private_data );
	}
}

/* Include the tool with its main function renamed and with the replaced calls
 */
#undef memory_set
#undef fuse_new

#define libclocale_initialize		fsfat_test_tools_fsfatmount_locale_initialize
#define fsfattools_output_initialize	fsfat_test_tools_fsfatmount_output_initialize
#define mount_handle_initialize		fsfat_test_tools_fsfatmount_mount_handle_initialize
#define memory_set			fsfat_test_tools_fsfatmount_memory_set
#define fuse_opt_add_arg		fsfat_test_tools_fsfatmount_opt_add_arg
#define fuse_opt_free_args		fsfat_test_tools_fsfatmount_opt_free_args
#define fuse_new			fsfat_test_tools_fsfatmount_fuse_new
#define fuse_mount			fsfat_test_tools_fsfatmount_fuse_mount
#define fuse_daemonize			fsfat_test_tools_fsfatmount_fuse_daemonize
#define fuse_loop			fsfat_test_tools_fsfatmount_fuse_loop
#define fuse_unmount			fsfat_test_tools_fsfatmount_fuse_unmount
#define fuse_destroy			fsfat_test_tools_fsfatmount_fuse_destroy

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define wmain				fsfatmount_test_main
#else
#define main				fsfatmount_test_main
#endif

#include "../fsfattools/fsfatmount.c"

#undef libclocale_initialize
#undef fsfattools_output_initialize
#undef mount_handle_initialize
#undef memory_set
#undef fuse_opt_add_arg
#undef fuse_opt_free_args
#undef fuse_new
#undef fuse_mount
#undef fuse_daemonize
#undef fuse_loop
#undef fuse_unmount
#undef fuse_destroy

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#undef wmain
#else
#undef main
#endif

/* Runs the main function of fsfatmount with stdout and stderr redirected to files
 * Returns the exit status of the main function or -1 on error
 */
static int fsfat_test_tools_fsfatmount_run_main(
            int argc,
            system_character_t * const argv[] )
{
	int result = 0;

	if( freopen(
	     "fsfat_test_tools_fsfatmount.out",
	     "w",
	     stdout ) == NULL )
	{
		return( -1 );
	}
	if( freopen(
	     "fsfat_test_tools_fsfatmount.err",
	     "w",
	     stderr ) == NULL )
	{
		return( -1 );
	}
	/* Restart the option parsing
	 */
	optind = 1;

	result = fsfatmount_test_main(
	          argc,
	          argv );

	fflush(
	 stdout );
	fflush(
	 stderr );

	return( result );
}

/* Tests the main function of fsfatmount
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_fsfatmount_main(
     void )
{
	/* The arguments, the call that fails, the expected exit status, strings in stdout and stderr
	 * and the expected number of calls of fuse_destroy
	 */
	struct
	{
		system_character_t *arguments[ 7 ];
		int number_of_arguments;
		int fail_call;
		int exit_status;
		const char *output;
		const char *error_output;
		int number_of_destroy_calls;
	}
	test_cases[ ] = {
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-h" ) },
		  2, 0, EXIT_SUCCESS, "Usage: fsfatmount", NULL, 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-V" ) },
		  2, 0, EXIT_SUCCESS, "Copyright", NULL, 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-Z" ) },
		  2, 0, EXIT_FAILURE, "Usage: fsfatmount", "Invalid argument: -Z", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ) },
		  1, 0, EXIT_FAILURE, "Usage: fsfatmount", "Missing source volume.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ) },
		  2, 0, EXIT_FAILURE, "Usage: fsfatmount", "Missing mount point.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, 0, EXIT_SUCCESS, "fsfatmount ", NULL, 1 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-v" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  4, 0, EXIT_SUCCESS, NULL, NULL, 1 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-o" ), _SYSTEM_STRING( "0" ), _SYSTEM_STRING( "-X" ), _SYSTEM_STRING( "allow_other" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  7, 0, EXIT_SUCCESS, NULL, NULL, 1 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-o" ), _SYSTEM_STRING( "x" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  5, 0, EXIT_FAILURE, NULL, "Unable to set volume offset.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.missing" ), _SYSTEM_STRING( "mount_point" ) },
		  3, 0, EXIT_FAILURE, NULL, "Unable to open source volume", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_LOCALE_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize locale values.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OUTPUT_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize output settings.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MOUNT_HANDLE_INITIALIZE, EXIT_FAILURE, NULL, "Unable to initialize mount handle.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-X" ), _SYSTEM_STRING( "allow_other" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  5, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_PROGRAM, EXIT_FAILURE, NULL, "Unable add fuse arguments.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-X" ), _SYSTEM_STRING( "allow_other" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  5, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_OPTION, EXIT_FAILURE, NULL, "Unable add fuse arguments.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "-X" ), _SYSTEM_STRING( "allow_other" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  5, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_OPT_ADD_ARG_VALUE, EXIT_FAILURE, NULL, "Unable add fuse arguments.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_MEMORY_SET, EXIT_FAILURE, NULL, "Unable to clear fuse operations.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_NEW, EXIT_FAILURE, NULL, "Unable to create fuse handle.", 0 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_MOUNT, EXIT_FAILURE, NULL, "Unable to fuse mount file system.", 1 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_DAEMONIZE, EXIT_FAILURE, NULL, "Unable to daemonize fuse.", 1 },
		{ { _SYSTEM_STRING( "fsfatmount" ), _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ), _SYSTEM_STRING( "mount_point" ) },
		  3, FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_FUSE_LOOP, EXIT_FAILURE, NULL, "Unable to run fuse loop.", 1 } };

	int number_of_test_cases = (int) ( sizeof( test_cases ) / sizeof( test_cases[ 0 ] ) );
	int result               = 0;
	int test_number          = 0;

	for( test_number = 0;
	     test_number < number_of_test_cases;
	     test_number++ )
	{
		fsfat_test_tools_fsfatmount_fail_call               = test_cases[ test_number ].fail_call;
		fsfat_test_tools_fsfatmount_number_of_arguments     = 0;
		fsfat_test_tools_fsfatmount_number_of_destroy_calls = 0;

		result = fsfat_test_tools_fsfatmount_run_main(
		          test_cases[ test_number ].number_of_arguments,
		          test_cases[ test_number ].arguments );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 test_cases[ test_number ].exit_status );

		/* The requested failure must have happened
		 */
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "fsfat_test_tools_fsfatmount_fail_call",
		 fsfat_test_tools_fsfatmount_fail_call,
		 FSFAT_TEST_TOOLS_FSFATMOUNT_CALL_NONE );

		result = fsfat_test_file_contains_string(
		          "fsfat_test_tools_fsfatmount.out",
		          test_cases[ test_number ].output );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = fsfat_test_file_contains_string(
		          "fsfat_test_tools_fsfatmount.err",
		          test_cases[ test_number ].error_output );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "fsfat_test_tools_fsfatmount_number_of_destroy_calls",
		 fsfat_test_tools_fsfatmount_number_of_destroy_calls,
		 test_cases[ test_number ].number_of_destroy_calls );

		/* The mount handle is freed on success and on failure
		 */
		FSFAT_TEST_ASSERT_IS_NULL(
		 "fsfatmount_mount_handle",
		 fsfatmount_mount_handle );
	}
	/* Check the values passed to the libfuse functions of the successful run with extended options
	 */
	fsfat_test_tools_fsfatmount_number_of_arguments       = 0;
	fsfat_test_tools_fsfatmount_number_of_daemonize_calls = 0;
	fsfat_test_tools_fsfatmount_number_of_unmount_calls   = 0;
	fsfat_test_tools_fsfatmount_number_of_free_args_calls = 0;

	result = fsfat_test_tools_fsfatmount_run_main(
	          test_cases[ 7 ].number_of_arguments,
	          test_cases[ 7 ].arguments );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfat_test_tools_fsfatmount_number_of_arguments",
	 fsfat_test_tools_fsfatmount_number_of_arguments,
	 3 );

	result = narrow_string_compare(
	          fsfat_test_tools_fsfatmount_arguments[ 1 ],
	          "-o",
	          3 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fsfat_test_tools_fsfatmount_arguments[ 2 ],
	          "allow_other",
	          12 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fsfat_test_tools_fsfatmount_mount_point,
	          "mount_point",
	          12 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = ( fsfat_test_tools_fsfatmount_operations.open == &mount_fuse_open )
	      && ( fsfat_test_tools_fsfatmount_operations.read == &mount_fuse_read )
	      && ( fsfat_test_tools_fsfatmount_operations.release == &mount_fuse_release )
	      && ( fsfat_test_tools_fsfatmount_operations.opendir == &mount_fuse_opendir )
	      && ( fsfat_test_tools_fsfatmount_operations.readdir == &mount_fuse_readdir )
	      && ( fsfat_test_tools_fsfatmount_operations.releasedir == &mount_fuse_releasedir )
	      && ( fsfat_test_tools_fsfatmount_operations.getattr == &mount_fuse_getattr )
	      && ( fsfat_test_tools_fsfatmount_operations.destroy == &mount_fuse_destroy );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfat_test_tools_fsfatmount_number_of_daemonize_calls",
	 fsfat_test_tools_fsfatmount_number_of_daemonize_calls,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfat_test_tools_fsfatmount_number_of_unmount_calls",
	 fsfat_test_tools_fsfatmount_number_of_unmount_calls,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfat_test_tools_fsfatmount_number_of_free_args_calls",
	 fsfat_test_tools_fsfatmount_number_of_free_args_calls,
	 1 );

	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "test case: %d\n",
	 test_number );

	return( 0 );
}

/* Tests the fsfatmount_signal_handler function, which closes stdin
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_fsfatmount_signal_handler(
     void )
{
	mount_file_system_t *file_system = NULL;
	mount_handle_t *mount_handle     = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	if( freopen(
	     "fsfat_test_tools_fsfatmount.err",
	     "w",
	     stderr ) == NULL )
	{
		return( 0 );
	}
	libcnotify_stream_set(
	 stderr,
	 NULL );

	/* Test without a mount handle
	 */
	fsfatmount_abort = 0;

	fsfatmount_signal_handler(
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "fsfatmount_abort",
	 fsfatmount_abort,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a mount handle without a file system, which cannot be signalled to abort,
	 * stdin is already closed at this point
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;
	fsfatmount_mount_handle   = mount_handle;

	fsfatmount_signal_handler(
	 0 );

	fsfatmount_mount_handle   = NULL;
	mount_handle->file_system = file_system;

	fflush(
	 stderr );

	result = fsfat_test_file_contains_string(
	          "fsfat_test_tools_fsfatmount.err",
	          "unable to signal mount handle to abort." );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_file_contains_string(
	          "fsfat_test_tools_fsfatmount.err",
	          "unable to close stdin." );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	fsfatmount_mount_handle = NULL;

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

#endif /* defined( HAVE_LIBFUSE3 ) */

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
#if defined( HAVE_LIBFUSE3 )
	int result = 0;
#endif

	FSFAT_TEST_UNREFERENCED_PARAMETER( argc )
	FSFAT_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE3 )

	result = fsfat_test_write_fat12_image(
	          _SYSTEM_STRING( "fsfat_test_tools_fsfatmount.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_RUN(
	 "fsfatmount_main",
	 fsfat_test_tools_fsfatmount_main );

	FSFAT_TEST_RUN(
	 "fsfatmount_signal_handler",
	 fsfat_test_tools_fsfatmount_signal_handler );

	/* Close the redirected streams before removing their files
	 */
	fclose(
	 stdout );
	fclose(
	 stderr );

	remove(
	 "fsfat_test_tools_fsfatmount.out" );
	remove(
	 "fsfat_test_tools_fsfatmount.err" );
	remove(
	 "fsfat_test_tools_fsfatmount.raw" );

#endif /* defined( HAVE_LIBFUSE3 ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE3 )

on_error:
	return( EXIT_FAILURE );
#endif
}
