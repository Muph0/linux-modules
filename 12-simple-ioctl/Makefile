MOD_NAME := kmodule

obj-m += $(MOD_NAME).o


$(MOD_NAME).ko: $(MOD_NAME).c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: $(MOD_NAME).ko
	sudo insmod $<

rmmod:
	sudo rmmod $(MOD_NAME).ko
