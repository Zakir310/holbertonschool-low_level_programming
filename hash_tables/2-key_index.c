#include "hash_tables.h"

/**
 * key_index - donne l'index d'une cle dans le tableau
 * @key: la cle
 * @size: taille du tableau de la table de hachage
 *
 * Return: l'index ou stocker la paire cle/valeur
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
