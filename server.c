#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void *handle_client(void *socket_desc)
{
    int new_socket = *(int *)socket_desc;

    char buffer[BUFFER_SIZE];

    int bytes = read(new_socket, buffer, BUFFER_SIZE);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';

        printf("Client Message: %s\n", buffer);
    }

    close(new_socket);

    free(socket_desc);

    pthread_exit(NULL);
}

int main()
{
    int server_fd;

    struct sockaddr_in address;

    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd,
             (struct sockaddr *)&address,
             sizeof(address)) < 0)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Multi Client TCP Server Running...\n");

    while (1)
    {
        int *new_socket = malloc(sizeof(int));

        *new_socket = accept(server_fd,
                             (struct sockaddr *)&address,
                             (socklen_t *)&addrlen);

        if (*new_socket < 0)
        {
            perror("Accept failed");
            free(new_socket);
            continue;
        }

        pthread_t thread_id;

        if (pthread_create(&thread_id,
                           NULL,
                           handle_client,
                           (void *)new_socket) < 0)
        {
            perror("Thread creation failed");
            free(new_socket);
        }

        pthread_detach(thread_id);
    }

    close(server_fd);

    return 0;
}
