/*
    server.c — Basic HTTP Server (Skeleton for Person A)

    Person A focuses ONLY on:
    - setting up sockets
    - accepting client connections
    - receiving raw HTTP requests
    - calling Person B’s parser
    - sending back a response
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>         // close()
#include <arpa/inet.h>      // sockaddr_in, inet_ntoa()
#include <sys/socket.h>     // socket(), bind(), listen(), accept()

#include "http_parser.h"    // (Person B will provide this header)

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    // 1. Parse command-line argument for port number
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int port = atoi(argv[1]);

    // 2. Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // 3. Configure server address (IPv4, INADDR_ANY, port)
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // 4. Bind socket to the port
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 5. Mark socket as passive with listen()
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server running on port %d...\n", port);

    // 6. Main server loop
    while (1) {
        // 6a. Accept a client connection (new socket)
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // 6b. Receive raw HTTP request into a buffer
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        if (received <= 0) {
            perror("recv");
            close(client_fd);
            continue;
        }

        // 6c. Call Person B’s parser
        struct http_request req = parse_http_request(buffer);

        // 6d. Based on req.path or req.method, decide what to return
        //     (for now, always send "Hello, World!" as plain text)
        const char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 13\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Hello, World!";

        // 6e. Send HTTP response to client
        send(client_fd, response, strlen(response), 0);

        // 6f. Close client socket
        free_http_request(&req);   // clean up memory allocated by parser
        close(client_fd);
    }

    // 7. Close the server socket (if loop ends)
    close(server_fd);
    return 0;
}
