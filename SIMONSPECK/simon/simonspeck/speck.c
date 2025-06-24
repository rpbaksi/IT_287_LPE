/*
 * speck.c  –  Lightweight block‑cipher “Speck” reference implementation
 * Adapted for Arduino / embedded build (separated cipher_constants)
 * Original code © Michael Calvin McCoy, MIT licence
 */

#include <stdint.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "speck.h"         /* includes cipher_constants.h    */

/* --------------------------------------------------------------------- */
/* helpers */
#define ROTL(x,n,ws)  (((x) >> ((ws) - (n))) | ((x) << (n)))
#define ROTR(x,n,ws)  (((x) << ((ws) - (n))) | ((x) >> (n)))

static const uint8_t speck_rounds[10] = {22,22,23,26,27,28,29,32,33,34};

/* --------------------------------------------------------------------- */
/*   Key schedule / object initialisation                                */
/* --------------------------------------------------------------------- */
uint8_t
Speck_Init(SimSpk_Cipher          *cipher_object,
           cipher_config_t         cipher_cfg,
           cipher_mode_t           c_mode,
           void                   *key,
           uint8_t                *iv,
           uint8_t                *counter)
{
    (void)c_mode; (void)iv; (void)counter;     /* ECB only */

    if (cipher_cfg < cfg_64_32 || cipher_cfg > cfg_256_128) {
        return 1;
    }

    cipher_object->block_size  = block_sizes[cipher_cfg];
    cipher_object->key_size    = key_sizes[cipher_cfg];
    cipher_object->round_limit = speck_rounds[cipher_cfg];
    cipher_object->cipher_cfg  = cipher_cfg;

    const uint8_t  word_size  = cipher_object->block_size >> 1;  /* bits  */
    const uint8_t  word_bytes = word_size >> 3;                  /* bytes */
    const uint16_t key_words  = cipher_object->key_size / word_size;
    const uint64_t mod_mask   = (word_size == 64) ? UINT64_MAX
                                                  : (UINT64_MAX >> (64 - word_size));

    cipher_object->alpha = (cipher_cfg == cfg_64_32) ? 7 : 8;
    cipher_object->beta  = (cipher_cfg == cfg_64_32) ? 2 : 3;

    /* ------------- build key schedule ---------------------------------- */
    uint64_t sub_keys[4] = {0};
    for (uint16_t i = 0; i < key_words; ++i) {
        memcpy(&sub_keys[i], (uint8_t *)key + (i * word_bytes), word_bytes);
    }
    memcpy(cipher_object->key_schedule, &sub_keys[0], word_bytes);   /* K0 */

    for (uint8_t r = 0; r < cipher_object->round_limit - 1; ++r) {

        uint64_t tmp = ROTR(sub_keys[1], cipher_object->alpha, word_size);
        tmp  = (tmp + sub_keys[0]) & mod_mask;
        tmp ^= r;
        uint64_t tmp2 = ROTL(sub_keys[0], cipher_object->beta,  word_size);
        tmp2 ^= tmp;
        sub_keys[0] = tmp2;

        if (key_words != 2) {
            memmove(&sub_keys[1], &sub_keys[2],
                    (key_words - 2) * sizeof(uint64_t));
        }
        sub_keys[key_words - 1] = tmp;

        memcpy(cipher_object->key_schedule + ((r + 1) * word_bytes),
               &sub_keys[0], word_bytes);
    }

    /* function‑table */
    if      (cipher_cfg == cfg_64_32)  { cipher_object->encryptPtr = Speck_Encrypt_32;
                                         cipher_object->decryptPtr = Speck_Decrypt_32; }
    else if (cipher_cfg <= cfg_96_48)  { cipher_object->encryptPtr = Speck_Encrypt_48;
                                         cipher_object->decryptPtr = Speck_Decrypt_48; }
    else if (cipher_cfg <= cfg_128_64) { cipher_object->encryptPtr = Speck_Encrypt_64;
                                         cipher_object->decryptPtr = Speck_Decrypt_64; }
    else if (cipher_cfg <= cfg_144_96) { cipher_object->encryptPtr = Speck_Encrypt_96;
                                         cipher_object->decryptPtr = Speck_Decrypt_96; }
    else                               { cipher_object->encryptPtr = Speck_Encrypt_128;
                                         cipher_object->decryptPtr = Speck_Decrypt_128; }

    return 0;
}

