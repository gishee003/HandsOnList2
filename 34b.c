/*
 *****************************************************
Name: 34b.c
Author: Kirti Nigam
Description : Write a program to create a concurrent server.
b. use pthread_create
Date: 23rd September 2025
 *******************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    free(arg); 
    char buffer[BUFFER_SIZE] = {0};

    int n = read(client_socket, buffer, BUFFER_SIZE);
    if (n > 0) {
        printf("Client says: %s\n", buffer);

        char reply[BUFFER_SIZE] = "Hello from concurrent server (thread)!";
        send(client_socket, reply, strlen(reply), 0);
    }

    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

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

    printf("Concurrent server (threads) listening on port %d...\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (new_socket < 0) {
            perror("accept");
            continue;
        }

        int *client_sock = malloc(sizeof(int));
        if (client_sock == NULL) {
            perror("malloc failed");
            close(new_socket);
            continue;
        }
        *client_sock = new_socket;

        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, client_sock) != 0) {
            perror("pthread_create failed");
            free(client_sock);
            close(new_socket);
            continue;
        }

        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}

/*
 ********************************************************
 OUTPUT

( Terminal 1 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./34b
Concurrent server (threads) listening on port 8080...
Client says: Hello from client!
Client says: Hello from client!
Client says: Hello from client!

( Terminal 2 )
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from concurrent server (thread)!
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from concurrent server (thread)!
kirtinigam003@kirtinigam003:~/Desktop/HandsOnList2$ ./33_client
Message from server: Hello from concurrent server (thread)!

 ********************************************************
 */

