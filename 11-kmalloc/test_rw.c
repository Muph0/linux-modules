#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MEMSIZE 64

int main()
{

	char *text = malloc(MEMSIZE);
	if (!text) {
		perror("malloc");
		return 1;
	}

	int fd = open("/dev/hello0", O_RDWR);
	if (fd < 0) {
		perror("open");
		return 1;
	}

	sprintf(text, "Hello, world");
	write(fd, text, strlen(text));

	lseek(fd, 0, SEEK_SET);
	memset(text, 0, MEMSIZE);

	read(fd, text, MEMSIZE);
	printf("%s\n", text);

	free(text);
	return 0;
}
