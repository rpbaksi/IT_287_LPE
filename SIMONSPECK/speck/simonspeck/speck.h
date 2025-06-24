#ifndef SPECK_H
#define SPECK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cipher_constants.h"
#include <stdint.h>                     /* keep includes in original order */

/* ——— helper packed types ——— */
typedef struct _bitword24_t { uint32_t data : 24; } bitword24_t;
typedef struct _bytes3_t   { uint8_t  data[3];   } bytes3_t;

typedef struct _bitword48_t { uint64_t data : 48; } bitword48_t;
typedef struct _bytes6_t    { uint8_t  data[6];   } bytes6_t;

/* =========================================================
 *  Public API
 * ========================================================= */

uint8_t Speck_Init( SimSpk_Cipher *cipher_object,
                    cipher_config_t cipher_cfg,
                    cipher_mode_t   c_mode,
                    void *key,
                    uint8_t *iv,
                    uint8_t *counter );

uint8_t Speck_Encrypt( SimSpk_Cipher cipher_object,
                       const void *plaintext,
                       void *ciphertext );

uint8_t Speck_Decrypt( SimSpk_Cipher cipher_object,
                       const void *ciphertext,
                       void *plaintext );

/* ----------  round helpers (prototypes must exist!)  ---------- */
void Speck_Encrypt_32(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Encrypt_48(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Encrypt_64(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Encrypt_96(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Encrypt_128(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);

void Speck_Decrypt_32(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Decrypt_48(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Decrypt_64(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Decrypt_96(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Speck_Decrypt_128(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
/* -------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif
#endif /* SPECK_H */
