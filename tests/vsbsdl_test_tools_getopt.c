/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2023-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "vsbsdl_test_macros.h"
#include "vsbsdl_test_unused.h"

#include "../vsbsdltools/vsbsdltools_getopt.h"

/* The test options used by the tests
 */
static const vsbsdltools_option_t vsbsdl_test_tools_getopt_options1[] =
{
	{ 'o', "offset", "The volume offset in bytes" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source image" },
	{ 'v', NULL, NULL }
};

static const vsbsdltools_option_t vsbsdl_test_tools_getopt_options2[] =
{
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'b', "bravo_long_option_name", "The bravo option" },
	{ 'c', "charlie_long_option_name", "The charlie option" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', NULL, "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'i', NULL, "The india option" },
	{ 'j', NULL, "The juliet option" },
	{ 'k', NULL, "The kilo option" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source image to process" }
};

static const vsbsdltools_option_t vsbsdl_test_tools_getopt_options3[] =
{
	{ 0, "very_long_positional_argument_name_exceeding_prefix", "The positional argument" }
};

/* Tests the vsbsdltools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          4,
	          options_string,
	          16 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	VSBSDL_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "o:h" ),
	          3 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test without options
	 */
	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          0,
	          options_string,
	          16 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSBSDL_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = vsbsdltools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          16 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          4,
	          NULL,
	          16 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          4,
	          options_string,
	          0 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          4,
	          options_string,
	          1 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsbsdltools_getopt_get_options_string(
	          vsbsdl_test_tools_getopt_options1,
	          4,
	          options_string,
	          3 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vsbsdltools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	void *memset_result = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vsbsdltools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vsbsdltools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	vsbsdltools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	vsbsdltools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	vsbsdltools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	vsbsdltools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_seek_offset(
	          file_stream,
	          0,
	          SEEK_SET );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	VSBSDL_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "The quick brown fox",
	          19 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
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
	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_seek_offset(
	          file_stream,
	          0,
	          SEEK_SET );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	VSBSDL_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	VSBSDL_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	VSBSDL_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	VSBSDL_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	VSBSDL_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vsbsdltools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 2048 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vsbsdltools_getopt_usage_fprint(
	 NULL,
	 "vsbsdltest",
	 "Test description",
	 vsbsdl_test_tools_getopt_options1,
	 4 );

	vsbsdltools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 vsbsdl_test_tools_getopt_options1,
	 4 );

	vsbsdltools_getopt_usage_fprint(
	 stdout,
	 "vsbsdltest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing usage information
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_getopt_usage_fprint(
	 file_stream,
	 "vsbsdltest",
	 "Test description",
	 vsbsdl_test_tools_getopt_options1,
	 4 );

	result = file_stream_seek_offset(
	          file_stream,
	          0,
	          SEEK_SET );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	VSBSDL_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "offset",
	                 6 );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing usage information without description and with wrapped options
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_getopt_usage_fprint(
	 file_stream,
	 "vsbsdltest",
	 NULL,
	 vsbsdl_test_tools_getopt_options1,
	 0 );

	vsbsdltools_getopt_usage_fprint(
	 file_stream,
	 "vsbsdltest",
	 "Test description",
	 vsbsdl_test_tools_getopt_options2,
	 14 );

	vsbsdltools_getopt_usage_fprint(
	 file_stream,
	 "vsbsdltest",
	 "Test description",
	 vsbsdl_test_tools_getopt_options3,
	 1 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSBSDL_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSBSDL_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSBSDL_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSBSDL_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSBSDL_TEST_UNREFERENCED_PARAMETER( argc )
	VSBSDL_TEST_UNREFERENCED_PARAMETER( argv )

	VSBSDL_TEST_RUN(
	 "vsbsdltools_getopt_get_options_string",
	 vsbsdl_test_tools_getopt_get_options_string );

	VSBSDL_TEST_RUN(
	 "vsbsdltools_getopt_wrapped_fprint",
	 vsbsdl_test_tools_getopt_wrapped_fprint );

	VSBSDL_TEST_RUN(
	 "vsbsdltools_getopt_usage_fprint",
	 vsbsdl_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
