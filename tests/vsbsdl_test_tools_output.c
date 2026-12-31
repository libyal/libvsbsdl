/*
 * Tools output functions test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsbsdl_test_function_hooks.h"
#include "vsbsdl_test_libcerror.h"
#include "vsbsdl_test_macros.h"
#include "vsbsdl_test_unused.h"

#include "../vsbsdltools/vsbsdltools_output.h"

/* Tests the vsbsdltools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	int result                       = 0;

#if defined( HAVE_VSBSDL_TEST_FUNCTION_HOOKS )
	int number_of_setvbuf_fail_tests = 2;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = vsbsdltools_output_initialize(
	          _IOFBF,
	          &error );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSBSDL_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsbsdltools_output_initialize(
	          _IOLBF,
	          &error );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSBSDL_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsbsdltools_output_initialize(
	          _IONBF,
	          &error );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSBSDL_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = vsbsdltools_output_initialize(
	          -1,
	          &error );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSBSDL_TEST_FUNCTION_HOOKS )
	for( test_number = 0;
	     test_number < number_of_setvbuf_fail_tests;
	     test_number++ )
	{
		/* Test vsbsdltools_output_initialize with setvbuf failing
		 */
		vsbsdl_test_setvbuf_attempts_before_fail = test_number;

		result = vsbsdltools_output_initialize(
		          _IONBF,
		          &error );

		if( vsbsdl_test_setvbuf_attempts_before_fail != -1 )
		{
			vsbsdl_test_setvbuf_attempts_before_fail = -1;
		}
		else
		{
			VSBSDL_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSBSDL_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSBSDL_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the vsbsdltools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vsbsdltools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_output_copyright_fprint(
	 file_stream );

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

/* Tests the vsbsdltools_output_version_fprint and vsbsdltools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vsbsdl_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	vsbsdltools_output_version_fprint(
	 NULL,
	 "vsbsdltest" );

	vsbsdltools_output_version_fprint(
	 stdout,
	 NULL );

	vsbsdltools_output_version_detailed_fprint(
	 NULL,
	 "vsbsdltest" );

	vsbsdltools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_output_version_fprint(
	 file_stream,
	 "vsbsdltest" );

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
	          "vsbsdltest",
	          10 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = tmpfile();

	VSBSDL_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsbsdltools_output_version_detailed_fprint(
	 file_stream,
	 "vsbsdltest" );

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
	          "vsbsdltest",
	          10 );

	VSBSDL_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	 "vsbsdltools_output_initialize",
	 vsbsdl_test_tools_output_initialize );

	VSBSDL_TEST_RUN(
	 "vsbsdltools_output_copyright_fprint",
	 vsbsdl_test_tools_output_copyright_fprint );

	VSBSDL_TEST_RUN(
	 "vsbsdltools_output_version_fprint",
	 vsbsdl_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
