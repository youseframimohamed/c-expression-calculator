#include <assert.h>
#include <stdio.h>

#include "../src/tokenizer.h"
#include "../src/parser.h"

/* ================= TOKENIZER TESTS ================= */

/* Tokenizer: Number recognition */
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

/* REQ-01, REQ-02, REQ-03, REQ-04 */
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

/* REQ-09 */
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

/* REQ-12 */
void test_invalid_character(void)
{
    Tokenizer tokenizer;
    tokenizer_init(&tokenizer, "@");

    Token token = tokenizer_next(&tokenizer);

    assert(token.type == TOKEN_INVALID);

    printf("Invalid character test passed!\n");
}

/* ================= PARSER TESTS ================= */

/* REQ-01, REQ-02 */
void test_addition_subtraction(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 + 5 - 3");

    assert(parser_parse(&parser, &result));
    assert(result == 12);

    printf("Addition and subtraction test passed!\n");
}

/* REQ-03 */
void test_multiplication(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "6 * 4");

    assert(parser_parse(&parser, &result));
    assert(result == 24);

    printf("Multiplication test passed!\n");
}

/* REQ-04 */
void test_division(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "20 / 4");

    assert(parser_parse(&parser, &result));
    assert(result == 5);

    printf("Division test passed!\n");
}

/* REQ-07 */
void test_operator_precedence(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 + 5 * 2");

    assert(parser_parse(&parser, &result));
    assert(result == 20);

    printf("Operator precedence test passed!\n");
}

/* REQ-08 */
void test_left_to_right_evaluation(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 - 5 - 2");

    assert(parser_parse(&parser, &result));
    assert(result == 3);

    printf("Left-to-right evaluation test passed!\n");
}

/* REQ-06, REQ-09 */
void test_parser_parentheses(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "(10 + 5) * 2");

    assert(parser_parse(&parser, &result));
    assert(result == 30);

    printf("Parser parentheses test passed!\n");
}

/* REQ-10 */
void test_nested_parentheses(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "((10 + 5) * (4 - 2))");

    assert(parser_parse(&parser, &result));
    assert(result == 30);

    printf("Nested parentheses test passed!\n");
}

/* REQ-05 */
void test_unary_minus(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "-5 + 3");

    assert(parser_parse(&parser, &result));
    assert(result == -2);

    printf("Unary minus test passed!\n");
}

/* REQ-05 */
void test_unary_plus(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "+5 + 3");

    assert(parser_parse(&parser, &result));
    assert(result == 8);

    printf("Unary plus test passed!\n");
}

/* REQ-05 */
void test_repeated_unary_operators(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "---5");

    assert(parser_parse(&parser, &result));
    assert(result == -5);

    printf("Repeated unary operators test passed!\n");
}

/* ================= ERROR TESTS ================= */

/* REQ-11 */
void test_division_by_zero(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "10 / 0");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_DIVISION_BY_ZERO);

    printf("Division by zero test passed!\n");
}

/* REQ-13 */
void test_missing_parenthesis(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "(5 + 3");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_MISSING_CLOSING_PARENTHESIS);

    printf("Missing parenthesis test passed!\n");
}

/* REQ-13 */
void test_unexpected_closing_parenthesis(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 + 3)");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_UNEXPECTED_TOKEN);

    printf("Unexpected closing parenthesis test passed!\n");
}

/* REQ-15 */
void test_empty_input(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_MISSING_OPERAND);

    printf("Empty input test passed!\n");
}

/* REQ-14 */
void test_incomplete_expression(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 +");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_MISSING_OPERAND);

    printf("Incomplete expression test passed!\n");
}

/* REQ-12 */
void test_invalid_character_in_expression(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 + @");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_INVALID_TOKEN);

    printf("Invalid character in expression test passed!\n");
}

/* REQ-14 */
void test_unexpected_number(void)
{
    Parser parser;
    double result;

    parser_init(&parser, "5 6");

    assert(!parser_parse(&parser, &result));
    assert(parser.error == PARSER_ERROR_UNEXPECTED_TOKEN);

    printf("Unexpected number test passed!\n");
}

/* ================= MAIN ================= */

int main(void)
{
    test_numbers();
    test_operators();
    test_parentheses();
    test_invalid_character();

    test_addition_subtraction();
    test_multiplication();
    test_division();
    test_operator_precedence();
    test_left_to_right_evaluation();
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
    test_unexpected_number();

    printf("\nAll 21 tests passed successfully!\n");

    return 0;
}
