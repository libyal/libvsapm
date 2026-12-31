/*
 * Tools getopt functions test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsapm_test_macros.h"
#include "vsapm_test_unused.h"

#include "../vsapmtools/vsapmtools_getopt.h"

static const vsapmtools_option_t vsapm_test_tools_getopt_options1[] = {
	{ 'b', "bytes_per_sector", "specify the number of bytes per sector" },
	{ 'h', NULL, "shows this help" },
	{ 0, "source", "the source image" },
	{ 'v', NULL, NULL }
};

static const vsapmtools_option_t vsapm_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'b', "bravo_long_option_name", "The bravo option" },
	{ 'c', "charlie_long_option_name", "The charlie option" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'h', NULL, "Shows this help" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 'x', NULL, "Extra option one" },
	{ 'y', NULL, "Extra option two" },
	{ 'z', NULL, "Extra option three" },
	{ 0, "source_image_with_very_long_name_for_line_wrapping", "The source image to process" }
};

/* Tests the vsapmtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          options_string,
	          16 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VSAPM_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "b:h" ),
	          3 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          0,
	          options_string,
	          16 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSAPM_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vsapmtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          NULL,
	          16 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          options_string,
	          0 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          options_string,
	          1 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          options_string,
	          2 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsapmtools_getopt_get_options_string(
	          vsapm_test_tools_getopt_options1,
	          4,
	          options_string,
	          3 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vsapmtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream      = NULL;
	size_t character_index = 0;
	size_t read_count      = 0;
	int number_of_lines    = 0;
	int result             = 0;

	/* Test error cases
	 */
	vsapmtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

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
	          "The quick brown fox",
	          19 );

	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( character_index = 0;
	     character_index < read_count;
	     character_index++ )
	{
		if( buffer[ character_index ] == '\n' )
		{
			number_of_lines++;
		}
	}
	VSAPM_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	fclose(
	 file_stream );

	file_stream = NULL;

	/* Test wrapping text with indentation and embedded newline
	 */
	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown\nfox jumps over the lazy dog",
	 43 );

	vsapmtools_getopt_wrapped_fprint(
	 file_stream,
	 10,
	 0,
	 "",
	 "superlongsingleword next",
	 24 );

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

/* Tests the vsapmtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsapm_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;

	/* Test error cases
	 */
	vsapmtools_getopt_usage_fprint(
	 NULL,
	 "vsapmtest",
	 "Test description",
	 vsapm_test_tools_getopt_options1,
	 4 );

	file_stream = tmpfile();

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsapmtools_getopt_usage_fprint(
	 file_stream,
	 NULL,
	 "Test description",
	 vsapm_test_tools_getopt_options1,
	 4 );

	vsapmtools_getopt_usage_fprint(
	 file_stream,
	 "vsapmtest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information
	 */
	vsapmtools_getopt_usage_fprint(
	 file_stream,
	 "vsapmtest",
	 "Test description",
	 vsapm_test_tools_getopt_options1,
	 4 );

	rewind(
	 file_stream );

	read_count = fread(
	              buffer,
	              1,
	              sizeof( buffer ) - 1,
	              file_stream );

	VSAPM_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "bytes_per_sector",
	                 16 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	VSAPM_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	/* Test without description and with long wrapping options
	 */
	vsapmtools_getopt_usage_fprint(
	 file_stream,
	 "vsapmtest",
	 NULL,
	 vsapm_test_tools_getopt_options1,
	 0 );

	vsapmtools_getopt_usage_fprint(
	 file_stream,
	 "vsapmtest",
	 "Test description",
	 vsapm_test_tools_getopt_options2,
	 (int) ( sizeof( vsapm_test_tools_getopt_options2 ) / sizeof( vsapmtools_option_t ) ) );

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
	 "vsapmtools_getopt_get_options_string",
	 vsapm_test_tools_getopt_get_options_string );

	VSAPM_TEST_RUN(
	 "vsapmtools_getopt_wrapped_fprint",
	 vsapm_test_tools_getopt_wrapped_fprint );

	VSAPM_TEST_RUN(
	 "vsapmtools_getopt_usage_fprint",
	 vsapm_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
