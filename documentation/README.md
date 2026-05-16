# Chetona Documentation

This folder contains the complete technical documentation for the Chetona compiler/interpreter project.

## Documents

1. [Project Overview](./01-project-overview.md)
2. [Build and Run Guide](./02-build-and-run.md)
3. [Language Specification](./03-language-specification.md)
4. [Compiler/Interpreter Architecture](./04-architecture.md)
5. [Testing Guide](./05-testing.md)
6. [Error Handling and Limitations](./06-errors-and-limitations.md)
7. [Extension Roadmap](./07-extension-roadmap.md)

## Scope

Chetona is currently implemented as a single-file C++ interpreter in `main.cpp`. Internally it still follows compiler-style stages:

- Lexing (tokenization)
- Parsing (AST construction)
- Interpretation (runtime execution)

The docs in this directory are generated from the current source implementation and examples in `example-code/`.
