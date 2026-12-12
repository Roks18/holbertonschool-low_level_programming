#include "main.h"

/**
 * read_textfile - reads a text file and prints it
 * @filename: name of the file
 * @letters: number of letters to read
 * Return: number of letters printed, or 0
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	ssize_t r, w;
	char buffer[1024];

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	r = read(fd, buffer, letters > 1024 ? 1024 : letters);
	if (r <= 0)
	{
		close(fd);
		return (0);
	}

	w = write(STDOUT_FILENO, buffer, r);
	close(fd);

	if (w != r)
		return (0);

	return (w);
}
