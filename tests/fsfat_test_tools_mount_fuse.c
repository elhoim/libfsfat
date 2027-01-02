/*
 * Tools mount fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsfat_test_functions.h"
#include "fsfat_test_libcerror.h"
#include "fsfat_test_libfsfat.h"
#include "fsfat_test_macros.h"
#include "fsfat_test_memory.h"
#include "fsfat_test_rwlock.h"
#include "fsfat_test_unused.h"

#include "../fsfattools/mount_fuse.h"
#include "../fsfattools/mount_handle.h"

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

#if !defined( S_IFDIR )
#define S_IFDIR 0x4000
#endif

#if !defined( S_IFREG )
#define S_IFREG 0x8000
#endif

/* The names of the stat info members set by mount_fuse_set_stat_info,
 * which differ for the stat info structure of macFUSE
 */
#if defined( __APPLE__ )
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_SIZE              size
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE              mode
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_NUMBER_OF_LINKS   nlink
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_ACCESS_TIME       atimespec.tv_sec
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_INODE_CHANGE_TIME ctimespec.tv_sec
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODIFICATION_TIME mtimespec.tv_sec
#else
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_SIZE              st_size
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE              st_mode
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_NUMBER_OF_LINKS   st_nlink
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_ACCESS_TIME       st_atime
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_INODE_CHANGE_TIME st_ctime
#define FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODIFICATION_TIME st_mtime
#endif /* defined( __APPLE__ ) */

/* The mount handle used by the mount fuse functions
 */
mount_handle_t *fsfatmount_mount_handle = NULL;

/* The names passed to the filler function
 */
static char fsfat_test_tools_mount_fuse_names[ 8 ][ 16 ];
static int fsfat_test_tools_mount_fuse_number_of_names = 0;

/* The filler call that should indicate the buffer is full, where -1 represents none
 */
static int fsfat_test_tools_mount_fuse_full_at_call = -1;

/* Directory entry filler function
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
static int fsfat_test_tools_mount_fuse_filler(
            void *buffer FSFAT_TEST_ATTRIBUTE_UNUSED,
            const char *name,
            const mount_fuse_stat_t *stat_info FSFAT_TEST_ATTRIBUTE_UNUSED,
            off_t offset FSFAT_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags FSFAT_TEST_ATTRIBUTE_UNUSED )
#else
static int fsfat_test_tools_mount_fuse_filler(
            void *buffer FSFAT_TEST_ATTRIBUTE_UNUSED,
            const char *name,
            const mount_fuse_stat_t *stat_info FSFAT_TEST_ATTRIBUTE_UNUSED,
            off_t offset FSFAT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_length = 0;

	FSFAT_TEST_UNREFERENCED_PARAMETER( buffer )
	FSFAT_TEST_UNREFERENCED_PARAMETER( stat_info )
	FSFAT_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	FSFAT_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( fsfat_test_tools_mount_fuse_number_of_names == fsfat_test_tools_mount_fuse_full_at_call )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( ( fsfat_test_tools_mount_fuse_number_of_names >= 8 )
	 || ( name_length >= 16 ) )
	{
		return( 1 );
	}
	narrow_string_copy(
	 fsfat_test_tools_mount_fuse_names[ fsfat_test_tools_mount_fuse_number_of_names ],
	 name,
	 name_length + 1 );

	fsfat_test_tools_mount_fuse_number_of_names++;

	return( 0 );
}

/* Calls mount_fuse_readdir
 * Returns the result of mount_fuse_readdir
 */
static int fsfat_test_tools_mount_fuse_call_readdir(
            const char *path,
            mount_fuse_fill_dir_t filler,
            struct fuse_file_info *file_info )
{
	fsfat_test_tools_mount_fuse_number_of_names = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         filler,
	         0,
	         file_info ) );
#endif
}

/* Calls mount_fuse_getattr
 * Returns the result of mount_fuse_getattr
 */
