
TARGET = EBOOT
OBJS = src/main.o

CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions
ASFLAGS = $(CFLAGS)

BUILD_PRX = 0
PSP_FW_VERSION = 660
PSP_EBOOT_TITLE = Pocket Wrestling

EXTRA_TARGETS = EBOOT.PBP

include $(PSPSDK)/lib/build.mak
