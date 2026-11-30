# Software Design

## 1. Architecture Overview

The C Expression Calculator follows a modular architecture consisting of two main components:

- Tokenisation
- Parsing and Evaluation

Each component has a clearly defined responsibility.

## 2. System Architecture

```text
       USER INPUT
            |
            v
        TOKENIZER
            |
            v
       CURRENT TOKEN
            |
            v
          PARSER
            |
            v
    PARSING AND EVALUATION
            |
            v
       FINAL RESULT
```

## 3. Component Responsibilities

### Tokeniser

The tokeniser reads the input expression and converts it into individual tokens.

It recognises:
- Numbers
- Addition and subtraction operators
- Multiplication and division operators
- Opening parentheses
- Closing parentheses
- Invalid characters
- End of input

The tokeniser returns one token at a time.

### Parser

The parser processes tokens and checks whether the expression follows the expected grammatical rules.

It is responsible for:
- Checking expression structure.
- Enforcing operator precedence.
- Handling parentheses and nested expressions.
- Handling unary plus and minus.
- Detecting syntax errors.

### Evaluation

The evaluation process is integrated into the parser.

It calculates the expression's value while parsing the input.

It is responsible for:
- Performing arithmetic operations.
- Respecting operator precedence.
- Handling division by zero.
- Producing the final numerical result.

## 4. Data Flow Example

Input:

```text
3 + 4 * (2 - 1)
```

The tokeniser reads the input and produces individual tokens.

The parser processes these tokens according to the grammatical rules and operator precedence.

During parsing, arithmetic operations are evaluated.

Output:

```text
7
```

## 5. Design Principles

- Separation of responsibilities.
- Modular code organisation.
- Clear error handling.
- Readable and maintainable code.
- Reliable expression evaluation.
