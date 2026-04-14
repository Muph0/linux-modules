MOD_NAME := my_device_driver

obj-m += $(MOD_NAME).o

all: $(MOD_NAME).ko my_overlay.dtbo

$(MOD_NAME).ko: $(MOD_NAME).c Makefile
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) LLVM=1 modules
	@modinfo $@

clean:
	mv compile_commands.json compile_commands.keep
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
	rm -f test.out *.dtbo
	mv compile_commands.keep compile_commands.json

%.dtbo: %.dts
	dtc -I dts -O dtb -o $@ $<

insmod: $(MOD_NAME).ko my_overlay.dtbo
	sudo insmod $<
	sleep 1
	sudo dtoverlay my_overlay.dtbo

rmmod:
	sudo dtoverlay -R my_overlay
	sleep 1
	sudo rmmod $(MOD_NAME).ko
