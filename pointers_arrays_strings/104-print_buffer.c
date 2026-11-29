#include "main.h"
#include <stdio.h>

/**
 * print_line - prints a single line of up to 10 bytes from a buffer
 * @b: buffer pointer
 * @size: total size of buffer
 * @offset: starting byte offset for this line
 */
static void print_line(char *b, int size, int offset)
{
	int j;
	unsigned char ch;

	printf("%08x: ", offset);

	for (j = 0; j < 10; j++)
	{
		if (offset + j < size)
			printf("%02x", (unsigned char)b[offset + j]);
		else
			printf("  ");

		if (j % 2 == 1)
			printf(" ");
	}

	for (j = 0; j < 10 && offset + j < size; j++)
	{
		ch = (unsigned char)b[offset + j];
		if (ch >= 32 && ch <= 126)
			printf("%c", ch);
		else
			printf(".");
	}

	printf("\n");
}

/**
 * print_buffer - prints the content of size bytes of a buffer
 * @b: buffer pointer
 * @size: number of bytes to print
 */
void print_buffer(char *b, int size)
{
	int i;

	if (size <= 0)
	{
		printf("\n");
		return;
	}

	for (i = 0; i < size; i += 10)
		print_line(b, size, i);
}
