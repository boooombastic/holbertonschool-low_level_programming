#include <stdio.h>

/**
 * clear_stdin - discards remaining invalid characters from stdin
 */
void clear_stdin(void)
{
	int c;

	while ((c = getchar()) != '\n' && c != EOF)
		;
}

/**
 * read_operand - prompts and reads a valid numeric operand
 * @prompt: prompt label ("A: " or "B: ")
 * @num: pointer to store the parsed number
 *
 * Return: 1 on valid input, 0 on EOF
 */
int read_operand(const char *prompt, double *num)
{
	int status, next;

	while (1)
	{
		printf("%s", prompt);
		status = scanf("%lf", num);
		if (status == EOF)
			return (0);
		if (status == 1)
		{
			next = getchar();
			if (next == '\n' || next == EOF)
				return (1);
		}
		clear_stdin();
		printf("Invalid number\n");
	}
}

/**
 * compute_result - performs the selected arithmetic operation
 * @choice: operation code (1: add, 2: sub, 3: mul, 4: div)
 * @a: first operand
 * @b: second operand
 */
void compute_result(int choice, double a, double b)
{
	if (choice == 1)
		printf("Result: %g\n", a + b);
	else if (choice == 2)
		printf("Result: %g\n", a - b);
	else if (choice == 3)
		printf("Result: %g\n", a * b);
	else if (choice == 4)
	{
		if (b == 0)
			printf("Error: Division by zero\n");
		else
			printf("Result: %g\n", a / b);
	}
}

/**
 * read_choice - reads and validates the menu choice
 * @choice: pointer to store menu selection
 *
 * Return: 1 on valid choice, 0 on EOF
 */
int read_choice(int *choice)
{
	int status, next;

	while (1)
	{
		printf("Choice: ");
		status = scanf("%d", choice);
		if (status == EOF)
			return (0);
		if (status == 1)
		{
			next = getchar();
			if ((next == '\n' || next == EOF) && *choice >= 0 && *choice <= 4)
				return (1);
		}
		else
		{
			clear_stdin();
		}
		printf("Invalid choice\n");
	}
}

/**
 * main - entry point for simple calculator with invalid input recovery
 *
 * Return: Always 0
 */
int main(void)
{
	int choice;
	double a, b;

	while (1)
	{
		printf("1. Add\n2. Subtract\n3. Multiply\n4. Divide\n0. Quit\n");
		if (!read_choice(&choice) || choice == 0)
			break;
		if (!read_operand("A: ", &a))
			break;
		if (!read_operand("B: ", &b))
			break;
		compute_result(choice, a, b);
	}
	return (0);
}
