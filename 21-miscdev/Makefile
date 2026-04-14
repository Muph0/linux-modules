obj-m += hello_miscdev.o

hello_miscdev.ko: hello_miscdev.c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 modules
	@modinfo $@

clean:
	mv compile_commands.json compile_commands.keep
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 clean
	rm -f test.out
	mv compile_commands.keep compile_commands.json

insmod: hello_miscdev.ko
	sudo insmod $<

rmmod:
	sudo rmmod hello_miscdev.ko
