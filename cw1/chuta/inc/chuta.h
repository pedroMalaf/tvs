////////////////////////////////////////////
//
// ISEL - System Virtualization Techniques
// Autumn/Winter 2025/26
//
// Coursework Assignment #1
//

#ifndef CHUTA_H
#define CHUTA_H

#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdio.h>


#define CH_ASSERT(test_expression) \
	do { if (!(test_expression)) { exit(EXIT_FAILURE); } } while (0)


#define CH_ASSERT_MSG(test_expression, error_msg) \
    do { \
        if (!(test_expression)) { \
            fprintf(stderr, "Assertion failed: %s\nMessage: %s\nFile: %s, Line: %d\n", \
                    #test_expression, error_msg, __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)

typedef void (*test_function)();

typedef struct {
    int status_code;    // 0 = success, 1 = fail, >1 = signal
    char message[1024]; // captured stderr output
} test_result;

typedef struct{
    const char* name;       // nome do teste
    const char* command;    // comando para executar
    const char* input_file; // ficheiro de input
    const char* expected_file; // ficheiro com output esperado
} prog_test;

void run_function_tests(test_function tests[], size_t num_tests, bool stop_at_first_failure);
void run_stdio_program_tests(prog_test tests[], size_t num_tests, bool stop_at_first_failure);

#endif // CHUTA_H
