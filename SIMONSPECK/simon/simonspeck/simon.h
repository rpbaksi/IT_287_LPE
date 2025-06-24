#ifndef SIMON_H
#define SIMON_H

#include "cipher_constants.h"
#include <stdint.h>                     /* ensure uintX_t visible            */

#ifdef __cplusplus
extern "C" {
#endif

/* helper packed types (unchanged) */
typedef struct _bword_24 { uint32_t data : 24; } bword_24;
typedef struct _bword_48 { uint64_t data : 48; } bword_48;

/* =========================================================
 *  Public API
 * ========================================================= */
uint8_t Simon_Init( SimSpk_Cipher *cipher_object,
                    cipher_config_t cipher_cfg,
                    cipher_mode_t   c_mode,
                    void *key,
                    uint8_t *iv,
                    uint8_t *counter );

uint8_t Simon_Encrypt( SimSpk_Cipher cipher_object,
                       const void *plaintext,
                       void *ciphertext );

uint8_t Simon_Decrypt( SimSpk_Cipher cipher_object,
                       const void *ciphertext,
                       void *plaintext );

/* ----------  round helpers (prototypes must exist!)  ---------- */
void Simon_Encrypt_32(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Encrypt_48(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Encrypt_64(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Encrypt_96(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Encrypt_128(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);

void Simon_Decrypt_32(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Decrypt_48(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Decrypt_64(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Decrypt_96(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
void Simon_Decrypt_128(uint8_t, const uint8_t*, const uint8_t*, uint8_t*);
/* -------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif

#endif /* SIMON_H */
