/* mars.h */ 
#ifndef MARS_H
#define MARS_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MARS_BLOCK_SIZE 16
/* Initialize the 128-bit key (16 bytes) into MARS subkeys */
void mars_init_key(const uint8_t* key, size_t keyLen);
/* Encrypt one 16-byte block (in) to (out) */
void mars_encrypt_block(const uint8_t in[16], uint8_t out[16]);
/* Decrypt one 16-byte block (in) to (out) */
void mars_decrypt_block(const uint8_t in[16], uint8_t out[16]);

#ifdef __cplusplus
}
#endif 
#endif // MARS_H
