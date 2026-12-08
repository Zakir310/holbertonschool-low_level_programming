#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * append_text_to_file - ajoute du texte à la fin d'un fichier
 * @filename: nom du fichier
 * @text_content: texte à ajouter
 *
 * Return: 1 si succès, -1 si erreur
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int fd;
	int longueur = 0;
	ssize_t ecrits;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_WRONLY | O_APPEND);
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
