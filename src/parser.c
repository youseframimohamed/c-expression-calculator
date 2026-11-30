#include "parser.h"

/*
 * Move to the next token.
 */
static void parser_advance(Parser *parser)
{
    parser->current_token = tokenizer_next(&parser->tokenizer);

    if (parser->current_token.type == TOKEN_INVALID)
    {
        parser->has_error = 1;
    }
}

/*
 * Initialise the parser with the input expression.
 */
void parser_init(Parser *parser, const char *input)
{
    parser->has_error = 0;

    tokenizer_init(&parser->tokenizer, input);

    parser_advance(parser);
}
