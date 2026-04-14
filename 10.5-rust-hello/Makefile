MOD_NAME := rust_hello

obj-m += $(MOD_NAME).o

# NOTE: to make this requires a kernel built with clang and CONFIG_RUST=y

$(MOD_NAME).ko: $(MOD_NAME).rs Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) CC=clang modules
	@modinfo $@

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean

insmod: $(MOD_NAME).ko
	sudo insmod $<

rmmod:
	sudo rmmod $(MOD_NAME).ko
