TITLE_ID = RIPR00001
CONTENT_ID = IV0000-RIPR00001_00-RIPPERMODS000000

TOOLCHAIN = $(OO_PS4_TOOLCHAIN)
LLVM = $(HOME)/llvm18

COMMONFLAGS = -O2 -Wall -std=c11 -fPIC -funwind-tables -D__PS4__
INCLUDES = -I$(TOOLCHAIN)/include -I/usr/include -I/usr/include/x86_64-linux-gnu

# مسیر کتابخانه‌های PS4 (از OpenOrbis)
LIBDIR = -L$(TOOLCHAIN)/lib

# کتابخانه‌های سیستمی PS4
LIBS = -lSceSystemService -lSceUserService -lSceNet -lSceNetCtl -lSceAppInstUtil -lSceAppMgr -lSceKernel -lSceLibKernel -lSceLncUtil

OBJS = main.o

all: eboot.bin

main.o: main.c
	$(LLVM)/bin/clang --target=x86_64-pc-freebsd12-elf $(COMMONFLAGS) $(INCLUDES) -c main.c -o main.o

eboot.bin: $(OBJS)
	$(LLVM)/bin/clang --target=x86_64-pc-freebsd12-elf $(COMMONFLAGS) $(OBJS) $(LIBDIR) $(LIBS) -fuse-ld=lld -o eboot.elf
	$(TOOLCHAIN)/bin/linux/create-fself -in=eboot.elf -out=eboot.bin --paid 0x3800000000000011
	$(TOOLCHAIN)/bin/linux/create-fself -in=eboot.elf -out=eboot.oelf --paid 0x3800000000000011

clean:
	rm -f *.o *.elf eboot.bin eboot.oelf