static int fsfat_test_tools_mount_fuse_call_getattr(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          S_IFREG | 0444,
	          (int64_t) 1000000001,
	          (int64_t) 2000000002,
	          (int64_t) 3000000003,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_SIZE,
	 (int64_t) 1234 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE,
	 (int) ( S_IFREG | 0444 ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_NUMBER_OF_LINKS,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_ACCESS_TIME,
	 (int64_t) 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_INODE_CHANGE_TIME,
	 (int64_t) 2 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODIFICATION_TIME,
	 (int64_t) 3 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          S_IFDIR | 0555,
	          0,
	          0,
	          0,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_NUMBER_OF_LINKS,
	 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0,
	          0,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_filldir(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	int result                     = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	int test_number                = 0;
#endif

	result = mount_handle_get_file_entry_by_path(
	          fsfatmount_mount_handle,
	          _SYSTEM_STRING( "/HELLO.TXT" ),
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	fsfat_test_tools_mount_fuse_number_of_names = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &fsfat_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_SIZE,
	 (int64_t) 5 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE,
	 (int) ( S_IFREG | 0444 ) );

	/* Test error cases
	 */
	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          "name",
	          &stat_info,
	          file_entry,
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

	/* The size, file attribute flags, access time and modification time
	 * are retrieved with a read lock
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = mount_fuse_filldir(
		          NULL,
		          &fsfat_test_tools_mount_fuse_filler,
		          "name",
		          &stat_info,
		          file_entry,
		          &error );

		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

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
#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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
	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_open_read_release(
     void )
{
	struct fuse_file_info file_info;

	char buffer[ 16 ];

	int result = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	file_info.flags = O_RDONLY;

	/* Test error cases of open
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/HELLO.TXT",
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/MISSING",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test regular cases
	 */
	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_open(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          16,
	          0,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 5 );

	result = memory_compare(
	          buffer,
	          "Hello",
	          5 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          2,
	          3,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 2 );

	result = memory_compare(
	          buffer,
	          "lo",
	          2 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases of read
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          16,
	          0,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          16,
	          0,
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          16,
	          -1,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test error cases of release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/HELLO.TXT",
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test regular cases of release
	 */
	result = mount_fuse_release(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_read(
	          "/HELLO.TXT",
	          buffer,
	          16,
	          0,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Test release with the destroy of the file entry read/write lock failing
	 */
	result = mount_fuse_open(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_fuse_release(
	          "/HELLO.TXT",
	          &file_info );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* The file entry remains set after the failure and is freed by a second release
	 */
	result = mount_fuse_release(
	          "/HELLO.TXT",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;
#endif
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/HELLO.TXT",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_opendir_readdir_releasedir(
     void )
{
	struct fuse_file_info file_info;

	int result      = 0;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	int test_number = 0;
#endif

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	/* Test error cases of opendir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/MISSING",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test regular cases
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsfat_test_tools_mount_fuse_call_readdir(
	          "/",
	          &fsfat_test_tools_mount_fuse_filler,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_names",
	 fsfat_test_tools_mount_fuse_number_of_names,
	 4 );

	result = narrow_string_compare(
	          fsfat_test_tools_mount_fuse_names[ 0 ],
	          ".",
	          2 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fsfat_test_tools_mount_fuse_names[ 1 ],
	          "..",
	          3 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fsfat_test_tools_mount_fuse_names[ 2 ],
	          "HELLO.TXT",
	          10 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          fsfat_test_tools_mount_fuse_names[ 3 ],
	          "SUB",
	          4 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases of readdir
	 */
	result = fsfat_test_tools_mount_fuse_call_readdir(
	          NULL,
	          &fsfat_test_tools_mount_fuse_filler,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsfat_test_tools_mount_fuse_call_readdir(
	          "/",
	          &fsfat_test_tools_mount_fuse_filler,
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test with the buffer full at ".", ".." and the first sub file entry
	 */
	for( fsfat_test_tools_mount_fuse_full_at_call = 0;
	     fsfat_test_tools_mount_fuse_full_at_call < 3;
	     fsfat_test_tools_mount_fuse_full_at_call++ )
	{
		result = fsfat_test_tools_mount_fuse_call_readdir(
		          "/",
		          &fsfat_test_tools_mount_fuse_filler,
		          &file_info );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "number_of_names",
		 fsfat_test_tools_mount_fuse_number_of_names,
		 fsfat_test_tools_mount_fuse_full_at_call );
	}
	fsfat_test_tools_mount_fuse_full_at_call = -1;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Fail each of the read locks that are grabbed while reading the directory
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = fsfat_test_tools_mount_fuse_call_readdir(
		          "/",
		          &fsfat_test_tools_mount_fuse_filler,
		          &file_info );

		if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

			break;
		}
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	FSFAT_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 64 );

	/* Test readdir with the destroy of the read/write lock of the first sub file entry failing
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = fsfat_test_tools_mount_fuse_call_readdir(
	          "/",
	          &fsfat_test_tools_mount_fuse_filler,
	          &file_info );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSFAT_TEST_MEMORY )

	/* Test readdir with the allocation of the stat info failing
	 * The return value is not checked since it is set from errno
	 */
	fsfat_test_malloc_attempts_before_fail = 0;

	fsfat_test_tools_mount_fuse_call_readdir(
	 "/",
	 &fsfat_test_tools_mount_fuse_filler,
	 &file_info );

	if( fsfat_test_malloc_attempts_before_fail != -1 )
	{
		fsfat_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		FSFAT_TEST_ASSERT_EQUAL_INT(
		 "number_of_names",
		 fsfat_test_tools_mount_fuse_number_of_names,
		 0 );
	}

#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	/* Test error cases of releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* A release without a file entry is allowed
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsfat_test_tools_mount_fuse_call_readdir(
	          "/",
	          &fsfat_test_tools_mount_fuse_filler,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	return( 1 );

on_error:
	fsfat_test_tools_mount_fuse_full_at_call = -1;

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail  = -1;
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;
#endif
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	int result      = 0;

#if defined( HAVE_FSFAT_TEST_MEMORY ) || defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	int test_number = 0;
#endif

	/* Test regular cases
	 */
	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/HELLO.TXT",
	          &stat_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_SIZE,
	 (int64_t) 5 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE,
	 (int) ( S_IFREG | 0444 ) );

	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/SUB",
	          &stat_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.FSFAT_TEST_TOOLS_MOUNT_FUSE_STAT_MODE,
	 (int) ( S_IFDIR | 0555 ) );

	/* Test error cases
	 */
	result = fsfat_test_tools_mount_fuse_call_getattr(
	          NULL,
	          &stat_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/HELLO.TXT",
	          NULL );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/MISSING",
	          &stat_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* Fail each of the read locks that are grabbed while retrieving the attributes
	 * A failing lock results in either -ENOENT for the lookup or -EIO for a value
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = fsfat_test_tools_mount_fuse_call_getattr(
		          "/HELLO.TXT",
		          &stat_info );

		if( fsfat_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			fsfat_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

			break;
		}
		if( result != -ENOENT )
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );
		}
	}
	FSFAT_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 64 );

	/* Fail the destroy of the read/write lock of the file entry that is freed after
	 * the values have been retrieved
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/HELLO.TXT",
	          &stat_info );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

#if defined( HAVE_FSFAT_TEST_MEMORY )

	/* A failing allocation during the lookup of the path results in -ENOENT
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		fsfat_test_malloc_attempts_before_fail = test_number;

		result = fsfat_test_tools_mount_fuse_call_getattr(
		          "/HELLO.TXT",
		          &stat_info );

		if( fsfat_test_malloc_attempts_before_fail != -1 )
		{
			fsfat_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSFAT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -ENOENT );
		}
	}
#endif /* defined( HAVE_FSFAT_TEST_MEMORY ) */

	return( 1 );

on_error:
#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )
	fsfat_test_pthread_rwlock_rdlock_attempts_before_fail  = -1;
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;
#endif
#if defined( HAVE_FSFAT_TEST_MEMORY )
	fsfat_test_malloc_attempts_before_fail = -1;
#endif
	return( 0 );
}

/* Builds a minimal synthetic exFAT volume image with the file "a" that has a data size
 * of 0xffffffffffffffff and writes it to a file
 * Returns 1 if successful or -1 on error
 */
static int fsfat_test_tools_mount_fuse_write_exfat_image(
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
	image_data[ 80 ]  = 1;
	image_data[ 84 ]  = 1;
	image_data[ 88 ]  = 2;
	image_data[ 92 ]  = 6;
	image_data[ 96 ]  = 2;
	image_data[ 108 ] = 9;
	image_data[ 110 ] = 1;
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	/* Allocation table: cluster 2 contains the root directory
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 512 + 8 ] ),
	 0xffffffffUL );

	/* File entry, data stream and file name
	 */
	image_data[ 1024 ]     = 0x85;
	image_data[ 1024 + 1 ] = 2;
	image_data[ 1056 ]     = 0xc0;
	image_data[ 1056 + 1 ] = 0x03;
	image_data[ 1056 + 3 ] = 1;
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 1056 + 20 ] ),
	 3UL );
	byte_stream_copy_from_uint64_little_endian(
	 &( image_data[ 1056 + 24 ] ),
	 (uint64_t) UINT64_MAX );

	image_data[ 1088 ]     = 0xc1;
	image_data[ 1088 + 2 ] = 'a';

	return( fsfat_test_write_file(
	         filename,
	         image_data,
	         4096 ) );
}

