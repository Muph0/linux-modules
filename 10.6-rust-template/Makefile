MOD_NAME := kmodule.rs

obj-m += $(MOD_NAME).o

# NOTE: to make this requires a kernel built with clang and CONFIG_RUST=y

$(MOD_NAME).ko: $(MOD_NAME).rs Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 modules
	@modinfo $@

insmod: $(MOD_NAME).ko
	sudo insmod $<

rmmod:
	sudo rmmod $(MOD_NAME).ko

rust-analyzer:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 rust-analyzer
	./patch-rust-project.sh

%:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 $@
