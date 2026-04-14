obj-m += hello_cdev.o

hello_cdev.ko: hello_cdev.c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: hello_cdev.ko
	sudo insmod $<

rmmod:
	sudo rmmod hello_cdev.ko