/* Tests the mount fuse functions with a file of which the size cannot be represented
 * Returns 1 if successful or 0 if not
 */
int fsfat_test_tools_mount_fuse_size_out_of_bounds(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	mount_handle_t *saved_mount_handle = NULL;
	libcerror_error_t *error           = NULL;
	int result                         = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	saved_mount_handle      = fsfatmount_mount_handle;
	fsfatmount_mount_handle = NULL;

	result = fsfat_test_tools_mount_fuse_write_exfat_image(
	          _SYSTEM_STRING( "fsfat_test_tools_mount_fuse_exfat.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &fsfatmount_mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          fsfatmount_mount_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_fuse_exfat.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = fsfat_test_tools_mount_fuse_call_getattr(
	          "/a",
	          &stat_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fsfat_test_tools_mount_fuse_call_readdir(
	          "/",
	          &fsfat_test_tools_mount_fuse_filler,
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Only "." and ".." are passed to the filler function
	 */
	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "number_of_names",
	 fsfat_test_tools_mount_fuse_number_of_names,
	 2 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	fsfatmount_mount_handle = saved_mount_handle;

	remove(
	 "fsfat_test_tools_mount_fuse_exfat.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	mount_fuse_destroy(
	 NULL );

	fsfatmount_mount_handle = saved_mount_handle;

	remove(
	 "fsfat_test_tools_mount_fuse_exfat.raw" );

	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	libcerror_error_t *error = NULL;
	int result               = 0;
#endif

	FSFAT_TEST_UNREFERENCED_PARAMETER( argc )
	FSFAT_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	result = fsfat_test_write_fat12_image(
	          _SYSTEM_STRING( "fsfat_test_tools_mount_fuse.raw" ) );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &fsfatmount_mount_handle,
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          fsfatmount_mount_handle,
	          _SYSTEM_STRING( "fsfat_test_tools_mount_fuse.raw" ),
	          &error );

	FSFAT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSFAT_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 fsfat_test_tools_mount_fuse_set_stat_info );

	FSFAT_TEST_RUN(
	 "mount_fuse_filldir",
	 fsfat_test_tools_mount_fuse_filldir );

	FSFAT_TEST_RUN(
	 "mount_fuse_open_read_release",
	 fsfat_test_tools_mount_fuse_open_read_release );

	FSFAT_TEST_RUN(
	 "mount_fuse_opendir_readdir_releasedir",
	 fsfat_test_tools_mount_fuse_opendir_readdir_releasedir );

	FSFAT_TEST_RUN(
	 "mount_fuse_getattr",
	 fsfat_test_tools_mount_fuse_getattr );

	FSFAT_TEST_RUN(
	 "mount_fuse_size_out_of_bounds",
	 fsfat_test_tools_mount_fuse_size_out_of_bounds );

#if defined( HAVE_FSFAT_TEST_RWLOCK_HOOK )

	/* The mount handle remains set if it cannot be closed
	 */
	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	mount_fuse_destroy(
	 NULL );

	fsfat_test_pthread_rwlock_destroy_attempts_before_fail = -1;

	FSFAT_TEST_ASSERT_IS_NOT_NULL(
	 "fsfatmount_mount_handle",
	 fsfatmount_mount_handle );

#endif /* defined( HAVE_FSFAT_TEST_RWLOCK_HOOK ) */

	/* Closes and frees the mount handle
	 */
	mount_fuse_destroy(
	 NULL );

	FSFAT_TEST_ASSERT_IS_NULL(
	 "fsfatmount_mount_handle",
	 fsfatmount_mount_handle );

	/* Without a mount handle there is nothing to clean up
	 */
	mount_fuse_destroy(
	 NULL );

	remove(
	 "fsfat_test_tools_mount_fuse.raw" );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( fsfatmount_mount_handle != NULL )
	{
		mount_handle_close(
		 fsfatmount_mount_handle,
		 NULL );
		mount_handle_free(
		 &fsfatmount_mount_handle,
		 NULL );
	}
	remove(
	 "fsfat_test_tools_mount_fuse.raw" );

	return( EXIT_FAILURE );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */
}
