#pragma once

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus 
extern "C" {
#endif

struct chacha20_context
{
    uint32_t keystream32[16];
    size_t position;

    uint8_t key[32];
    uint8_t nonce[12];
    uint32_t counter;        // Changed from uint64_t to uint32_t

    uint32_t state[16];
};

// Initialize the context with a 32-byte key, 12-byte nonce, and a 32-bit counter.
void chacha20_init_context(struct chacha20_context *ctx, uint8_t key[], uint8_t nonce[], uint32_t counter);

// XOR n_bytes from the keystream into the provided buffer (in-place encryption/decryption).
void chacha20_xor(struct chacha20_context *ctx, uint8_t *bytes, size_t n_bytes);

#ifdef __cplusplus 
}
#endif
