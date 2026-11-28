#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stddef.h>

typedef enum
{
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_END,
    TOKEN_INVALID

} TokenType;


typedef struct
{
    TokenType type;
    double value;
    size_t position;

} Token;


typedef struct
{
    const char *input;
    size_t position;

} Tokenizer;


void tokenizer_init(Tokenizer *tokenizer, const char *input);

Token tokenizer_next(Tokenizer *tokenizer);

#endif
