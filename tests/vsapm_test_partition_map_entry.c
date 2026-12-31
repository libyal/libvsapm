/*
 * Library partition_map_entry type test program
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsapm_test_functions.h"
#include "vsapm_test_libbfio.h"
#include "vsapm_test_libcerror.h"
#include "vsapm_test_libvsapm.h"
#include "vsapm_test_macros.h"
#include "vsapm_test_memory.h"
#include "vsapm_test_unused.h"

#include "../libvsapm/libvsapm_partition_map_entry.h"

uint8_t vsapm_test_partition_map_entry_data1[ 512 ] = {
	0x50, 0x4d, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x42, 0x00, 0x00, 0x01, 0xbe,
	0x4d, 0x79, 0x48, 0x46, 0x53, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x41, 0x70, 0x70, 0x6c, 0x65, 0x5f, 0x48, 0x46, 0x53, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xbe, 0x00, 0x00, 0x00, 0x7f, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT )

/* Tests the libvsapm_partition_map_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_initialize(
     void )
{
	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	int result                                          = 0;

#if defined( HAVE_VSAPM_TEST_MEMORY )
	int number_of_malloc_fail_tests                     = 1;
	int number_of_memset_fail_tests                     = 1;
	int test_number                                     = 0;
#endif

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_initialize(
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

	partition_map_entry = (libvsapm_partition_map_entry_t *) 0x12345678UL;

	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	partition_map_entry = NULL;

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSAPM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvsapm_partition_map_entry_initialize with malloc failing
		 */
		vsapm_test_malloc_attempts_before_fail = test_number;

		result = libvsapm_partition_map_entry_initialize(
		          &partition_map_entry,
		          &error );

		if( vsapm_test_malloc_attempts_before_fail != -1 )
		{
			vsapm_test_malloc_attempts_before_fail = -1;

			if( partition_map_entry != NULL )
			{
				libvsapm_partition_map_entry_free(
				 &partition_map_entry,
				 NULL );
			}
		}
		else
		{
			VSAPM_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSAPM_TEST_ASSERT_IS_NULL(
			 "partition_map_entry",
			 partition_map_entry );

			VSAPM_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libvsapm_partition_map_entry_initialize with memset failing
		 */
		vsapm_test_memset_attempts_before_fail = test_number;

		result = libvsapm_partition_map_entry_initialize(
		          &partition_map_entry,
		          &error );

		if( vsapm_test_memset_attempts_before_fail != -1 )
		{
			vsapm_test_memset_attempts_before_fail = -1;

			if( partition_map_entry != NULL )
			{
				libvsapm_partition_map_entry_free(
				 &partition_map_entry,
				 NULL );
			}
		}
		else
		{
			VSAPM_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSAPM_TEST_ASSERT_IS_NULL(
			 "partition_map_entry",
			 partition_map_entry );

			VSAPM_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSAPM_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_free function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_read_data(
     void )
{
	uint8_t invalid_data[ 512 ];

	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	void *memcpy_result                                 = NULL;
	void *memset_result                                 = NULL;
	int result                                          = 0;

#if defined( HAVE_DEBUG_OUTPUT )
	FILE *notify_stream                                 = NULL;
#endif

#if defined( HAVE_VSAPM_TEST_MEMORY )
	int number_of_memcpy_fail_tests                     = 2;
	int test_number                                     = 0;
#endif

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_DEBUG_OUTPUT )
	/* Test regular cases with verbose debug output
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

	libvsapm_notify_set_verbose(
	 1 );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	libvsapm_notify_set_verbose(
	 0 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_read_data(
	          NULL,
	          vsapm_test_partition_map_entry_data1,
	          512,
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

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          NULL,
	          512,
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

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          (size_t) SSIZE_MAX + 1,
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

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          0,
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

	/* Test with non-NUL-terminated name (length >= 32)
	 */
	memcpy_result = memory_copy(
	                 invalid_data,
	                 vsapm_test_partition_map_entry_data1,
	                 512 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	memset_result = memory_set(
	                 &( invalid_data[ 16 ] ),
	                 'A',
	                 32 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          invalid_data,
	          512,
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

	/* Test with empty type (length == 0)
	 */
	memcpy_result = memory_copy(
	                 invalid_data,
	                 vsapm_test_partition_map_entry_data1,
	                 512 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	invalid_data[ 48 ] = 0;

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          invalid_data,
	          512,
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

	/* Test with non-NUL-terminated type (length >= 32)
	 */
	memset_result = memory_set(
	                 &( invalid_data[ 48 ] ),
	                 'B',
	                 32 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          invalid_data,
	          512,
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

#if defined( HAVE_VSAPM_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libvsapm_partition_map_entry_read_data with memcpy failing
		 */
		vsapm_test_memcpy_attempts_before_fail = test_number;

		result = libvsapm_partition_map_entry_read_data(
		          partition_map_entry,
		          vsapm_test_partition_map_entry_data1,
		          512,
		          &error );

		if( vsapm_test_memcpy_attempts_before_fail != -1 )
		{
			vsapm_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSAPM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
#if defined( HAVE_DEBUG_OUTPUT )
	if( notify_stream != NULL )
	{
		libvsapm_notify_set_verbose(
		 0 );
		libvsapm_notify_set_stream(
		 NULL,
		 NULL );

		fclose(
		 notify_stream );
	}
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_read_file_io_handle(
     void )
{
	uint8_t invalid_data[ 512 ];

	libbfio_handle_t *file_io_handle                    = NULL;
	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	void *memset_result                                 = NULL;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize file IO handle
	 */
	result = vsapm_test_open_file_io_handle(
	          &file_io_handle,
	          vsapm_test_partition_map_entry_data1,
	          512,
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

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_read_file_io_handle(
	          partition_map_entry,
	          file_io_handle,
	          0,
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
	result = libvsapm_partition_map_entry_read_file_io_handle(
	          NULL,
	          file_io_handle,
	          0,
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

	result = libvsapm_partition_map_entry_read_file_io_handle(
	          partition_map_entry,
	          NULL,
	          0,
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

	/* Clean up file IO handle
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

	/* Test data too small
	 */
	result = vsapm_test_open_file_io_handle(
	          &file_io_handle,
	          vsapm_test_partition_map_entry_data1,
	          512 - 1,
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

	result = libvsapm_partition_map_entry_read_file_io_handle(
	          partition_map_entry,
	          file_io_handle,
	          0,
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

	/* Test invalid partition map entry data
	 */
	memset_result = memory_set(
	                 invalid_data,
	                 0,
	                 512 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = vsapm_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          512,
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

	result = libvsapm_partition_map_entry_read_file_io_handle(
	          partition_map_entry,
	          file_io_handle,
	          0,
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

	/* Clean up
	 */
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_get_sector_number function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_get_sector_number(
     void )
{
	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	uint32_t sector_number                              = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_get_sector_number(
	          partition_map_entry,
	          &sector_number,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_EQUAL_UINT32(
	 "sector_number",
	 sector_number,
	 0x42 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_get_sector_number(
	          NULL,
	          &sector_number,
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

	result = libvsapm_partition_map_entry_get_sector_number(
	          partition_map_entry,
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
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_get_number_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_get_number_of_sectors(
     void )
{
	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	uint32_t number_of_sectors                          = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_get_number_of_sectors(
	          partition_map_entry,
	          &number_of_sectors,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_sectors",
	 number_of_sectors,
	 0x1be );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_get_number_of_sectors(
	          NULL,
	          &number_of_sectors,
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

	result = libvsapm_partition_map_entry_get_number_of_sectors(
	          partition_map_entry,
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
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_get_name_string function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_get_name_string(
     void )
{
	char string[ 32 ];

	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          string,
	          32,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "MyHFS",
	          6 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_get_name_string(
	          NULL,
	          string,
	          32,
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

	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          NULL,
	          32,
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

	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          string,
	          0,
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

	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          string,
	          5,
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

	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          string,
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_VSAPM_TEST_MEMORY )

	/* Test libvsapm_partition_map_entry_get_name_string with memcpy failing
	 */
	vsapm_test_memcpy_attempts_before_fail = 0;

	result = libvsapm_partition_map_entry_get_name_string(
	          partition_map_entry,
	          string,
	          32,
	          &error );

	if( vsapm_test_memcpy_attempts_before_fail != -1 )
	{
		vsapm_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSAPM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_get_type_string function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_get_type_string(
     void )
{
	char string[ 32 ];

	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          string,
	          32,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "Apple_HFS",
	          10 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_get_type_string(
	          NULL,
	          string,
	          32,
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

	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          NULL,
	          32,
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

	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          string,
	          0,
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

	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          string,
	          9,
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

	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          string,
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_VSAPM_TEST_MEMORY )

	/* Test libvsapm_partition_map_entry_get_type_string with memcpy failing
	 */
	vsapm_test_memcpy_attempts_before_fail = 0;

	result = libvsapm_partition_map_entry_get_type_string(
	          partition_map_entry,
	          string,
	          32,
	          &error );

	if( vsapm_test_memcpy_attempts_before_fail != -1 )
	{
		vsapm_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSAPM_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsapm_partition_map_entry_get_status_flags function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_partition_map_entry_get_status_flags(
     void )
{
	libcerror_error_t *error                            = NULL;
	libvsapm_partition_map_entry_t *partition_map_entry = NULL;
	uint32_t status_flags                               = 0;
	int result                                          = 0;

	/* Initialize test
	 */
	result = libvsapm_partition_map_entry_initialize(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "partition_map_entry",
	 partition_map_entry );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsapm_partition_map_entry_read_data(
	          partition_map_entry,
	          vsapm_test_partition_map_entry_data1,
	          512,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsapm_partition_map_entry_get_status_flags(
	          partition_map_entry,
	          &status_flags,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_EQUAL_UINT32(
	 "status_flags",
	 status_flags,
	 0x7f );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsapm_partition_map_entry_get_status_flags(
	          NULL,
	          &status_flags,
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

	result = libvsapm_partition_map_entry_get_status_flags(
	          partition_map_entry,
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
	result = libvsapm_partition_map_entry_free(
	          &partition_map_entry,
	          &error );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_IS_NULL(
	 "partition_map_entry",
	 partition_map_entry );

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
	if( partition_map_entry != NULL )
	{
		libvsapm_partition_map_entry_free(
		 &partition_map_entry,
		 NULL );
	}
	return( 0 );
}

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

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_initialize",
	 vsapm_test_partition_map_entry_initialize );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_free",
	 vsapm_test_partition_map_entry_free );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_read_data",
	 vsapm_test_partition_map_entry_read_data );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_read_file_io_handle",
	 vsapm_test_partition_map_entry_read_file_io_handle );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_get_sector_number",
	 vsapm_test_partition_map_entry_get_sector_number );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_get_number_of_sectors",
	 vsapm_test_partition_map_entry_get_number_of_sectors );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_get_name_string",
	 vsapm_test_partition_map_entry_get_name_string );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_get_type_string",
	 vsapm_test_partition_map_entry_get_type_string );

	VSAPM_TEST_RUN(
	 "libvsapm_partition_map_entry_get_status_flags",
	 vsapm_test_partition_map_entry_get_status_flags );

#endif /* defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSAPM_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

