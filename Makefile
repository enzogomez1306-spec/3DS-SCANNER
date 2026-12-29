include $(DEVKITPRO)/devkitARM/3ds_rules

TARGET := 3ds_scanner_beta
BUILD := build
SOURCES := .
INCLUDES := .

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft

CFLAGS := -O2 -Wall -Wextra -D__3DS__ $(ARCH)
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions
LDFLAGS := -specs=3dsx.specs
LIBS := -lctru -lm

LIBDIRS := $(CTRULIB)
