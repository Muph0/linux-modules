obj-m += gpioctrl.o

gpioctrl.ko:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: gpioctrl.ko
	sudo insmod gpioctrl.ko

rmmod: gpioctrl.ko
	sudo rmmod gpioctrl.ko
