# file: Makefile — Theos KEXT, arm64e, iOS 26–27 rootless
TARGET  := iphone:clang:latest:26.0
ARCHS   := arm64e

include $(THEOS)/makefiles/common.mk

KEXT_NAME := Ch3ckmat3
Ch3ckmat3_FILES   := Ch3ckmat3.cpp
Ch3ckmat3_CFLAGS  := -std=c++17 -Wall -Wextra \
                     -DKERNEL -DKERNEL_PRIVATE \
                     -DDRIVER_PRIVATE -DAPPLE \
                     -D__APPLE_API_PRIVATE
# arm64e PAC — do not disable; build against authenticated pointers
Ch3ckmat3_LDFLAGS := -Xlinker -kext

include $(THEOS)/makefiles/kext.mk
