/*
 * Library notification functions test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsapm_test_function_hooks.h"
#include "vsapm_test_libcerror.h"
#include "vsapm_test_libvsapm.h"
#include "vsapm_test_macros.h"
#include "vsapm_test_unused.h"

/* Tests the libvsapm_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libvsapm_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libvsapm_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsapm_notify_set_stream(
	          NULL,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libvsapm_notify_stream_open(
	          "notify_stream.log",
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsapm_test_fclose_attempts_before_fail = 0;

	result = libvsapm_notify_set_stream(
	          NULL,
	          &error );

	if( vsapm_test_fclose_attempts_before_fail != -1 )
	{
		vsapm_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		VSAPM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSAPM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libvsapm_notify_stream_close(
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsapm_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsapm_notify_stream_open(
	          "notify_stream.log",
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsapm_notify_stream_open(
	          NULL,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libvsapm_notify_stream_close(
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSAPM_TEST_ASSERT_IS_NULL(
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

/* Tests the libvsapm_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsapm_notify_stream_close(
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS )
	/* Test error cases
	 */
	result = libvsapm_notify_stream_open(
	          "notify_stream.log",
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsapm_test_fclose_attempts_before_fail = 0;

	result = libvsapm_notify_stream_close(
	          &error );

	if( vsapm_test_fclose_attempts_before_fail != -1 )
	{
		vsapm_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		VSAPM_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSAPM_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libvsapm_notify_stream_close(
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSAPM_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSAPM_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSAPM_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSAPM_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSAPM_TEST_UNREFERENCED_PARAMETER( argc )
	VSAPM_TEST_UNREFERENCED_PARAMETER( argv )

	VSAPM_TEST_RUN(
	 "libvsapm_notify_set_verbose",
	 vsapm_test_notify_set_verbose );

	VSAPM_TEST_RUN(
	 "libvsapm_notify_set_stream",
	 vsapm_test_notify_set_stream );

	VSAPM_TEST_RUN(
	 "libvsapm_notify_stream_open",
	 vsapm_test_notify_stream_open );

	VSAPM_TEST_RUN(
	 "libvsapm_notify_stream_close",
	 vsapm_test_notify_stream_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