/* --------------------------------------------------------------------- */
/* thin wrappers */
uint8_t Speck_Encrypt(SimSpk_Cipher c,const void *pt,void *ct)
{ c.encryptPtr(c.round_limit,c.key_schedule,pt,ct); return 0; }

uint8_t Speck_Decrypt(SimSpk_Cipher c,const void *ct,void *pt)
{ c.decryptPtr(c.round_limit,c.key_schedule,ct,pt); return 0; }

/* --------------------------------------------------------------------- */
/* 32‑bit helpers – already present                                       */
/* --------------------------------------------------------------------- */
void Speck_Encrypt_32(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{
    const uint8_t w = 16;
    uint16_t y = *(uint16_t *)pt;
    uint16_t x = *(((uint16_t *)pt) + 1);
    const uint16_t *rk = (const uint16_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        x = (ROTR(x,7,w) + y) ^ rk[i];
        y = ROTL(y,2,w) ^ x;
    }
    ((uint16_t *)ct)[0] = y;
    ((uint16_t *)ct)[1] = x;
}

void Speck_Decrypt_32(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{
    const uint8_t w = 16;
    uint16_t y = *(uint16_t *)ct;
    uint16_t x = *(((uint16_t *)ct) + 1);
    const uint16_t *rk = (const uint16_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        y = ROTR((y ^ x),2,w);
        x = ROTL((uint16_t)((x ^ rk[i]) - y),7,w);
    }
    ((uint16_t *)pt)[0] = y;
    ((uint16_t *)pt)[1] = x;
}

/* --------------------------------------------------------------------- */
/* 48‑bit helpers – **ADDED back** to resolve linker errors              */
/* --------------------------------------------------------------------- */
void Speck_Encrypt_48(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 24;
    bytes3_t *p3 = (bytes3_t *)pt;
    uint32_t y = (*(bitword24_t *)p3).data;
    uint32_t x = (*(bitword24_t *)(p3 + 1)).data;
    const bytes3_t *rk3 = (const bytes3_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint32_t rk = (*(bitword24_t *)(rk3 + i)).data;
        x = (ROTR(x,8,w) + y) ^ rk;
        x &= 0x00FFFFFF;
        y = ROTL(y,3,w) ^ x;
        y &= 0x00FFFFFF;
    }
    p3 = (bytes3_t *)ct;
    *(bytes3_t *)&y = *p3, *p3 = *(bytes3_t *)&y;
    *(bytes3_t *)(ct + 3) = *(bytes3_t *)&x;
}

void Speck_Decrypt_48(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 24;
    bytes3_t *c3 = (bytes3_t *)ct;
    uint32_t y = (*(bitword24_t *)c3).data;
    uint32_t x = (*(bitword24_t *)(c3 + 1)).data;
    const bytes3_t *rk3 = (const bytes3_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint32_t rk = (*(bitword24_t *)(rk3 + i)).data;
        y = ROTR((y ^ x),3,w) & 0x00FFFFFF;
        x = ROTL(((x ^ rk) - y) & 0x00FFFFFF,8,w) & 0x00FFFFFF;
    }
    bytes3_t *p3 = (bytes3_t *)pt;
    *p3 = *(bytes3_t *)&y;
    *(bytes3_t *)(pt + 3) = *(bytes3_t *)&x;
}

/* --------------------------------------------------------------------- */
/* 64‑bit helpers – **ADDED back**                                       */
/* --------------------------------------------------------------------- */
void Speck_Encrypt_64(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 32;
    uint32_t y = *(uint32_t *)pt;
    uint32_t x = *(((uint32_t *)pt) + 1);
    const uint32_t *rk = (const uint32_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        x = (ROTR(x,8,w) + y) ^ rk[i];
        y = ROTL(y,3,w) ^ x;
    }
    *(uint32_t *)ct = y;
    *(((uint32_t *)ct) + 1) = x;
}

void Speck_Decrypt_64(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 32;
    uint32_t y = *(uint32_t *)ct;
    uint32_t x = *(((uint32_t *)ct) + 1);
    const uint32_t *rk = (const uint32_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        y = ROTR((y ^ x),3,w);
        x = ROTL(((x ^ rk[i]) - y),8,w);
    }
    *(uint32_t *)pt = y;
    *(((uint32_t *)pt) + 1) = x;
}

/* --------------------------------------------------------------------- */
/* 96‑bit helpers – **ADDED back**                                       */
/* --------------------------------------------------------------------- */
void Speck_Encrypt_96(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 48;
    bytes6_t *p6 = (bytes6_t *)pt;
    uint64_t y = (*(bitword48_t *)p6).data;
    uint64_t x = (*(bitword48_t *)(p6 + 1)).data;
    const bytes6_t *rk6 = (const bytes6_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint64_t rk = (*(bitword48_t *)(rk6 + i)).data;
        x = (ROTR(x,8,w) + y) ^ rk;
        x &= 0xFFFFFFFFFFFFULL;
        y = ROTL(y,3,w) ^ x;
        y &= 0xFFFFFFFFFFFFULL;
    }
    p6 = (bytes6_t *)ct;
    *p6 = *(bytes6_t *)&y;
    *(bytes6_t *)(ct + 6) = *(bytes6_t *)&x;
}

void Speck_Decrypt_96(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 48;
    bytes6_t *c6 = (bytes6_t *)ct;
    uint64_t y = (*(bitword48_t *)c6).data;
    uint64_t x = (*(bitword48_t *)(c6 + 1)).data;
    const bytes6_t *rk6 = (const bytes6_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint64_t rk = (*(bitword48_t *)(rk6 + i)).data;
        y = ROTR((y ^ x),3,w) & 0xFFFFFFFFFFFFULL;
        x = ROTL(((x ^ rk) - y) & 0xFFFFFFFFFFFFULL,8,w) & 0xFFFFFFFFFFFFULL;
    }
    bytes6_t *p6 = (bytes6_t *)pt;
    *p6 = *(bytes6_t *)&y;
    *(bytes6_t *)(pt + 6) = *(bytes6_t *)&x;
}

/* --------------------------------------------------------------------- */
/* 128‑bit helpers – **ADDED back**                                      */
/* --------------------------------------------------------------------- */
void Speck_Encrypt_128(uint8_t rl,const uint8_t *ks,
                       const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 64;
    uint64_t y = *(uint64_t *)pt;
    uint64_t x = *(((uint64_t *)pt) + 1);
    const uint64_t *rk = (const uint64_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        x = (ROTR(x,8,w) + y) ^ rk[i];
        y = ROTL(y,3,w) ^ x;
    }
    *(uint64_t *)ct = y;
    *(((uint64_t *)ct) + 1) = x;
}

void Speck_Decrypt_128(uint8_t rl,const uint8_t *ks,
                       const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 64;
    uint64_t y = *(uint64_t *)ct;
    uint64_t x = *(((uint64_t *)ct) + 1);
    const uint64_t *rk = (const uint64_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        y = ROTR((y ^ x),3,w);
        x = ROTL(((x ^ rk[i]) - y),8,w);
    }
    *(uint64_t *)pt = y;
    *(((uint64_t *)pt) + 1) = x;
}
