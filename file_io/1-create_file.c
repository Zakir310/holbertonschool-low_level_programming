#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * create_file - crée un fichier et y écrit du texte
 * @filename: nom du fichier à créer
 * @text_content: texte à écrire dans le fichier
 *
 * Return: 1 si succès, -1 si erreur
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	int longueur = 0;
	ssize_t ecrits;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	if (text_content != NULL)
	{
		while (text_content[longueur] != '\0')
			longueur++;

		ecrits = write(fd, text_content, longueur);
		if (ecrits == -1 || ecrits != longueur)
		{
			close(fd);
			return (-1);
		}
	}

	close(fd);
	return (1);
}
