obj-m += rw_cdev.o

rw_cdev.ko: rw_cdev.c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: rw_cdev.ko
	sudo insmod $<

rmmod:
	sudo rmmod rw_cdev.ko
