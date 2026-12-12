#include "main.h"
#include <stdio.h>
#include <stdlib.h>
/**
 * read_textfile - reads a text file and prints it
 * @filename: name of the file
 * @letters: number of letters to read
 *
 * Return: number of letters printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	ssize_t r;
	ssize_t w;
	size_t total;
	char buffer[1024];

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	total = 0;

	while (total < letters)
	{
		size_t to_read;

		to_read = letters - total;
		if (to_read > 1024)
			to_read = 1024;

		r = read(fd, buffer, to_read);

		if (r == -1)
		{
			close(fd);
			return (0);
		}

		if (r == 0)
			break;

		w = write(STDOUT_FILENO, buffer, r);

		if (w != r)
		{
			close(fd);
			return (0);
		}

		total = total + r;
	}

	close(fd);
	return (total);
}
