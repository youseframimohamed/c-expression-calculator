#include <assert.h>
#include <stdio.h>
#include "../src/tokenizer.h"
#include "../src/parser.h"

/* ================= TOKENIZER TESTS ================= */

/* Test number recognition */
void test_numbers(void)
{
    Tokenizer tokenizer;
    tokenizer_init(&tokenizer, "123.5");

    Token token = tokenizer_next(&tokenizer);

    assert(token.type == TOKEN_NUMBER);
    assert(token.value == 123.5);

    token = tokenizer_next(&tokenizer);
    assert(token.type == TOKEN_END);

    printf("Number test passed!\n");
}

/* Test operators */
void test_operators(void)
{
    Tokenizer tokenizer;
    tokenizer_init(&tokenizer, "+ - * /");

    assert(tokenizer_next(&tokenizer).type == TOKEN_PLUS);
    assert(tokenizer_next(&tokenizer).type == TOKEN_MINUS);
    assert(tokenizer_next(&tokenizer).type == TOKEN_MULTIPLY);
    assert(tokenizer_next(&tokenizer).type == TOKEN_DIVIDE);
    assert(tokenizer_next(&tokenizer).type == TOKEN_END);

    printf("Operators test passed!\n");
}

/* Test parentheses */
void test_parentheses(void)
{
    Tokenizer tokenizer;
    tokenizer_init(&tokenizer, "(5 + 3)");

    assert(tokenizer_next(&tokenizer).type == TOKEN_LEFT_PAREN);
    assert(tokenizer_next(&tokenizer).type == TOKEN_NUMBER);
    assert(tokenizer_next(&tokenizer).type == TOKEN_PLUS);
    assert(tokenizer_next(&tokenizer).type == TOKEN_NUMBER);
    assert(tokenizer_next(&tokenizer).type == TOKEN_RIGHT_PAREN);
    assert(tokenizer_next(&tokenizer).type == TOKEN_END);

    printf("Parentheses test passed!\n");
}

/* Test invalid characters */
void test_invalid_character(void)
{
    Tokenizer tokenizer;
    tokenizer_init(&tokenizer, "@");

    Token token = tokenizer_next(&tokenizer);

    assert(token.type == TOKEN_INVALID);

    printf("Invalid character test passed!\n");
}


/* ================= PARSER TESTS ================= */

/* Test basic addition and subtraction */
void test_addition_subtraction(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 + 5 - 3");

    assert(parser_parse(&parser, &result));
    assert(result == 12);

    printf("Addition and subtraction test passed!\n");
}

/* Test operator precedence */
void test_operator_precedence(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 + 5 * 2");

    assert(parser_parse(&parser, &result));
    assert(result == 20);

    printf("Operator precedence test passed!\n");
}

/* Test parentheses */
void test_parser_parentheses(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "(10 + 5) * 2");

    assert(parser_parse(&parser, &result));
    assert(result == 30);

    printf("Parser parentheses test passed!\n");
}

/* Test nested parentheses */
void test_nested_parentheses(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "((10 + 5) * (4 - 2))");

    assert(parser_parse(&parser, &result));
    assert(result == 30);

    printf("Nested parentheses test passed!\n");
}

/* Test unary minus */
void test_unary_minus(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "-5 + 3");

    assert(parser_parse(&parser, &result));
    assert(result == -2);

    printf("Unary minus test passed!\n");
}

/* Test unary plus */
void test_unary_plus(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "+5 + 3");

    assert(parser_parse(&parser, &result));
    assert(result == 8);

    printf("Unary plus test passed!\n");
}

/* Test repeated unary operators */
void test_repeated_unary_operators(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "---5");

    assert(parser_parse(&parser, &result));
    assert(result == -5);

    printf("Repeated unary operators test passed!\n");
}

/* Test division by zero */
void test_division_by_zero(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 / 0");

    assert(!parser_parse(&parser, &result));

    printf("Division by zero test passed!\n");
}

/* Test missing closing parenthesis */
void test_missing_parenthesis(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "(5 + 3");

    assert(!parser_parse(&parser, &result));

    printf("Missing parenthesis test passed!\n");
}

/* Test unexpected closing parenthesis */
void test_unexpected_closing_parenthesis(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 + 3)");

    assert(!parser_parse(&parser, &result));

    printf("Unexpected closing parenthesis test passed!\n");
}

/* Test empty input */
void test_empty_input(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "");

    assert(!parser_parse(&parser, &result));

    printf("Empty input test passed!\n");
}

/* Test incomplete expression */
void test_incomplete_expression(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 +");

    assert(!parser_parse(&parser, &result));

    printf("Incomplete expression test passed!\n");
}

/* Test invalid character inside expression */
void test_invalid_character_in_expression(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 + @");

    assert(!parser_parse(&parser, &result));

    printf("Invalid character in expression test passed!\n");
}


/* ================= MAIN TEST FUNCTION ================= */

int main(void)
{
    /* Tokenizer tests */
    test_numbers();
    test_operators();
    test_parentheses();
    test_invalid_character();

    /* Parser tests */
    test_addition_subtraction();
    test_operator_precedence();
    test_parser_parentheses();
    test_nested_parentheses();
    test_unary_minus();
    test_unary_plus();
    test_repeated_unary_operators();
    test_division_by_zero();
    test_missing_parenthesis();
    test_unexpected_closing_parenthesis();
    test_empty_input();
    test_incomplete_expression();
    test_invalid_character_in_expression();

    printf("\nAll 17 tests passed successfully!\n");

    return 0;
}
    return 0;
}
