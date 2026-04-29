obj-m += mybutton.o

all:
	make -C /lib/modules/5.10.0/build M=$(PWD) modules

clean:
	make -C /lib/modules/5.10.0/build m=$(PWD) clean
