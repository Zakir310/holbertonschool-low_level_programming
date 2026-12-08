#include "main.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * read_textfile - lit un fichier texte et l'affiche sur la sortie standard
 * @filename: nom du fichier
 * @letters: nombre de lettres à lire
 *
 * Return: nombre de lettres affichées, ou 0 en cas d'erreur
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	ssize_t lus, ecrits;
	char *buffer;

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	buffer = malloc(letters);
	if (buffer == NULL)
	{
		close(fd);
		return (0);
	}

	lus = read(fd, buffer, letters);
	if (lus == -1)
	{
		free(buffer);
		close(fd);
		return (0);
	}

	ecrits = write(STDOUT_FILENO, buffer, lus);
	free(buffer);
	close(fd);

	if (ecrits == -1 || ecrits != lus)
		return (0);

	return (ecrits);
}
