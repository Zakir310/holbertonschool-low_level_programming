#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define TAILLE 1024

/**
 * fermer - ferme un fichier, ou quitte avec le code 100 si ça échoue
 * @fd: le descripteur de fichier à fermer
 */
void fermer(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copier - copie le contenu d'un fichier dans un autre
 * @fd_from: descripteur du fichier source
 * @fd_to: descripteur du fichier de destination
 * @av: les arguments du programme
 */
void copier(int fd_from, int fd_to, char **av)
{
	char buffer[TAILLE];
	ssize_t lus, ecrits;

	lus = read(fd_from, buffer, TAILLE);
	while (lus > 0)
	{
		ecrits = write(fd_to, buffer, lus);
		if (ecrits != lus)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", av[2]);
			exit(99);
		}
		lus = read(fd_from, buffer, TAILLE);
	}
	if (lus == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", av[1]);
		exit(98);
	}
}

/**
 * main - copie un fichier dans un autre
 * @ac: nombre d'arguments
 * @av: les arguments
 *
 * Return: 0 en cas de succès
 */
int main(int ac, char **av)
{
	int fd_from, fd_to;

	if (ac != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(av[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", av[1]);
		exit(98);
	}

	fd_to = open(av[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", av[2]);
		exit(99);
	}

	copier(fd_from, fd_to, av);
	fermer(fd_from);
	fermer(fd_to);
	return (0);
}
