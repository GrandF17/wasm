#include <stdint.h>
#include <string.h>
#include <emscripten.h>

extern "C" {

/**
 * XOR of 16-byte blocks
 *
 * out, a, b - pointers in WASM-memo
 * constant-time, without UB
 */
EMSCRIPTEN_KEEPALIVE
void xor16_safe(uint8_t* out,
                const uint8_t* a,
                const uint8_t* b)
{
    uint64_t x0, x1, y0, y1;

    memcpy(&x0, a,     8);
    memcpy(&x1, a + 8, 8);
    memcpy(&y0, b,     8);
    memcpy(&y1, b + 8, 8);

    x0 ^= y0;
    x1 ^= y1;

    memcpy(out,     &x0, 8);
    memcpy(out + 8, &x1, 8);
}

/**
 * mul in GF(2^8) with AES polynom x^8 + x^4 + x^3 + x + 1
 */
uint8_t gf_mul(uint8_t a, uint8_t b) {
    uint8_t p = 0;
    for (int i = 0; i < 8; i++) {
        p ^= (-(b & 1) & a);
        uint8_t hi_bit_set = a & 0x80;
        a <<= 1;
        if (hi_bit_set) a ^= 0x1b; // AES poly
        b >>= 1;
    }
    return p;
}

/**
 * elevation to 254 to count inverse element x^-1 in GF(2^8)
 */
uint8_t gf_inv(uint8_t x) {
    uint8_t t0 = x;
    uint8_t t1 = gf_mul(t0, t0); // x^2
    uint8_t t2 = gf_mul(t1, t0); // x^3
    uint8_t t3 = gf_mul(t2, t2); // x^6
    uint8_t t4 = gf_mul(t3, t3); // x^12
    uint8_t t5 = gf_mul(t4, t2); // x^15

    /** elevation to 254 through consistent multiplication */
    uint8_t r = t5;
    for (int i = 0; i < 8; i++) {
        /** fast exponentiation */
        r = gf_mul(r, r);
    }
    return r;
}

/**
 * affine transformation AES S-box
 */
uint8_t affine(uint8_t x) {
    uint8_t y = x;
    y ^= (x << 1) | (x >> 7);
    y ^= (x << 2) | (x >> 6);
    y ^= (x << 3) | (x >> 5);
    y ^= (x << 4) | (x >> 4);
    y ^= 0x63; // AES constant
    return y;
}

EMSCRIPTEN_KEEPALIVE
uint8_t sbox(uint8_t x) {
    uint8_t inv = (x == 0) ? 0 : gf_inv(x);
    return affine(inv);
}

/**
 * inverse S-box (Inv-S-box)
 * inverse affine + inverse GF(2^8) multiplication
 */
uint8_t inv_affine(uint8_t x) {
    /** inverse constant (0x63^-1 in affine matrix) */
    uint8_t y = x ^ 0x05;

    y ^= (y << 1) | (y >> 7);
    y ^= (y << 3) | (y >> 5);
    y ^= (y << 6) | (y >> 2);
    return y;
}

EMSCRIPTEN_KEEPALIVE
uint8_t inv_sbox(uint8_t x) {
    uint8_t y = inv_affine(x);
    return (y == 0) ? 0 : gf_inv(y);
}

}