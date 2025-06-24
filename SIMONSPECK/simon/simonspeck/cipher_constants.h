#ifndef CIPHER_CONSTANTS_H
#define CIPHER_CONSTANTS_H

#include <stdint.h>          /* <-- fixes uint8_t / uint16_t   */

#ifdef __cplusplus
extern "C" {
#endif

/* ------------- modes ---------------------------------------------------- */
typedef enum {
    ECB_MODE,
    CTR_MODE,
    CBC_MODE,
    CFB_MODE,
    OFB_MODE
} cipher_mode_t;

/* ------------- Simon / Speck variants ----------------------------------- */
typedef enum {
    cfg_64_32,    cfg_72_48,    cfg_96_48,    cfg_96_64,    cfg_128_64,
    cfg_96_96,    cfg_144_96,   cfg_128_128,  cfg_192_128,  cfg_256_128
} cipher_config_t;

/* ------------- tables (defined once in cipher_constants.c) -------------- */
extern const uint8_t  block_sizes[];   /* bits  */
extern const uint16_t key_sizes[];     /* bits  */

/* ------------- generic object shared by Simon / Speck ------------------- */
typedef struct {
    cipher_config_t  cipher_cfg;
    void (*encryptPtr)(uint8_t, const uint8_t *, const uint8_t *, uint8_t *);
    void (*decryptPtr)(uint8_t, const uint8_t *, const uint8_t *, uint8_t *);
    uint16_t key_size;       /* bits */
    uint8_t  block_size;     /* bits */
    uint8_t  round_limit;
    uint8_t  init_vector[16];
    uint8_t  counter[16];
    uint8_t  key_schedule[576];
    uint8_t  alpha, beta;    /* Speck only            */
    uint8_t  z_seq;          /* Simon only            */
} SimSpk_Cipher;

#ifdef __cplusplus
}
#endif
#endif /* CIPHER_CONSTANTS_H */
