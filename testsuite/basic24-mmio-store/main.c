// Copyright (c) 2026 Li-Wen Hsu
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/// @file
/// Stores a symbolic value to a device register. KLEE calls native code for the
/// store and forks the state for each value. A forked state repeats the store
/// when it becomes active, after the state switch has flushed the TLB. Each path
/// then writes to a page of RAM that uses the same TLB entry as the register, so
/// a store that trusts the old entry goes to the wrong page.
///
/// The register is the comparator of the third HPET timer, mapped through
/// /dev/mem.

#include <fcntl.h>
#include <s2e/s2e.h>
#include <stdint.h>
#include <sys/mman.h>

#define GUEST_PAGE_SIZE        4096
#define HPET_BASE              0xfed00000
#define HPET_TIMER2_COMPARATOR 0x148

// The TLB has 1024 entries. Addresses that are this far apart use the same one.
#define TLB_REACH (1024 * GUEST_PAGE_SIZE)

int main(int argc, char **argv) {
    // The target runs as root, see fix-config.sh.
    int fd = open("/dev/mem", O_RDWR);
    if (fd < 0) {
        s2e_printf("FAILED: could not open /dev/mem\n");
        return 1;
    }

    void *hpet = mmap(NULL, GUEST_PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, HPET_BASE);
    void *ram = mmap(NULL, 2 * TLB_REACH, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (hpet == MAP_FAILED || ram == MAP_FAILED) {
        s2e_printf("FAILED: could not map the memory\n");
        return 1;
    }

    volatile uint32_t *reg = (void *) ((uintptr_t) hpet + HPET_TIMER2_COMPARATOR);
    volatile uint32_t *alias = (void *) ((uintptr_t) ram + ((uintptr_t) hpet - (uintptr_t) ram) % TLB_REACH);
    *alias = 0;

    uint32_t value = 0;
    s2e_make_symbolic(&value, sizeof(value), "value");
    value &= 3;

    *reg = value;
    *alias += 1;

    // The store picked one value for this path.
    s2e_concretize(&value, sizeof(value));

    if (*reg != value || *alias != 1) {
        s2e_printf("FAILED: stored %#x, the register has %#x and the RAM page has %#x\n", value, *reg, *alias);
        return 1;
    }

    s2e_printf("Stored value %u\n", value);
    return 0;
}
