#include "parser.h"

/*
 * Set the parser error.
 * Preserve the first error encountered.
 */
static void parser_set_error(Parser *parser, ParserError error)
{
    if (parser->error == PARSER_ERROR_NONE)
    {
        parser->error = error;
        parser->has_error = 1;
    }
}

/*
 * Move to the next token.
 */
static void parser_advance(Parser *parser)
{
    parser->current_token = tokenizer_next(&parser->tokenizer);

    if (parser->current_token.type == TOKEN_INVALID)
    {
        parser_set_error(parser, PARSER_ERROR_INVALID_TOKEN);
    }
}

/*
 * Initialise the parser with the input expression.
 */
void parser_init(Parser *parser, const char *input)
{
    parser->has_error = 0;
    parser->error = PARSER_ERROR_NONE;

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
            if (parser->current_token.type == TOKEN_END)
            {
                parser_set_error(
                    parser,
                    PARSER_ERROR_MISSING_CLOSING_PARENTHESIS
                );
            }
            else
            {
                parser_set_error(
                    parser,
                    PARSER_ERROR_UNEXPECTED_TOKEN
                );
            }

            return 0;
        }

        parser_advance(parser);

        return !parser->has_error;
    }

    parser_set_error(parser, PARSER_ERROR_MISSING_OPERAND);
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

    if (parser->current_token.type == TOKEN_PLUS)
    {
        parser_advance(parser);
        return parse_factor(parser, result);
    }

    return parse_primary(parser, result);
}

/*
 * Parse multiplication and division.
 */
static int parse_term(Parser *parser, double *result)
{
    if (!parse_factor(parser, result))
    {
        return 0;
    }

    while (parser->current_token.type == TOKEN_MULTIPLY ||
           parser->current_token.type == TOKEN_DIVIDE)
    {
        TokenType operation = parser->current_token.type;
        double right;

        parser_advance(parser);

        if (parser->has_error)
        {
            return 0;
        }

        if (!parse_factor(parser, &right))
        {
            return 0;
        }

        if (operation == TOKEN_MULTIPLY)
        {
            *result *= right;
        }
        else
        {
            if (right == 0.0)
            {
                parser_set_error(
                    parser,
                    PARSER_ERROR_DIVISION_BY_ZERO
                );

                return 0;
            }

            *result /= right;
        }
    }

    return 1;
}

/*
 * Parse addition and subtraction.
 */
static int parse_expression(Parser *parser, double *result)
{
    if (!parse_term(parser, result))
    {
        return 0;
    }

    while (parser->current_token.type == TOKEN_PLUS ||
           parser->current_token.type == TOKEN_MINUS)
    {
        TokenType operation = parser->current_token.type;
        double right;

        parser_advance(parser);

        if (parser->has_error)
        {
            return 0;
        }

        if (!parse_term(parser, &right))
        {
            return 0;
        }

        if (operation == TOKEN_PLUS)
        {
            *result += right;
        }
        else
        {
            *result -= right;
        }
    }

    return 1;
}

/*
 * Parse the complete expression.
 */
int parser_parse(Parser *parser, double *result)
{
    double value;

    if (parser->has_error)
    {
        return 0;
    }

    if (!parse_expression(parser, &value))
    {
        return 0;
    }

    if (parser->current_token.type != TOKEN_END)
    {
        parser_set_error(
            parser,
            PARSER_ERROR_UNEXPECTED_TOKEN
        );

        return 0;
    }

    *result = value;

    return 1;
}
