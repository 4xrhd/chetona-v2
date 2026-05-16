# Error Handling and Limitations

## Error Handling

### Parse-time errors

`ParserError` includes:

- line number
- column number
- specific expected token/message

Example classes of parse errors:

- missing semicolon
- malformed `aromvho()` signature
- malformed `jotokhon(...)` clauses

### Runtime errors

Runtime throws standard exceptions for:

- undefined variable access
- unknown function call
- missing `aromvho()` main function

Top-level `main()` prints all error messages and exits with non-zero code.

## Known Limitations

- Single-file implementation (`main.cpp`) makes maintenance harder as language grows
- No user-defined functions
- No arrays/lists/maps
- No block/local scope (single variable map)
- No logical operators (`&&`, `||`, unary `!`) as expressions
- No block comments (`/* ... */`)
- No escape-sequence handling in strings
- No static type checking
- Division/modulo by zero not guarded by runtime checks
- Equality coerces by string representation, which may produce surprising results

## Practical Guidance

- Always declare variables before assignment.
- Prefer explicit numeric comparisons for numeric logic.
- Validate user input in script logic when needed.
