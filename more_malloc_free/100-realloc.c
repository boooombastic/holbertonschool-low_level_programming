#include "main.h"
#include <stdlib.h>

/**
 * _realloc - reallocates a memory block using malloc and free
 * @ptr: pointer to previously allocated memory
 * @old_size: size in bytes of allocated space for ptr
 * @new_size: new size in bytes for the new memory block
 *
 * Return: pointer to newly allocated memory, or NULL on failure/free
 */
void *_realloc(void *ptr, unsigned int old_size, unsigned int new_size)
{
	void *new_ptr;
	unsigned char *src, *dst;
	unsigned int i, copy_size;

	if (new_size == old_size)
		return (ptr);

	if (ptr == NULL)
		return (malloc(new_size));

	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}

	new_ptr = malloc(new_size);
	if (new_ptr == NULL)
		return (NULL);

	copy_size = (old_size < new_size) ? old_size : new_size;
	src = (unsigned char *)ptr;
	dst = (unsigned char *)new_ptr;

	for (i = 0; i < copy_size; i++)
		dst[i] = src[i];

	free(ptr);
	return (new_ptr);
}
