#include "main.h"

/**
 * set_string - sets the value of a pointer to a char
 * @s: double pointer to the string to be modified
 * @to: pointer to the target string
 */
void set_string(char **s, char *to)
{
	*s = to;
}
