# Extension Roadmap

## Near-Term Refactors

1. Split `main.cpp` into modules:
- `lexer.*`
- `parser.*`
- `ast.*`
- `interpreter.*`
- `main.cpp`

2. Add automated tests:
- parser success/failure fixtures
- runtime output golden tests

3. Add CI pipeline:
- build matrix (Linux/macOS/Windows)
- run smoke and regression tests

## Language Features to Add

1. Function declarations and calls
2. Local scope / lexical environments
3. Logical operators and unary operators
4. Better string support (escape sequences)
5. Collection types

## Developer Experience

1. AST debug printer (`--ast` option)
2. Better diagnostics with source excerpts
3. Strict mode for disallowing implicit coercions

## Performance Opportunities

1. Reduce token copying in parser
2. Replace repeated string coercions in hot paths
3. Optional bytecode VM backend if language complexity grows
