/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( TIME_WITH_SYS_TIME ) || defined( HAVE_TIME_H )
#include <time.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FSFAT_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 )
#include <openssl/evp.h>
#endif

#if defined( FSFAT_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FSFAT_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "fsfat_test_function_hooks.h"

#if defined( FSFAT_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*fsfat_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int fsfat_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( fsfat_test_real_vfprintf == NULL )
	{
		fsfat_test_real_vfprintf = dlsym(
		                            RTLD_NEXT,
		                            "vfprintf" );

		if( fsfat_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( fsfat_test_fprintf_attempts_before_fail == 0 )
	{
		fsfat_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fsfat_test_fprintf_attempts_before_fail > 0 )
	{
		fsfat_test_fprintf_attempts_before_fail--;
	}
	va_start( argument_list, format );

	result = fsfat_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end( argument_list );

	return( result );
}

static int (*fsfat_test_real_fclose)( FILE * ) = NULL;
int fsfat_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( fsfat_test_real_fclose == NULL )
	{
		fsfat_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( fsfat_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fsfat_test_fclose_attempts_before_fail == 0 )
	{
		fsfat_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fsfat_test_fclose_attempts_before_fail > 0 )
	{
		fsfat_test_fclose_attempts_before_fail--;
	}
	return( fsfat_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*fsfat_test_sighandler_t)( int );

static fsfat_test_sighandler_t (*fsfat_test_real_signal)( int, fsfat_test_sighandler_t ) = NULL;
int fsfat_test_signal_attempts_before_fail                                              = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
fsfat_test_sighandler_t signal(
                         int signum,
                         fsfat_test_sighandler_t handler )
{
	if( fsfat_test_real_signal == NULL )
	{
		fsfat_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( fsfat_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( fsfat_test_signal_attempts_before_fail == 0 )
	{
		fsfat_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( fsfat_test_signal_attempts_before_fail > 0 )
	{
		fsfat_test_signal_attempts_before_fail--;
	}
	return( fsfat_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

static int (*fsfat_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int fsfat_test_setvbuf_attempts_before_fail                          = -1;

/* Custom setvbuf for testing function error cases
 * Returns 0 on success or a non-zero value on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( fsfat_test_real_setvbuf == NULL )
	{
		fsfat_test_real_setvbuf = dlsym(
		                           RTLD_NEXT,
		                           "setvbuf" );

		if( fsfat_test_real_setvbuf == NULL )
		{
			return( EOF );
		}
	}
	if( fsfat_test_setvbuf_attempts_before_fail == 0 )
	{
		fsfat_test_setvbuf_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fsfat_test_setvbuf_attempts_before_fail > 0 )
	{
		fsfat_test_setvbuf_attempts_before_fail--;
	}
	return( fsfat_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#if defined( HAVE_CLOCK_GETTIME )

static int (*fsfat_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int fsfat_test_clock_gettime_attempts_before_fail                           = -1;

/* Custom clock_gettime for testing function error cases
 * Returns 0 on success or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( fsfat_test_real_clock_gettime == NULL )
	{
		fsfat_test_real_clock_gettime = dlsym(
		                                 RTLD_NEXT,
		                                 "clock_gettime" );

		if( fsfat_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( fsfat_test_clock_gettime_attempts_before_fail == 0 )
	{
		fsfat_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fsfat_test_clock_gettime_attempts_before_fail > 0 )
	{
		fsfat_test_clock_gettime_attempts_before_fail--;
	}
	return( fsfat_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#if defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 )

static int (*fsfat_test_real_EVP_DigestUpdate)( EVP_MD_CTX *, const void *, size_t )              = NULL;
static int (*fsfat_test_real_EVP_DigestFinal_ex)( EVP_MD_CTX *, unsigned char *, unsigned int * ) = NULL;
int fsfat_test_evp_digest_attempts_before_fail                                                    = -1;

/* Determines if an EVP digest function should fail
 * Returns 1 if the function should fail or 0 if not
 */
static int fsfat_test_evp_digest_should_fail(
            void )
{
	if( fsfat_test_evp_digest_attempts_before_fail == 0 )
	{
		fsfat_test_evp_digest_attempts_before_fail = -1;

		return( 1 );
	}
	else if( fsfat_test_evp_digest_attempts_before_fail > 0 )
	{
		fsfat_test_evp_digest_attempts_before_fail--;
	}
	return( 0 );
}

/* Custom EVP_DigestUpdate for testing function error cases
 * Returns 1 if successful or 0 on error
 */
int EVP_DigestUpdate(
     EVP_MD_CTX *context,
     const void *data,
     size_t data_size )
{
	if( fsfat_test_real_EVP_DigestUpdate == NULL )
	{
		fsfat_test_real_EVP_DigestUpdate = dlsym(
		                                    RTLD_NEXT,
		                                    "EVP_DigestUpdate" );

		if( fsfat_test_real_EVP_DigestUpdate == NULL )
		{
			return( 0 );
		}
	}
	if( fsfat_test_evp_digest_should_fail() != 0 )
	{
		return( 0 );
	}
	return( fsfat_test_real_EVP_DigestUpdate(
	         context,
	         data,
	         data_size ) );
}

/* Custom EVP_DigestFinal_ex for testing function error cases
 * Returns 1 if successful or 0 on error
 */
int EVP_DigestFinal_ex(
     EVP_MD_CTX *context,
     unsigned char *digest,
     unsigned int *digest_size )
{
	if( fsfat_test_real_EVP_DigestFinal_ex == NULL )
	{
		fsfat_test_real_EVP_DigestFinal_ex = dlsym(
		                                      RTLD_NEXT,
		                                      "EVP_DigestFinal_ex" );

		if( fsfat_test_real_EVP_DigestFinal_ex == NULL )
		{
			return( 0 );
		}
	}
	if( fsfat_test_evp_digest_should_fail() != 0 )
	{
		return( 0 );
	}
	return( fsfat_test_real_EVP_DigestFinal_ex(
	         context,
	         digest,
	         digest_size ) );
}

#endif /* defined( HAVE_LIBCRYPTO ) && defined( HAVE_OPENSSL_EVP_H ) && defined( HAVE_EVP_MD5 ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( FSFAT_TEST_FUNCTION_HOOKS ) */
