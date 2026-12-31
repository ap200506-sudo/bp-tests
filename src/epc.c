
// This test verifies that the low bits of EPC are hardcoded to zero:
// bit 0 if the C extension is enabled, bits 1:0 otherwise
//

#include <stdint.h>
#include "bp_utils.h"

int main(uint64_t argc, char * argv[]) {
    uint64_t mepc, sepc, misa;

    __asm__ __volatile__ ("csrr  %0, misa": "=r" (misa): :);
    uint64_t expected = (misa & (1 << ('C' - 'A'))) ? -2 : -4;

    uint64_t epc = -1;
    __asm__ __volatile__ ("csrw mepc, %0": : "r" (epc));
    __asm__ __volatile__ ("csrr  %0, mepc": "=r" (mepc): :);
    __asm__ __volatile__ ("csrr  %0, mepc": "=r" (mepc): :);

    if (mepc != expected) bp_finish(-1);

    __asm__ __volatile__ ("csrw sepc, %0": : "r" (epc));
    __asm__ __volatile__ ("csrr  %0, sepc": "=r" (sepc): :);
    __asm__ __volatile__ ("csrr  %0, sepc": "=r" (sepc): :);

    if (sepc != expected) bp_finish(-1);

    return 0;
}

