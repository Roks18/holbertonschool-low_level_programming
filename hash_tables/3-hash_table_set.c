#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"
/**
 * Where ht is the hash table you want to add or update the key/value to
 * key is the key. key can not be an empty string
 * and value is the value associated with the key. value must be duplicated. value can be an empty string
 *
 * Returns: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{	

	unsigned long int index;
	hash_node_t *new_node;
	hash_node_t *current;
	char *new_value;

	if (ht == NULL || key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((unsigned char *)key, ht->size);

	current = ht->array[index];

	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			new_value = malloc(strlen(value) + 1);
			if (new_value == NULL)
				return (0);

			strcpy(new_value, value);
			free(current->value);
			current->value = new_value;

			return (1);
		}
		current = current->next;
	}

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
		return (0);

	new_node->key = malloc(strlen(key) + 1);
	if (new_node->key == NULL)
	{
		free(new_node);
		return (0);
	}

	strcpy(new_node->key, key);

	new_node->value = malloc(strlen(value) + 1);
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (0);
	}

	strcpy(new_node->value, value);

	new_node->next = ht->array[index];
	ht->array[index] = new_node;

	return (1);
}	
