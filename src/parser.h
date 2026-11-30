#ifndef PARSER_H
#define PARSER_H

#include "tokenizer.h"

typedef struct
{
    Tokenizer tokenizer;
    Token current_token;
    int has_error;

} Parser;


void parser_init(Parser *parser, const char *input);

int parser_parse(Parser *parser, double *result);

#endif
