#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv)
{
	int fd;

	if (argc < 2) {
		printf("Missing argument: file name");
		return -1;
	}

	fd = open(argv[1], O_RDONLY);
	if (fd < 0) {
		perror("open");
		return fd;
	}
	close(fd);

	fd = open(argv[1], O_RDWR | O_SYNC);
	if (fd < 0) {
		perror("open");
		return fd;
	}
	close(fd);

	fd = open(argv[1], O_WRONLY | O_NONBLOCK);
	if (fd < 0) {
		perror("open");
		return fd;
	}
	close(fd);

	return 0;
}