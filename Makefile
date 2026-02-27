obj-m := hid-sony.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD)/src modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD)/src clean

install:
	sudo cp src/hid-sony.ko.zst /lib/modules/$(shell uname -r)/kernel/drivers/hid/ 2>/dev/null || \
	sudo cp src/hid-sony.ko /lib/modules/$(shell uname -r)/kernel/drivers/hid/
	sudo depmod -a
