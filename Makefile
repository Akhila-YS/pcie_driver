obj-m += pcie.o
KDIR ?= /lib/modules/6.8.0-101-generic/build
all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules
clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean