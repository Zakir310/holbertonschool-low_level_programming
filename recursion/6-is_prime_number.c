#include "main.h"

/**
 * check_div - cherche un diviseur de n, de façon récursive
 * @n: le nombre à tester
 * @i: le diviseur qu'on essaie
 *
 * Return: 1 si aucun diviseur trouvé, 0 sinon
 */
static int check_div(int n, int i)
{
	if (i > n / i)
		return (1);
	if (n % i == 0)
		return (0);
	return (check_div(n, i + 1));
}

/**
 * is_prime_number - dit si n est un nombre premier
 * @n: le nombre à tester
 *
 * Return: 1 si n est premier, 0 sinon
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	return (check_div(n, 2));
}
