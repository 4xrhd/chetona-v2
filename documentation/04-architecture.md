# Compiler/Interpreter Architecture

## Pipeline

Chetona uses a classic front-end pipeline plus interpreter backend:

1. Source file read (`readFile`)
2. Lexical analysis (`Lexer::tokenize`)
3. Parsing (`Parser::parse`)
4. AST execution (`Interpreter::execute`)

## 1. Lexer

Responsibilities:

- scans characters and emits `Token`
- tracks line/column for diagnostics
- recognizes keywords, identifiers, numbers, strings, operators, punctuation
- skips whitespace and `//` comments

Important detail:

- Unknown characters become `UNKNOWN` tokens.

## 2. Parser

Parser style: recursive descent.

Core parse entry:

- `parse()` scans for `aromvho()` and builds a `PROGRAM` node.

Main statement handlers:

- variable declaration
- assignment
- `if` / `else-if` / `else`
- `while`
- `for`
- print
- input statement
- return statement (`shomapti();`)

Expression parsing layers:

- equality -> comparison -> term -> factor -> primary

AST nodes are represented by `ASTNode` with:

- `NodeType type`
- `std::string value`
- `children`

## 3. Interpreter

Runtime store:

- `std::unordered_map<std::string, Value> vars`

`Value` tagged union supports:

- number
- string
- boolean

Execution details:

- `execute` finds first `MAIN_FUNCTION` and runs its block.
- Statement execution is dispatched by node type.
- `shomapti();` returns control out of the active execution flow.
- `+` supports string concatenation if either operand is string.
- Comparison `==` and `!=` use stringified values.

## 4. Error Propagation

- Syntax errors throw `ParserError` with line/column.
- Runtime problems throw `std::runtime_error`.
- `main()` catches both and prints readable messages.
