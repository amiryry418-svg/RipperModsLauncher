TITLE_ID = RIPR00001
CONTENT_ID = IV0000-RIPR00001_00-RIPPERMODS000000

TOOLCHAIN = $(OO_PS4_TOOLCHAIN)
COMMONFLAGS = -O2 -Wall -std=c11
INCLUDES = -I$(TOOLCHAIN)/include -I/usr/include -I/usr/include/x86_64-linux-gnu

LIBS = -lSceSystemService -lSceUserService -lSceNet -lSceNetCtl -lSceAppInstUtil -lSceAppMgr -lSceKernel -lSceLibKernel

OBJS = main.o

all: eboot.bin

main.o: main.c
	$(HOME)/llvm18/bin/clang --target=x86_64-sie-ps4 $(COMMONFLAGS) $(INCLUDES) -c main.c -o main.o

eboot.bin: $(OBJS)
	$(HOME)/llvm18/bin/clang --target=x86_64-sie-ps4 $(COMMONFLAGS) $(OBJS) $(LIBS) -o eboot.elf
	$(TOOLCHAIN)/bin/linux/create-fself -in=eboot.elf -out=eboot.bin --paid 0x3800000000000011
	$(TOOLCHAIN)/bin/linux/create-fself -in=eboot.elf -out=eboot.oelf --paid 0x3800000000000011

clean:
	rm -f *.o *.elf eboot.bin eboot.oelf
