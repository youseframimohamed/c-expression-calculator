# Project Requirements

## 1. Project Overview

The C Expression Calculator is a command-line application developed in C. Its purpose is to evaluate mathematical expressions entered by the user whilst respecting standard mathematical conventions.

The application uses a modular approach to processing expressions, consisting of two main stages:

1. **Tokenisation:** Converts the input expression into tokens.
2. **Parsing and Evaluation:** Uses recursive descent parsing to validate the expression, apply operator precedence and calculate the final result.

## 2. Supported Operations

The calculator shall support the following arithmetic operations:

- **REQ-01:** The calculator shall support addition (+).
- **REQ-02:** The calculator shall support subtraction (-).
- **REQ-03:** The calculator shall support multiplication (*).
- **REQ-04:** The calculator shall support division (/).
- **REQ-05:** The calculator shall support positive and negative numerical values.

## 3. Operator Precedence

The calculator must follow the standard order of mathematical operations:

- **REQ-06:** Parentheses must be evaluated first.
- **REQ-07:** Multiplication and division must take precedence over addition and subtraction.
- **REQ-08:** Operators with equal precedence must be evaluated from left to right.

For example:

Expression:
```text
3 + 4 * 2
```

Expected result:
```text
11
```

## 4. Parentheses

- **REQ-09:** The application must recognise and correctly evaluate expressions enclosed in parentheses.
- **REQ-10:** Nested parentheses must also be supported.

For example:

Expression:
```text
(3 + 4) * 2
```

Expected result:
```text
14
```

## 5. Input Validation and Error Handling

The application must validate user input and handle errors gracefully without terminating unexpectedly.

The following error conditions must be detected:

- **REQ-11:** Division by zero.
- **REQ-12:** Invalid characters or unrecognised tokens.
- **REQ-13:** Unmatched opening or closing parentheses.
- **REQ-14:** Invalid or incomplete mathematical expressions.
- **REQ-15:** Empty input.
- **REQ-16:** The application must provide specific error messages identifying the type of error encountered.

## 6. Input and Output

The application shall:

- **REQ-17:** Accept a mathematical expression from the user.
- **REQ-18:** Process and evaluate the expression.
- **REQ-19:** Display the calculated result.
- **REQ-20:** The application must report an unsuccessful evaluation without displaying an invalid numerical result.

## 7. Technical Requirements

The project shall meet the following technical requirements:

- **TECH-01:** Programming language: C.
- **TECH-02:** Compiler: GCC.
- **TECH-03:** Application type: Command-line interface (CLI).
- **TECH-04:** Modular code structure with separate source and header files.
- **TECH-05:** A dedicated testing suite.
- **TECH-06:** A Makefile to automate compilation and testing.

## 8. Project Objectives

The primary objective is to develop a reliable and well-structured expression calculator whilst demonstrating an understanding of fundamental programming and software engineering concepts.

The project aims to demonstrate:

- Tokenisation and lexical analysis.
- Recursive descent parsing.
- Mathematical operator precedence.
- Expression evaluation.
- Input validation and error handling.
- Modular software design.
- Unit testing and build automation.

## 9. Scope and Limitations

The initial version will focus on basic arithmetic operations and parentheses.

Advanced mathematical functions, variables and scientific operations are outside the scope of the initial release.