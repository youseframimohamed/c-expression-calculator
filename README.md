# C Expression Calculator

A command-line mathematical expression calculator written in C. The project uses tokenisation and recursive descent parsing to process and evaluate mathematical expressions while respecting operator precedence and parentheses.

## Features

- Addition, subtraction, multiplication, and division.
- Support for positive and negative numbers.
- Correct arithmetic operator precedence.
- Support for parentheses and nested parentheses.
- Unary plus and minus operators.
- Detection of invalid characters and malformed expressions.
- Division-by-zero detection.
- Modular code structure.
- Automated tests.

## Project Structure

```text
c-expression-calculator/
│
├── src/
│   ├── main.c
│   ├── tokenizer.h
│   ├── tokenizer.c
│   ├── parser.h
│   └── parser.c
│
├── tests/
│   └── test_calculator.c
│
├── README.md
├── REQUIREMENTS.md
├── DESIGN.md
├── Makefile
└── .gitignore
```

## How It Works

The calculator processes mathematical expressions through two main stages:

1. **Tokenisation:** Reads the input and converts it into tokens such as numbers, operators, and parentheses.
2. **Parsing and Evaluation:** Uses recursive descent parsing to validate the expression, apply operator precedence, and calculate the result.

## Requirements

- GCC compiler.
- GNU Make.

## Build

To compile the project, run:

```bash
make
```

## Run

After building the project, run:

```bash
./calculator
```

## Run Tests

To compile and execute the automated tests, run:

```bash
make test
```

### Test Results

All 18 automated tests passed successfully.

```text
Number test passed!
Operators test passed!
Parentheses test passed!
Invalid character test passed!
Addition and subtraction test passed!
Operator precedence test passed!
Parser parentheses test passed!
Nested parentheses test passed!
Unary minus test passed!
Unary plus test passed!
Repeated unary operators test passed!
Division by zero test passed!
Missing parenthesis test passed!
Unexpected closing parenthesis test passed!
Empty input test passed!
Incomplete expression test passed!
Invalid character in expression test passed!
Unexpected number test passed!

All 18 tests passed successfully!
```

## Usage Examples

### Example 1: Successful Expression

Input:

```text
3 + 4 * (2 - 1)
```

Output:

```text
7
```

### Example 2: Division by Zero

Input:

```text
10 / 0
```

Expected behaviour:

```text
Error: Division by zero is not allowed.
```

The calculator detects division by zero and reports an error instead of performing an invalid calculation.

## Clean

To remove generated executable files, run:

```bash
make clean
```

## Project Status

The initial version of the project is implemented, including expression parsing, evaluation, error handling, and automated testing.

## Author

Yousef Rami
