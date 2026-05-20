#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(void) {

  int server_fd, client_fd;
  struct sockaddr_in address;
  int opt = 1;
  socklen_t addrlen = sizeof(address);
  char buffer[BUFFER_SIZE] = {0};

  //1. Creating socket file descriptor (IPv4, TCP)
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }
  
  //2. Set socket options to reuse port instantly on restart
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // Define the server address architecture
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;     // Listen on all network interfaces
  address.sin_port = htons(PORT);           // Host-to-Network Short (endianness conversion)

  // 3. Bind the socket to the port
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Bind failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }
  
  // 4. Start listening for incoming connections
  if (listen(server_fd, 10) < 0) {
    perror("Listen failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  fprintf(stdout,"[*] Http Server running on port %d...\n", PORT);

  // 5. Accept an incoming connection (This blocks until a client connects)
  if ((client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen)) <0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // 6. Reading the incoming request
  ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE -1);
  if (bytes_read > 0) {
    buffer[bytes_read] = '\0';          // Null-terminate the raw string 
    fprintf(stdout,"\n---- Received HTTP Request ----\n%s\n--------------------------\n", buffer);
  }

  // 7. Send a bare-minimum, raw HTTP/1.1 response
  char *http_response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 13\r\n"
    "Connection: close\r\n"
    "\r\n"
    "Hello from C!\n";

  write(client_fd, http_response, strlen(http_response));
  fprintf(stdout,"[*] Response sent to client.\n");

  // 8. Clean up
  close(client_fd);
  close(server_fd);

  return 0;
}
