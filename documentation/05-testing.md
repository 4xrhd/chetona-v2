# Testing Guide

## Current Testing Strategy

The project currently uses smoke tests via executable sample programs.

### Run all sample tests

```bash
bash test.sh
```

This validates:

- compilation succeeds
- parser accepts each sample
- runtime executes each sample without crash

## Manual Test Checklist

1. Tokenization output

```bash
./chetona example-code/alt_syntax.chetona -t
```

2. Parser/runtime on control-flow heavy script

```bash
./chetona example-code/fibonacci.chetona
```

3. Input handling (number and string)

```bash
./chetona example-code/calculator.chetona
./chetona example-code/greeting.chetona
```

## Suggested Next Test Improvements

- Add negative tests (invalid syntax, undefined variable, malformed loops)
- Add assertion-based golden tests for stdout
- Split lexer/parser/interpreter into separate translation units and unit test them
- Add CI workflow to run tests on each push/PR
