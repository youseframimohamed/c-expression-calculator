#include <stdio.h>
#include <stdlib.h>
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
        printf("Error: Invalid mathematical expression.\n\n");
    }
}

/*
 * Main program entry point.
 */
int main(void)
{
    char input[MAX_INPUT_LENGTH];

    display_welcome();

    while (1)
    {
        printf("Enter expression: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nGoodbye!\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';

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
