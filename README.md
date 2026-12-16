# RouterCalculator

A lightweight TCP calculator server written in C++ for Linux-based network devices. Developed to gain practical experience in Linux programming, TCP sockets and cross-compilation.

## Features

- TCP communication using POSIX socket API.
- Simple text-based protocol.
- Handling of fragmented TCP messages and partial sends.
- Input validation and command size limit.
- RAII-based socket management.

## Technologies

C++20, STL, POSIX API, TCP/IP, CMake, GCC, Linux, SSH.

## Build

Native Linux build:

```bash
cmake --preset linux-debug
cmake --build out/build/linux-debug
```

Cross-compilation for MIPS:

```bash
cmake --preset router-debug
cmake --build out/build/router-debug
```

The cross-compilation requires a MIPS little-endian soft-float toolchain. Its location is configured in `mipsel.cmake`.

## Usage

Start the server:

```bash
./RouterCalculator
```

Connect using a TCP client:

```bash
nc 192.168.1.1 8080
```

Request:

```text
12 * 4
```

Response:

```text
48.000000
```

Each request must end with a newline character (`\n`).

## Tested environments

- Ubuntu (WSL2, x86-64).
- Keenetic Viva KN-1910 (KeeneticOS, MIPS).
- Desktop and mobile TCP clients.

## Current limitations

The server handles one client at a time and does not implement connection timeouts, authentication or encryption. Intended for educational use within a trusted local network.

## Future improvements

- Concurrent client handling.
- Connection timeouts.
- Automated tests.