#include "tokenizer.h"

#include <ctype.h>
#include <stdlib.h>

/*
 * Initialise the tokenizer with the input expression.
 */
void tokenizer_init(Tokenizer *tokenizer, const char *input)
{
    tokenizer->input = input;
    tokenizer->position = 0;
}

/*
 * Read and return the next token from the input.
 */
Token tokenizer_next(Tokenizer *tokenizer)
{
    Token token;

    token.type = TOKEN_INVALID;
    token.value = 0.0;
    token.position = tokenizer->position;

    /* Skip whitespace characters */
    while (isspace((unsigned char)tokenizer->input[tokenizer->position]))
    {
        tokenizer->position++;
    }

    token.position = tokenizer->position;

    char current = tokenizer->input[tokenizer->position];

    /* Check for end of input */
    if (current == '\0')
    {
        token.type = TOKEN_END;
        return token;
    }

    /* Read a number */
    if (isdigit((unsigned char)current) || current == '.')
    {
        char *end;

        token.value = strtod(
            tokenizer->input + tokenizer->position,
            &end
        );

        if (end == tokenizer->input + tokenizer->position)
        {
            tokenizer->position++;
            token.type = TOKEN_INVALID;
            return token;
        }

        tokenizer->position =
            (size_t)(end - tokenizer->input);

        token.type = TOKEN_NUMBER;
        return token;
    }

    /* Identify operators and parentheses */
    switch (current)
    {
        case '+':
            token.type = TOKEN_PLUS;
            break;

        case '-':
            token.type = TOKEN_MINUS;
            break;

        case '*':
            token.type = TOKEN_MULTIPLY;
            break;

        case '/':
            token.type = TOKEN_DIVIDE;
            break;

        case '(':
            token.type = TOKEN_LEFT_PAREN;
            break;

        case ')':
            token.type = TOKEN_RIGHT_PAREN;
            break;

        default:
            token.type = TOKEN_INVALID;
            break;
    }

    tokenizer->position++;

    return token;
}
