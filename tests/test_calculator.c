#include <assert.h>
#include <stdio.h>
#include "../src/tokenizer.h"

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

/* Main test function */
int main(void)
{
    test_numbers();
    test_operators();
    test_parentheses();
    test_invalid_character();

    printf("\nAll tokenizer tests passed!\n");

    return 0;
}
