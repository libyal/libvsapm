/*
 * Library debug functions test program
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

#include "vsapm_test_functions.h"
#include "vsapm_test_libbfio.h"
#include "vsapm_test_libcerror.h"
#include "vsapm_test_libvsapm.h"
#include "vsapm_test_macros.h"
#include "vsapm_test_unused.h"

#include "../libvsapm/libvsapm_debug.h"

#if defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

uint8_t vsapm_test_debug_read_offsets_data1[ 16 ] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

/* Tests the libvsapm_debug_print_partition_status_flags function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_debug_print_partition_status_flags(
     void )
{
	FILE *notify_stream      = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	notify_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = libvsapm_notify_set_stream(
	          notify_stream,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invocation of function
	 */
	libvsapm_debug_print_partition_status_flags(
	 0x00000000UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000001UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000002UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000004UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000008UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000010UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000020UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000040UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000100UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000200UL );
	libvsapm_debug_print_partition_status_flags(
	 0x00000400UL );
	libvsapm_debug_print_partition_status_flags(
	 0x40000000UL );
	libvsapm_debug_print_partition_status_flags(
	 0x80000000UL );
	libvsapm_debug_print_partition_status_flags(
	 0xffffffffUL );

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

	fclose(
	 notify_stream );

	notify_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( notify_stream != NULL )
	{
		libvsapm_notify_set_stream(
		 NULL,
		 NULL );

		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Tests the libvsapm_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_debug_print_read_offsets(
     void )
{
	uint8_t buffer[ 8 ];

	FILE *notify_stream              = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	notify_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = libvsapm_notify_set_stream(
	          notify_stream,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsapm_test_open_file_io_handle(
	          &file_io_handle,
	          vsapm_test_debug_read_offsets_data1,
	          16,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	VSAPM_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_debug_print_read_offsets(
	          file_io_handle,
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
	result = libvsapm_debug_print_read_offsets(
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
	result = vsapm_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	fclose(
	 notify_stream );

	notify_stream = NULL;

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
	if( notify_stream != NULL )
	{
		libvsapm_notify_set_stream(
		 NULL,
		 NULL );

		fclose(
		 notify_stream );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	VSAPM_TEST_RUN(
	 "libvsapm_debug_print_partition_status_flags",
	 vsapm_test_debug_print_partition_status_flags );

	VSAPM_TEST_RUN(
	 "libvsapm_debug_print_read_offsets",
	 vsapm_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT ) */
}
