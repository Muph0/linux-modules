#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define MEMSIZE 64

int main()
{
	int fd = open("/dev/hello0", O_RDWR);
	if (fd < 0) {
		perror("open");
		return 1;
	}

	char c = 123;
	int i = 5678, status;

	status = ioctl(fd, 1, NULL);
	printf("ioctl(fd, 1, NULL) = %d\n", status);

	status = ioctl(fd, 1234, &c);
	printf("ioctl(fd, 1, &c) = %d\n", status);

	status = ioctl(fd, 98765431, &i);
	printf("ioctl(fd, 1, &c) = %d\n", status);

	return 0;
}
