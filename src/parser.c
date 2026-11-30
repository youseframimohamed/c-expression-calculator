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

/*
 * Forward declaration.
 */
static int parse_expression(Parser *parser, double *result);

/*
 * Parse numbers and parenthesised expressions.
 */
static int parse_primary(Parser *parser, double *result)
{
    if (parser->has_error)
    {
        return 0;
    }

    if (parser->current_token.type == TOKEN_NUMBER)
    {
        *result = parser->current_token.value;
        parser_advance(parser);

        return !parser->has_error;
    }

    if (parser->current_token.type == TOKEN_LEFT_PAREN)
    {
        parser_advance(parser);

        if (!parse_expression(parser, result))
        {
            return 0;
        }

        if (parser->current_token.type != TOKEN_RIGHT_PAREN)
        {
            parser->has_error = 1;
            return 0;
        }

        parser_advance(parser);

        return !parser->has_error;
    }

    parser->has_error = 1;
    return 0;
}

/*
 * Parse unary plus and minus.
 */
static int parse_factor(Parser *parser, double *result)
{
    if (parser->current_token.type == TOKEN_MINUS)
    {
        parser_advance(parser);

        if (!parse_factor(parser, result))
        {
            return 0;
        }

        *result = -*result;
        return 1;
    }

    if
