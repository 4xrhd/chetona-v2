# Build and Run Guide

## Prerequisites

- C++11 compiler (`g++` or `clang++`)
- `make` (optional)
- Linux/macOS/Windows shell environment

## Build

Using Makefile:

```bash
make
```

Manual compile:

```bash
g++ -std=c++11 -Wall -Wextra -O2 main.cpp -o chetona
```

## Run

```bash
./chetona <program.chetona>
```

Example:

```bash
./chetona example-code/hello.chetona
```

## CLI Options

- `-t`: print tokens before execution
- `-h` or `--help`: show usage

Example with token dump:

```bash
./chetona example-code/hello.chetona -t
```

## Batch Test Script

Run all examples:

```bash
bash test.sh
```

`test.sh` does:

1. `make`
2. Executes every `example-code/*.chetona` file

## Clean Build Artifacts

```bash
make clean
```
