include $(DEVKITPRO)/devkitARM/3ds_rules

TARGET := 3ds_scanner_beta
BUILD := build
SOURCES := .
INCLUDES := .
CFLAGS := -O2 -Wall -Wextra -D__3DS__
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions
LDFLAGS := -specs=3dsx.specs
LIBS := -lctru -lm

include $(BUILD_RULES)
