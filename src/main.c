#include <stdio.h>
#include <string.h>

#include "parser.h"

#define MAX_INPUT_LENGTH 1024

/*
 * Display the program information.
 */
static void display_welcome(void)
{
    printf("====================================\n");
    printf("       C Expression Calculator\n");
    printf("====================================\n");
    printf("Enter a mathematical expression.\n");
    printf("Supported operators: + - * /\n");
    printf("Use parentheses for grouping.\n");
    printf("Type 'exit' to quit.\n");
    printf("====================================\n\n");
}

/*
 * Display a meaningful parser error message.
 */
static void display_error(ParserError error)
{
    switch (error)
    {
        case PARSER_ERROR_INVALID_TOKEN:
            printf("Error: Invalid character in expression.\n");
            break;

        case PARSER_ERROR_UNEXPECTED_TOKEN:
            printf("Error: Unexpected token in expression.\n");
            break;

        case PARSER_ERROR_MISSING_OPERAND:
            printf("Error: Missing operand in expression.\n");
            break;

        case PARSER_ERROR_MISSING_CLOSING_PARENTHESIS:
            printf("Error: Missing closing parenthesis.\n");
            break;

        case PARSER_ERROR_DIVISION_BY_ZERO:
            printf("Error: Division by zero is not allowed.\n");
            break;

        case PARSER_ERROR_NONE:
        default:
            printf("Error: Invalid mathematical expression.\n");
            break;
    }
}

/*
 * Read and evaluate a mathematical expression.
 */
static void calculate_expression(const char *input)
{
    Parser parser;
    double result;

    parser_init(&parser, input);

    if (parser_parse(&parser, &result))
    {
        printf("Result: %.10g\n\n", result);
    }
    else
    {
        display_error(parser.error);
        printf("\n");
    }
}

/*
 * Main program entry point.
 */
int main(void)
{
    char input[MAX_INPUT_LENGTH];
    size_t length;
    int character;

    display_welcome();

    while (1)
    {
        printf("Enter expression: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nGoodbye!\n");
            break;
        }

        length = strcspn(input, "\n");

        if (input[length] != '\n')
        {
            character = getchar();

            if (character != '\n' && character != EOF)
            {
                while (character != '\n' && character != EOF)
                {
                    character = getchar();
                }

                printf("Error: Input is too long.\n\n");
                continue;
            }
        }

        input[length] = '\0';

        if (strcmp(input, "exit") == 0)
        {
            printf("Goodbye!\n");
            break;
        }

        if (input[0] == '\0')
        {
            printf("Error: Empty input.\n\n");
            continue;
        }

        calculate_expression(input);
    }

    return 0;
}
