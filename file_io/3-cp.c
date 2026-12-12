#include "main.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * write_buffer - writes all the data in a buffer
 * @fd: file descriptor
 * @buffer: data to write
 * @size: number of bytes to write
 * Return: 1 on success, -1 on failure
 */
int write_buffer(int fd, char *buffer, ssize_t size)
{
	ssize_t w;
	size_t total = 0;

	while (total < (size_t)size)
	{
		w = write(fd, buffer + total, size - total);
		if (w <= 0)
			return (-1);
		total += w;
	}

	return (1);
}

/**
 * copy_file - copies the content between two files
 * @fd_from: source file descriptor
 * @fd_to: destination file descriptor
 * @from: source file name
 * @to: destination file name
 */
void copy_file(int fd_from, int fd_to, char *from, char *to)
{
	char buffer[1024];
	ssize_t r;

	while ((r = read(fd_from, buffer, 1024)) > 0)
	{
		if (write_buffer(fd_to, buffer, r) == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", to);
			close(fd_from);
			close(fd_to);
			exit(99);
		}
	}

	if (r == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", from);
		close(fd_from);
		close(fd_to);
		exit(98);
	}

	if (close(fd_from) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_from);
		exit(100);
	}

	if (close(fd_to) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd_to);
		exit(100);
	}
}

/**
 * main - copies a file into another file
 * @argc: number of arguments
 * @argv: arguments
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}

	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close(fd_from);
		exit(99);
	}

	copy_file(fd_from, fd_to, argv[1], argv[2]);

	return (0);
}
