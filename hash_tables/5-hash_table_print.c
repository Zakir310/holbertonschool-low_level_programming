#include "hash_tables.h"
#include <stdio.h>

/**
 * hash_table_print - affiche une table de hachage
 * @ht: la table de hachage
 *
 * Return: rien
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *node;
	unsigned long int i;
	int first;

	if (!ht)
		return;
	first = 1;
	printf("{");
	for (i = 0; i < ht->size; i++)
	{
		for (node = ht->array[i]; node; node = node->next)
		{
			if (!first)
				printf(", ");
			printf("'%s': '%s'", node->key, node->value);
			first = 0;
		}
	}
	printf("}\n");
}
