#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "my_ioctl.h"


int main(int argc, char **argv)
{
	int fd = open("/dev/hello0", O_RDWR);
	if (fd < 0) {
		perror("open");
		return 1;
	}

	int answer, status;
	struct mystruct s;

	switch (argc) {
	case 1:
		status = ioctl(fd, RD_VAL, &answer);
		if (status)
			perror("ioctl");
		printf("the answer is %d\n", answer);
		break;

	case 2:
		answer = atoi(argv[1]);
		status = ioctl(fd, WR_VAL, &answer);
		if (status)
			perror("ioctl");
		break;

	case 3:
		s.repeat = atoi(argv[1]);
		strcpy(s.name, argv[2]);
		status = ioctl(fd, GREET, &s);
		if (status)
			perror("ioctl");
		break;

	default:
		status = ioctl(fd, 1234, NULL);
		if (status)
			perror("ioctl");
		break;
	}

	return 0;
}
