#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

/**
 * copy_data - Copy bytes between two open files
 * @src: Source descriptor
 * @dst: Destination descriptor
 *
 * Return: 0 on success, 98 on read error, 99 on write error
 */
static int copy_data(int src, int dst)
{
	char buffer[1024];
	ssize_t n, sent, count;

	while ((n = read(src, buffer, sizeof(buffer))) > 0)
	{
		sent = 0;
		while (sent < n)
		{
			count = write(dst, buffer + sent, n - sent);
			if (count <= 0)
				return (99);
			sent += count;
		}
	}
	if (n < 0)
		return (98);
	return (0);
}

/**
 * main - Copy one file to another
 * @argc: Argument count
 * @argv: Program name and file paths
 *
 * Return: 0 on success or an error code from 97 to 100
 */
int main(int argc, char **argv)
{
	int src, dst = -1, status = 98, failed = -1;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		return (97);
	}
	src = open(argv[1], O_RDONLY);
	if (src >= 0)
	{
		dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
		status = 99;
		if (dst >= 0)
			status = copy_data(src, dst);
		if (close(src) == -1)
			failed = src;
		if (dst >= 0 && close(dst) == -1)
			failed = dst;
	}
	if (status == 98)
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
	else if (status == 99)
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
	else if (failed >= 0)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", failed);
		return (100);
	}
	return (status);
}
