#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>

#define PORT "8080"

#define BUFFER_LEN 1024

int main(int argc, char *argv[]) {
        struct addrinfo hints, *res;
        char buffer[BUFFER_LEN] = {0};

        memset(&hints, 0, sizeof(hints));
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_flags = AI_PASSIVE;

        getaddrinfo(NULL, PORT, &hints, &res);

        int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_flags);

        if (sockfd < 0) {
                printf("Error creating socket\n");
                exit(EXIT_FAILURE);
        }

        int socketbind = bind(sockfd, res->ai_addr, res->ai_addrlen);

        if (socketbind < 0) {
                printf("Error binding to socket\n");
                exit(EXIT_FAILURE);
        }

        int list = listen(sockfd, 10);
        if (listen < 0) {
                printf("Listen failed\n");
                close(sockfd);
                exit(EXIT_FAILURE);
        }

        const char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<!DOCTYPE html>"
        "<html><head><title>C Server</title></head>"
        "<body><h1>Hello from localhost in C!</h1></body>"
        "</html>";

        struct sockaddr_storage client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        while(1) {
                printf("Waiting for request\n");
                
                int clientfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_len);

                read(clientfd, buffer, BUFFER_LEN);
                printf("Read request: %s", buffer);

                write(clientfd, http_response, strlen(http_response));

                close(clientfd);
                memset(buffer, 0, BUFFER_LEN);

                sleep(1);
        }
}