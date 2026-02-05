#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <pwd.h>
#include <signal.h>
#include <errno.h>

#define MAX_BUFFER 256
#define SCRIPTS_DIR "/opt/isel/tvs/bin"
#define SD_LISTEN_FDS_START 3

// Environment variables so bash can track commands on console
char *const DAEMON_ENV[] = {
    "PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin",
    NULL
};


int main() {
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, 0) == -1) {
        perror("[tvschatd] Failed to install SIGCHLD handler");
        exit(EXIT_FAILURE);
    }

    // Socket Activation
    const char *pid_env = getenv("LISTEN_PID");
    const char *fds_env = getenv("LISTEN_FDS");
    
    if (!pid_env || !fds_env) {
        fprintf(stderr, "[tvschatd] AVISO: Não parece ter sido iniciado via Socket Activation.\n");
        fprintf(stderr, "[tvschatd] Assumindo execução de teste ou manual. O FD %d pode não estar pronto.\n", SD_LISTEN_FDS_START);
    }

    int listen_fd = SD_LISTEN_FDS_START;

    fprintf(stdout, "[tvschatd] Service started via socket activation. Listening on FD %d.\n", listen_fd);

    // Connections
    while (1) {
        int client_fd = accept(listen_fd, NULL, NULL);
        if (client_fd < 0) {
            if (errno == EINTR) continue; 
            perror("[tvschatd] Accept failed");
            continue; 
        }

        pid_t pid = fork();
        
        if (pid < 0) {
            perror("[tvschatd] Fork failed");
            close(client_fd);
            continue;
        }

        if (pid == 0) {
            // Process son doesn't need to listen
            close(listen_fd); 

            char buffer[MAX_BUFFER];
            memset(buffer, 0, MAX_BUFFER);

            // Read client
            ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
            if (bytes_read <= 0) {
                close(client_fd);
                exit(EXIT_FAILURE);
            }

            buffer[strcspn(buffer, "\n")] = 0;

            char *command = strtok(buffer, " ");
            char *arg = strtok(NULL, " ");
            
            char *script_name = NULL;

            if (command && strcmp(command, "run") == 0) {
                script_name = "tvschat-run.sh";
            } else if (command && strcmp(command, "stop") == 0) {
                script_name = "tvschat-stop.sh";
            } else if (command && strcmp(command, "status") == 0) {
                script_name = "tvschat-status.sh";
            } else {
                const char *msg = "Unknown command\n";
                write(client_fd, msg, strlen(msg));
                close(client_fd);
                exit(EXIT_FAILURE);
            }

            char script_path[MAX_BUFFER];
            snprintf(script_path, sizeof(script_path), "%s/%s", SCRIPTS_DIR, script_name);

            char *exec_argv[] = { script_path, arg, NULL };

            dup2(client_fd, STDOUT_FILENO);
            dup2(client_fd, STDERR_FILENO);

            execve(script_path, exec_argv, DAEMON_ENV);

            perror("[tvschatd] execve failed");
            exit(EXIT_FAILURE);
        }

        close(client_fd);
    }

    return 0;
}
