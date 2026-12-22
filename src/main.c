#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
static const char HEADER_END[] = "\r\n\r\n";
enum { BUF_SIZE = 8192 };

static const char response[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 13\r\n"
    "\r\n"
    "Hello, world!";

int main(int argc, char *argv[]) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // int opt = 1;
    // setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof opt);

    struct sockaddr_in address = {0};
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(server_fd, (struct sockaddr *)&address, sizeof address) < 0) {
        perror("bind");
        exit(1);
    }

    if(listen(server_fd, 10) < 0) {
        perror("listen");
        exit(1);
    }
    printf("Listening on port %d\n", PORT);

    for(;;) {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof client_addr;
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof ip);
        printf("Conneted: %s:%d\n", ip, ntohs(client_addr.sin_port));

        char buf[BUF_SIZE];
        ssize_t n;
        while((n = recv(client_fd, buf, sizeof buf, 0)) > 0) {
            fwrite(buf, 1, n, stdout);
            send(client_fd, response, sizeof response - 1, 0);
        }

        printf("Disconnected\n");
        close(client_fd);
    }
}

