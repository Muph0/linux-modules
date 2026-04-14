obj-m += manual_cdev.o

manual_cdev.ko: manual_cdev.c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: manual_cdev.ko
	sudo insmod $<

rmmod:
	sudo rmmod manual_cdev.ko
