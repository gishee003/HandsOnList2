/*
 *****************************************************
Name: 34a.c
Author: Kirti Nigam
Description : Write a program to create a concurrent server.
a. use fork
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void sigchld_handler(int signo) {
    (void)signo;
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    signal(SIGCHLD, sigchld_handler);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Concurrent server listening on port %d...\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (new_socket < 0) {
            perror("accept");
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            close(server_fd);
            char buffer[BUFFER_SIZE] = {0};

            read(new_socket, buffer, BUFFER_SIZE);
            printf("Client says: %s\n", buffer);

            char reply[BUFFER_SIZE] = "Hello from concurrent server!";
            send(new_socket, reply, strlen(reply), 0);

            close(new_socket);
            exit(0);
        } else if (pid > 0) {
            close(new_socket);
        } else {
            perror("fork failed");
            close(new_socket);
        }
    }

    close(server_fd);
    return 0;
}

/*
 ********************************************************
 OUTPUT

( Terminal 1 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./34a
Concurrent server listening on port 8080...
Client says: Hello from client!
Client says: Hello from client!
Client says: Hello from client!

( Terminal 2 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from server!
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from server!
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from server!

 ********************************************************
 */
