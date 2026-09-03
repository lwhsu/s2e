# Copyright (c) 2019, Cyberhaven
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

TARGET=basic24-mmio-store
SOURCE=main.c

GCC_LINUX=gcc
CC_FREEBSD=cc

CFLAGS:=-O0 -g -Wall -std=gnu99 -D_FILE_OFFSET_BITS=64 $(CFLAGS)

linux64-$(TARGET): $(SOURCE)
	$(GCC_LINUX) -m64 $(CFLAGS) -o "$@" "$^"

linux32-$(TARGET): $(SOURCE)
	$(GCC_LINUX) -m32 $(CFLAGS) -o "$@" "$^"

freebsd64-$(TARGET): $(SOURCE)
	$(CC_FREEBSD) -m64 $(CFLAGS) -o "$@" "$^"

# Only the targets the host toolchain can build
ifeq ($(shell uname -s),FreeBSD)
TARGETS=freebsd64-$(TARGET)
else
TARGETS=linux64-$(TARGET) linux32-$(TARGET)
endif

all: $(TARGETS)
clean:
	rm -f $(TARGETS)
