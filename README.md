### Compilation
Compile the codebase using gcc:
```bash
gcc server.c -o server

```
### Running the Server
Execute the compiled binary:
```bash
./server

```
Once running, the server will sit in a blocking state, actively monitoring incoming traffic on port 8080.
### Testing the Endpoint
Open a separate terminal window and interact with the server using curl:
```bash
curl -v [http://127.0.0.1:8080](http://127.0.0.1:8080)

```
Alternatively, you can visit http://localhost:8080 inside any web browser. Your server terminal will print out the raw HTTP request headers received from the client.
## Next Milestones
 * [ ] Implement an infinite while(1) event loop to support sequential multi-client handling.
 * [ ] Parse individual incoming HTTP request lines using manual pointer manipulation (strstr/strtok).
 * [ ] Dynamically stream static local assets (like an index.html file) using safe string bounding techniques.
   """
with open("README.md", "w") as f:
f.write(readme_content)
print("Successfully generated README.md")
```
Your Markdown file is ready
[file-tag: code-generated-file-0-1779270552212424533]

Here is a clean, professional `README.md` file designed for your project repository. It outlines exactly how the server operates under the hood without unnecessary fluff, keeping a clean technical focus:

```markdown
# Custom HTTP Server in C

A minimalist, high-performance HTTP/1.1 server built entirely from scratch in C using standard POSIX sockets. This project bypasses high-level abstractions to explore network programming, manual memory management, and raw string parsing under the hood.

## Features

- **Pure C implementation:** Zero external dependencies; relies strictly on Linux system calls.
- **POSIX Sockets:** Implements the complete server lifecycle (`socket`, `setsockopt`, `bind`, `listen`, `accept`).
- **Low-Level Parsing:** Handles raw network byte streams and explicitly constructs HTTP response headers.
- **Instant Port Reclamation:** Configured with `SO_REUSEADDR` to bypass lingering `TIME_WAIT` locks during testing.

## System Architecture

The server adheres to the standard UNIX network socket lifecycle:
1. `socket()` - Allocates an IPv4 TCP network endpoint.
2. `setsockopt()` - Enables port reuse for rapid local deployment.
3. `bind()` - Assigns the socket to port `8080` (across all network interfaces using `INADDR_ANY`).
4. `listen()` - Moves the socket into a passive state with an execution backlog queue.
5. `accept()` - Blocks until a client connects, spawning a dedicated client file descriptor.
6. `read()` & `write()` - Manages raw string communication over the wire.
7. `close()` - Explicitly releases system resources to prevent leaks.

## Getting Started

### Prerequisites

You need a Linux-based environment (or WSL) with a C compiler installed.

```bash
sudo apt update
sudo apt install build-essential

```
### Compilation
Compile the codebase using gcc:
```bash
gcc server.c -o server

```
### Running the Server
Execute the compiled binary:
```bash
./server

```
Once running, the server will sit in a blocking state, actively monitoring incoming traffic on port 8080.
### Testing the Endpoint
Open a separate terminal window and interact with the server using curl:
```bash
curl -v [http://127.0.0.1:8080](http://127.0.0.1:8080)

```
Alternatively, you can visit http://localhost:8080 inside any web browser. Your server terminal will print out the raw HTTP request headers received from the client.
## Next Milestones
 * [ ] Implement an infinite while(1) event loop to support sequential multi-client handling.
 * [ ] Parse individual incoming HTTP request lines using manual pointer manipulation (strstr/strtok).
 * [ ] Dynamically stream static local assets (like an index.html file) using safe string bounding techniques.
```

```
This readme.md file is written by AI
