/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsapm_test_function_hooks.h"
#include "vsapm_test_libcerror.h"
#include "vsapm_test_macros.h"
#include "vsapm_test_unused.h"

#include "../vsapmtools/vsapmtools_output.h"

/* Tests the vsapmtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS )
	int test_number          = 0;
#endif

	/* Test regular cases
	 */
	result = vsapmtools_output_initialize(
	          _IONBF,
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
	result = vsapmtools_output_initialize(
	          -1,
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

#if defined( HAVE_VSAPM_TEST_FUNCTION_HOOKS )

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		/* Test vsapmtools_output_initialize with setvbuf failing
		 */
		vsapm_test_setvbuf_attempts_before_fail = test_number;

		result = vsapmtools_output_initialize(
		          _IONBF,
		          &error );

		if( vsapm_test_setvbuf_attempts_before_fail != -1 )
		{
			vsapm_test_setvbuf_attempts_before_fail = -1;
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
	}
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

/* Tests the vsapmtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	/* Test error cases
	 */
	vsapmtools_output_copyright_fprint(
	 NULL );

	/* Test regular cases
	 */
	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_output_copyright_fprint(
	 file_stream );

	rewind(
	 file_stream );

	read_count = fread(
	              buffer,
	              1,
	              sizeof( buffer ),
	              file_stream );

	VSAPM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	fclose(
	 file_stream );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vsapmtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	vsapmtools_output_version_fprint(
	 NULL,
	 "vsapmtest" );

	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_output_version_fprint(
	 file_stream,
	 NULL );

	/* Test regular cases
	 */
	vsapmtools_output_version_fprint(
	 file_stream,
	 "vsapmtest" );

	rewind(
	 file_stream );

	read_count = fread(
	              buffer,
	              1,
	              sizeof( buffer ),
	              file_stream );

	VSAPM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vsapmtest",
	          9 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fclose(
	 file_stream );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vsapmtools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_output_version_detailed_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 */
	vsapmtools_output_version_detailed_fprint(
	 NULL,
	 "vsapmtest" );

	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_output_version_detailed_fprint(
	 file_stream,
	 NULL );

	/* Test regular cases
	 */
	vsapmtools_output_version_detailed_fprint(
	 file_stream,
	 "vsapmtest" );

	rewind(
	 file_stream );

	read_count = fread(
	              buffer,
	              1,
	              sizeof( buffer ),
	              file_stream );

	VSAPM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "vsapmtest",
	          9 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fclose(
	 file_stream );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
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
	 "vsapmtools_output_initialize",
	 vsapm_test_tools_output_initialize );

	VSAPM_TEST_RUN(
	 "vsapmtools_output_copyright_fprint",
	 vsapm_test_tools_output_copyright_fprint );

	VSAPM_TEST_RUN(
	 "vsapmtools_output_version_fprint",
	 vsapm_test_tools_output_version_fprint );

	VSAPM_TEST_RUN(
	 "vsapmtools_output_version_detailed_fprint",
	 vsapm_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
