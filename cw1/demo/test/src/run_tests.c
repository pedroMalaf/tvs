////////////////////////////////////////////
//
// ISEL - System Virtualization Techniques
// Autumn/Winter 2025/26
//
// Coursework Assignment #1
//

#include "chuta.h"
#include "ftests.h"

///////////////////////////////
// 
// DECLARE ALL FUNCTION TESTS
//
test_function all_function_tests[] = {
	test_add,
	test_sub,
	test_strsize,
	test_add_msg,
	test_sub_msg,
	test_strsize_msg
};

//////////////////////////////
// 
// DECLARE ALL PROGRAM TESTS
//
//prog_function all_program_tests[] = {
//	/* ... */
//};

prog_test all_program_tests[] = {
    { "CatTest", "cat", "../input1.txt", "../expected1.txt" },
    { "GrepTest", "grep TVS", "../input1.txt", "../expected2.txt" },
	{ "SortTest", "sort", "../input1.txt", "../expected3.txt" }
};

////////////////////////
// 
// RUN ALL TESTS
//
// (do not modify, except to add the call to run_stdio_program_tests)
//

#define ARRLEN(arr) (sizeof(arr)/sizeof(arr[0]))

const size_t num_function_tests = ARRLEN(all_function_tests);
const size_t num_program_tests = ARRLEN(all_program_tests);

int main() {
	
	run_function_tests(all_function_tests, num_function_tests, false);
	
	run_stdio_program_tests(all_program_tests, num_program_tests, false);	
	return 0;
}
