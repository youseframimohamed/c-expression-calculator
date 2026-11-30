#ifndef PARSER_H
#define PARSER_H

#include "tokenizer.h"

/* Parser error types */
typedef enum
{
    PARSER_ERROR_NONE,
    PARSER_ERROR_INVALID_TOKEN,
    PARSER_ERROR_UNEXPECTED_TOKEN,
    PARSER_ERROR_MISSING_OPERAND,
    PARSER_ERROR_MISSING_CLOSING_PARENTHESIS,
    PARSER_ERROR_DIVISION_BY_ZERO

} ParserError;


/* Parser data structure */
typedef struct
{
    Tokenizer tokenizer;
    Token current_token;

    int has_error;
    ParserError error;

} Parser;


/* Initialise the parser */
void parser_init(Parser *parser, const char *input);

/* Parse and evaluate the expression */
int parser_parse(Parser *parser, double *result);

#endif
