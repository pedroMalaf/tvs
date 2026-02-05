////////////////////////////////////////////
//
// ISEL - System Virtualization Techniques
// Autumn/Winter 2025/26
//
// Coursework Assignment #1
//

#include "chuta.h"

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

static test_result run_test(test_function tfunc, size_t index);
static test_result run_program_test(prog_test t);

/*
Conceitos importantes :
-> O processo pai nunca chama exit, apenas gerencia os testes
-> O processo filho retorna o state de tests[i]
-> Signal matou o processo filho, nao chega a exit 

Processo pai utiliza:
WIFEXITED(status) true se o filho terminou normalmente com exit
WIFSIGNALED(status) true se o filho foi morto por um sinal de sistema 
*/ 

void run_function_tests(test_function tests[], size_t num_tests, bool stop_at_first_failure) {
    size_t succeeded_tests = 0, executed_tests = 0;

    for (size_t i = 0; i < num_tests; i++) {
        test_result r = run_test(tests[i], i); 
        executed_tests++;

        if (r.status_code == EXIT_SUCCESS) {
            succeeded_tests++;
            printf("Test number %zu: SUCCESS\n", i);
        } 
        else if (r.status_code == EXIT_FAILURE) {
            printf("Test number %zu: ASSERTION_FAILED\n", i);
            if (r.message[0] != '\0') printf("%s", r.message);
            if (stop_at_first_failure) break;
        } 
        else { 
            // código >1 significa terminado por sinal
            printf("Test number %zu: TERMINATED(%d)\n", i, r.status_code);
            if (r.message[0] != '\0') printf("%s", r.message);
            if (stop_at_first_failure) break;
        }
    }

    size_t failed_tests = executed_tests - succeeded_tests;
    printf("\nTotal tests : %zu, Executed Tests: %zu, Succeeded: %zu, Failed: %zu\n",
           num_tests, executed_tests, succeeded_tests, failed_tests);
}

/*
 Função auxiliar run_test
 - Cria processo filho
 - Redireciona stderr do filho para um pipe
 - Corre o teste isoladamente
 - Retorna um test_result com status_code e mensagem capturada
*/
static test_result run_test(test_function tfunc, size_t index) {
    test_result r;
    r.status_code = -1;
    r.message[0] = '\0';

    int pipefd[2];
    pipe(pipefd);

    pid_t pid = fork();

    // *Pid < 0* -> Failed to create process 
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    // *Pid = 0* -> Child Process
    else if (pid == 0) {
        close(pipefd[0]); // closes reading

        dup2(pipefd[1], STDERR_FILENO); // write stderr into pipe
        close(pipefd[1]); // closes write

        tfunc();
        exit(EXIT_SUCCESS);
    } 
    else { // Processo pai
        close(pipefd[1]); // parent only wants to read

        int res = 0;
        waitpid(pid, &res, 0); // wait for child to finish

        char buffer[1024];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer) - 1);
        if (n > 0) buffer[n] = '\0';
        else buffer[0] = '\0';
        close(pipefd[0]);

        if (WIFEXITED(res)) { // true if child terminated normally
            int status = WEXITSTATUS(res); // get exit status
            r.status_code = status;
            snprintf(r.message, sizeof(r.message), "%s", buffer);
        } 
        else if (WIFSIGNALED(res)) { // true if child was ended by signal
            int status = WTERMSIG(res); // get signal number
            r.status_code = status;
            snprintf(r.message, sizeof(r.message), "%s", buffer);
        }
    }

    return r;
}

void run_stdio_program_tests(prog_test tests[], size_t num_tests, bool stop_at_first_failure) {
    size_t succeeded_tests = 0, executed_tests = 0;

    for (size_t i = 0; i < num_tests; i++) {
        test_result r = run_program_test(tests[i]);
        executed_tests++;

        if (r.status_code == 0) {
            printf("Test %s: SUCCESS\n", tests[i].name);
            succeeded_tests++;
        } else if (r.status_code == 1) {
            printf("Test %s: FAILURE\n", tests[i].name);
            printf("Program output:\n%s\n", r.message);
            if (stop_at_first_failure) break;
        } else if (r.status_code >= 100) {
            printf("Test %s: TERMINATED(%d)\n", tests[i].name, r.status_code - 100);
            if (stop_at_first_failure) break;
        }
    }

    size_t failed_tests = executed_tests - succeeded_tests;
    printf("Total tests: %zu, Executed: %zu, Success: %zu, Failed: %zu\n",
           num_tests, executed_tests, succeeded_tests, failed_tests);
}

static test_result run_program_test(prog_test t) {
    test_result result = {0, ""};
    int pipefd[2];
    pipe(pipefd);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    else if (pid == 0) { // filho
        // stdin -> ficheiro de input
        int fd_in = open(t.input_file, O_RDONLY);
        if (fd_in < 0) { perror("open input"); exit(1); }
        dup2(fd_in, STDIN_FILENO);
        close(fd_in);

        // stdout -> pipe
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        // executa o comando
        execlp("/bin/sh", "sh", "-c", t.command, NULL);
        perror("exec failed");
        exit(1);
    }

    else { // pai
        close(pipefd[1]); // só lê

        // lê saída do programa
        ssize_t n = read(pipefd[0], result.message, sizeof(result.message)-1);
        if (n > 0) result.message[n] = '\0';
        else result.message[0] = '\0';
        close(pipefd[0]);

        // espera terminar
        int status;
        waitpid(pid, &status, 0);

        // lê output esperado
        char expected[1024];
        FILE* fexp = fopen(t.expected_file, "r");
        if (!fexp) { perror("open expected"); exit(1); }
        size_t rb = fread(expected, 1, sizeof(expected)-1, fexp);
        expected[rb] = '\0';
        fclose(fexp);

        // decide resultado
        if (WIFEXITED(status)) {
            if (strcmp(result.message, expected) == 0) {
                result.status_code = 0; // SUCCESS
            } else {
                result.status_code = 1; // FAILURE
            }
        } else if (WIFSIGNALED(status)) {
            result.status_code = 100 + WTERMSIG(status); // TERMINATED
        }
    }

    return result;
}
