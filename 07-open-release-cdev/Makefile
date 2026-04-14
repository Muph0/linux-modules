obj-m += open_release_cdev.o

all: open_release_cdev.ko test_io

test_io: test_io.c
	cc $< -o $@

open_release_cdev.ko: open_release_cdev.c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
	rm test_io

insmod: open_release_cdev.ko
	sudo insmod $<

rmmod:
	sudo rmmod open_release_cdev.ko
