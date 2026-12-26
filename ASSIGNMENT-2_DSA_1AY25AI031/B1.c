
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int capacity = 4, top = -1;
char *stack;

void push(char x)
{
    char *temp;

    if (top == capacity - 1)
    {
        capacity = capacity * 2;

        temp = realloc(stack, capacity * sizeof(char));

        if (temp == NULL)
        {
            printf("Memory allocation failed.\n");
            free(stack);
            exit(1);
        }

        stack = temp;
        printf("Stack grew to %d\n", capacity);
    }

    stack[++top] = x;
}

char pop()
{
    if (top == -1)
        return '\0';

    return stack[top--];
}

int isp(char x)
{
    if (x == '+' || x == '-')
        return 2;

    if (x == '*' || x == '/' || x == '%')
        return 4;

    if (x == '(')
        return 0;

    return -1;
}

int icp(char x)
{
    if (x == '+' || x == '-')
        return 1;

    if (x == '*' || x == '/' || x == '%')
        return 3;

    if (x == '(')
        return 5;

    return -1;
}

int main()
{
    char infix[100], postfix[100], x;
    int i, j = 0, balance = 0;
    int a, b, valstack[100], t = -1;
    int valid = 1, k;
    char *temp;

    stack = (char *)malloc(capacity * sizeof(char));

    if (stack == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    /* Check parentheses and invalid characters */

    for (i = 0; infix[i] != '\0'; i++)
    {
        if (infix[i] == '(')
            balance++;

        else if (infix[i] == ')')
        {
            balance--;

            if (balance < 0)
            {
                valid = 0;
                break;
            }
        }
        else if (!isdigit((unsigned char)infix[i]) &&
                 infix[i] != '+' && infix[i] != '-' &&
                 infix[i] != '*' && infix[i] != '/' &&
                 infix[i] != '%')
        {
            valid = 0;
            break;
        }
    }

    if (balance != 0 || !valid)
    {
        printf("Invalid or unbalanced expression.\n");
        free(stack);
        return 0;
    }

    /* Infix to Postfix Conversion */

    printf("\nConversion Stack:\n");

    for (i = 0; infix[i] != '\0'; i++)
    {
        x = infix[i];

        if (isdigit((unsigned char)x))
        {
            postfix[j++] = x;
        }

        else if (x == '(')
        {
            push(x);
        }

        else if (x == ')')
        {
            while (top != -1 && stack[top] != '(')
            {
                postfix[j++] = pop();
            }

            if (top != -1)
                pop();
        }

        else
        {
            while (top != -1 && stack[top] != '(' &&
                   isp(stack[top]) >= icp(x))
            {
                postfix[j++] = pop();
            }

            push(x);
        }

        printf("Token: %c Stack: ", x);

        if (top == -1)
            printf("EMPTY");

        for (k = 0; k <= top; k++)
            printf("%c ", stack[k]);

        printf("\n");
    }

    while (top != -1)
    {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    printf("\nPostfix Expression: ");

    for (i = 0; postfix[i] != '\0'; i++)
        printf("%c ", postfix[i]);

    /* Postfix Evaluation */

    printf("\n\nEvaluation Stack:\n");

    for (i = 0; postfix[i] != '\0'; i++)
    {
        x = postfix[i];

        if (isdigit((unsigned char)x))
        {
            valstack[++t] = x - '0';
        }

        else
        {
            if (t < 1)
            {
                printf("Invalid expression.\n");
                free(stack);
                return 0;
            }

            b = valstack[t--];
            a = valstack[t--];

            switch (x)
            {
                case '+':
                    valstack[++t] = a + b;
                    break;

                case '-':
                    valstack[++t] = a - b;
                    break;

                case '*':
                    valstack[++t] = a * b;
                    break;

                case '/':
                    if (b == 0)
                    {
                        printf("Division by zero.\n");
                        free(stack);
                        return 0;
                    }

                    valstack[++t] = a / b;
                    break;

                case '%':
                    if (b == 0)
                    {
                        printf("Modulo by zero.\n");
                        free(stack);
                        return 0;
                    }

                    valstack[++t] = a % b;
                    break;
            }
        }

        printf("Token: %c Stack: ", x);

        for (k = 0; k <= t; k++)
            printf("%d ", valstack[k]);

        printf("\n");
    }

    if (t != 0)
        printf("Invalid expression.\n");
    else
        printf("\nResult = %d\n", valstack[t]);

    free(stack);

    return 0;
}

