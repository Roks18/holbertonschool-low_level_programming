#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * This function should use the hash_djb2 function that you wrote earlier
 * size is the size of the array of the hash table
 * where key is the key
 *
 * Returns the index at which the key/value pair should be stored in the array of the hash table
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{

	return (hash_djb2(key)% size);
}
