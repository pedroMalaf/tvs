#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKET_PATH "/run/isel/tvschat/request"

int main(int argc, char *argv[]) {
    close(0); 
    
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command> [args...]\n", argv[0]);
        return 1;
    }
    
    // Request format
    char request[256] = "";
    for (int i = 1; i < argc; i++) {
        strcat(request, argv[i]);
        if (i < argc - 1) strcat(request, " ");
    }
    strcat(request, "\n");

    // Socket connection
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("Socket error");
        return 1;
    }

    struct sockaddr_un addr = {.sun_family = AF_UNIX};
    strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        fprintf(stderr, "Failed to connect to tvschatd (Is the service running?)\n");
        return 1;
    }

    // Request
    if (write(fd, request, strlen(request)) == -1) {
        perror("Write error");
        close(fd);
        return 1;
    }

    // Loop's active untill the server closes the connection
    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer); 
    }

    close(fd);
    return 0;
}