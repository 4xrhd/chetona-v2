# Project Overview

## What Chetona Is

Chetona is a custom programming language with transliterated Bengali keywords, implemented in C++11 as a single executable (`chetona`).

The executable reads a `.chetona` source file, tokenizes it, parses it into an AST, then executes it.

## Current Capabilities

- Entry point function: `aromvho() { ... }`
- Variable declaration: `dhoro` and `var`
- Assignment to existing variables
- Numeric, string, and boolean values (`shotto`, `mithya`)
- Arithmetic and comparison operators
- Conditionals: `shorto`, `natuva`/`nahole`, `onno_thay`
- Loops: `ghurnon` (while), `jotokhon` (for)
- Output: `prodorshon(...)`
- Input:
  - expression form: `grohon_shobdo()`, `grohon_shonkhya()`
  - statement form: `grohon(variable);`
- Single-line comments: `// ...`

## Repository Layout

- `main.cpp`: lexer, parser, AST, interpreter, CLI entrypoint
- `Makefile`: cross-platform build recipe
- `example-code/*.chetona`: sample programs
- `test.sh`: basic smoke-test runner
- `README.md`: root-level project summary

## Execution Model

- Only `aromvho()` is executed.
- `shomapti();` stops execution of the current block flow (acts like return from main flow).
- No user-defined functions yet.
- Variables are stored in one global runtime map (no lexical scopes).
