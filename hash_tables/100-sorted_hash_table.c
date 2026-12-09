#include "hash_tables.h"

/**
 * shash_table_create - creates a sorted hash table
 * @size: size of the array
 *
 * Return: pointer to the newly created sorted hash table, or NULL on failure
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *ht;

	if (size == 0)
		return (NULL);

	ht = malloc(sizeof(shash_table_t));
	if (ht == NULL)
		return (NULL);

	ht->size = size;
	ht->array = calloc(size, sizeof(shash_node_t *));
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}
	ht->shead = NULL;
	ht->stail = NULL;

	return (ht);
}

/**
 * insert_sorted_node - inserts a node into the ASCII-sorted doubly linked list
 * @ht: pointer to the sorted hash table
 * @new_node: pointer to the node to insert
 *
 * Return: void
 */
void insert_sorted_node(shash_table_t *ht, shash_node_t *new_node)
{
	shash_node_t *curr;

	if (ht->shead == NULL)
	{
		new_node->sprev = NULL;
		new_node->snext = NULL;
		ht->shead = new_node;
		ht->stail = new_node;
		return;
	}

	curr = ht->shead;
	while (curr != NULL && strcmp(curr->key, new_node->key) < 0)
		curr = curr->snext;

	if (curr == ht->shead)
	{
		new_node->sprev = NULL;
		new_node->snext = ht->shead;
		ht->shead->sprev = new_node;
		ht->shead = new_node;
	}
	else if (curr == NULL)
	{
		new_node->sprev = ht->stail;
		new_node->snext = NULL;
		ht->stail->snext = new_node;
		ht->stail = new_node;
	}
	else
	{
		new_node->sprev = curr->sprev;
		new_node->snext = curr;
		curr->sprev->snext = new_node;
		curr->sprev = new_node;
	}
}

/**
 * create_shash_node - allocates and initializes a new sorted hash node
 * @key: the key string to duplicate
 * @value: the value string to duplicate
 *
 * Return: pointer to the new node, or NULL on failure
 */
shash_node_t *create_shash_node(const char *key, const char *value)
{
	shash_node_t *new_node;
	char *key_copy, *val_copy;

	new_node = malloc(sizeof(shash_node_t));
	if (new_node == NULL)
		return (NULL);

	key_copy = strdup(key);
	val_copy = strdup(value);
	if (key_copy == NULL || val_copy == NULL)
	{
		free(key_copy);
		free(val_copy);
		free(new_node);
		return (NULL);
	}

	new_node->key = key_copy;
	new_node->value = val_copy;
	return (new_node);
}

/**
 * shash_table_set - adds or updates an element in a sorted hash table
 * @ht: pointer to the sorted hash table
 * @key: the key string (cannot be empty)
 * @value: the value associated with the key (must be duplicated)
 *
 * Return: 1 on success, 0 on failure
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	shash_node_t *new_node, *curr;
	char *val_copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(curr->value);
			curr->value = val_copy;
			return (1);
		}
		curr = curr->next;
	}

	new_node = create_shash_node(key, value);
	if (new_node == NULL)
		return (0);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;
	insert_sorted_node(ht, new_node);
	return (1);
}

/**
 * shash_table_get - retrieves a value associated with a key
 * @ht: pointer to the sorted hash table
 * @key: the key to look for
 *
 * Return: the value associated with the element, or NULL if not found
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	unsigned long int index;
	shash_node_t *curr;

	if (ht == NULL || key == NULL || *key == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	curr = ht->array[index];
	while (curr != NULL)
	{
		if (strcmp(curr->key, key) == 0)
			return (curr->value);
		curr = curr->next;
	}

	return (NULL);
}

/**
 * shash_table_print - prints a sorted hash table in ascending key order
 * @ht: pointer to the sorted hash table
 *
 * Return: void
 */
void shash_table_print(const shash_table_t *ht)
{
	shash_node_t *curr;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->shead;
	while (curr != NULL)
	{
		if (printed)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		printed = 1;
		curr = curr->snext;
	}
	printf("}\n");
}

/**
 * shash_table_print_rev - prints a sorted hash table in reverse key order
 * @ht: pointer to the sorted hash table
 *
 * Return: void
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	shash_node_t *curr;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");
	curr = ht->stail;
	while (curr != NULL)
	{
		if (printed)
			printf(", ");
		printf("'%s': '%s'", curr->key, curr->value);
		printed = 1;
		curr = curr->sprev;
	}
	printf("}\n");
}

/**
 * shash_table_delete - deletes a sorted hash table
 * @ht: pointer to the sorted hash table
 *
 * Return: void
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *curr, *temp;

	if (ht == NULL)
		return;

	curr = ht->shead;
	while (curr != NULL)
	{
		temp = curr->snext;
		free(curr->key);
		free(curr->value);
		free(curr);
		curr = temp;
	}
	free(ht->array);
	free(ht);
}
