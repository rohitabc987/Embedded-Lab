#include <stdint.h>
#include "fp.h"

uint32_t fadd(uint32_t a, uint32_t b)
{
    uint32_t e1, e2, m1, m2, e, f, m, shift, c;

    // --- Extract exponents ---
    e1 = (a >> 23) & 0xFF;
    e2 = (b >> 23) & 0xFF;

    // --- Extract mantissas (fraction part) ---
    m1 = a & 0x7FFFFF;
    m2 = b & 0x7FFFFF;

    // --- Add the hidden leading 1 ---
    m1 |= 0x800000;
    m2 |= 0x800000;

    // --- Align exponents by shifting the smaller mantissa ---
    if (e1 > e2) {
        shift = e1 - e2;
        m2 >>= shift;
        e = e1;
    } else if (e2 > e1) {
        shift = e2 - e1;
        m1 >>= shift;
        e = e2;
    } else {
        e = e1;  // both exponents same
    }

    // --- Add mantissas ---
    m = m1 + m2;

    // --- Normalize if overflow in mantissa (carry in bit 24) ---
    if (m & 0x1000000) { // if bit 24 is set
        m >>= 1;
        e++;
    }

    // --- Mask to 23 bits mantissa field ---
    f = m & 0x7FFFFF;

    // --- Reassemble IEEE-754 single precision float ---
    c = (0 << 31) | (e << 23) | f;

    return c;
}

int main(void)
{
    return 0;
}

