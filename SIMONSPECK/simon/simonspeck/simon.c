/*
 * simon.c
 * Lightweight block‑cipher “Simon” – reference implementation
 * Originally by Michael Calvin McCoy (MIT license, 2017)
 * Adapted for Arduino / embedded build with separate cipher_constants
 */

#include <stdint.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "simon.h"              /* pulls in cipher_constants.h */

/* --------------------------------------------------------------------------
 * helpers & static tables
 * -------------------------------------------------------------------------*/
#define LSH1(x,ws)  (((x) <<  1) | ((x) >> ((ws) -  1)))
#define LSH2(x,ws)  (((x) <<  2) | ((x) >> ((ws) -  2)))
#define LSH8(x,ws)  (((x) <<  8) | ((x) >> ((ws) -  8)))

#define RSH1(x,ws)  (((x) >>  1) | ((x) << ((ws) -  1)))
#define RSH3(x,ws)  (((x) >>  3) | ((x) << ((ws) -  3)))

static const uint64_t z_arrays[5] = {
    0b0001100111000011010100100010111110110011100001101010010001011111ULL,
    0b0001011010000110010011111011100010101101000011001001111101110001ULL,
    0b0011001101101001111110001000010100011001001011000000111011110101ULL,
    0b0011110000101100111001010001001000000111101001100011010111011011ULL,
    0b0011110111001001010011000011101000000100011011010110011110001011ULL
};

static const uint8_t  simon_rounds[10] = {32, 36, 36, 42, 44, 52, 54, 68, 69, 72};
static const uint8_t  z_assign    [10] = {0, 0, 1, 2, 3, 2, 3, 2, 3, 4};

/* --------------------------------------------------------------------------
 * Simon_Init – generate key schedule & prepare cipher object
 * -------------------------------------------------------------------------*/
uint8_t
Simon_Init(SimSpk_Cipher          *cipher_object,
           cipher_config_t         cipher_cfg,
           cipher_mode_t           c_mode,
           void                   *key,
           uint8_t                *iv,
           uint8_t                *counter)
{
    (void)c_mode; (void)iv; (void)counter;        /* ECB only */

    if (cipher_cfg < cfg_64_32 || cipher_cfg > cfg_256_128) {
        return 1;
    }

    cipher_object->block_size  = block_sizes[cipher_cfg];
    cipher_object->key_size    = key_sizes[cipher_cfg];
    cipher_object->round_limit = simon_rounds[cipher_cfg];
    cipher_object->cipher_cfg  = cipher_cfg;
    cipher_object->z_seq       = z_assign[cipher_cfg];

    const uint8_t  word_size  = cipher_object->block_size >> 1;
    const uint8_t  word_bytes = word_size >> 3;
    const uint16_t key_words  = cipher_object->key_size / word_size;
    const uint64_t mod_mask   = (word_size == 64) ? UINT64_MAX
                                                  : (UINT64_MAX >> (64 - word_size));

    uint64_t sub_keys[4] = {0};
    for (uint16_t i = 0; i < key_words; ++i) {
        memcpy(&sub_keys[i], (uint8_t *)key + (i * word_bytes), word_bytes);
    }
    memcpy(cipher_object->key_schedule, &sub_keys[0], word_bytes);

    const uint64_t c = 0xFFFFFFFFFFFFFFFCULL;

    for (uint8_t r = 0; r < cipher_object->round_limit - 1; ++r) {
        uint64_t tmp1 = RSH3(sub_keys[key_words - 1], word_size);
        if (key_words == 4) { tmp1 ^= sub_keys[1]; }
        uint64_t tmp2 = RSH1(tmp1, word_size);
        tmp1 ^= sub_keys[0] ^ tmp2;
        tmp2  = c ^ ((z_arrays[cipher_object->z_seq] >> (r % 62)) & 1ULL);
        tmp1 ^= tmp2;

        memmove(&sub_keys[0], &sub_keys[1], (key_words - 1) * sizeof(uint64_t));
        sub_keys[key_words - 1] = tmp1 & mod_mask;

        memcpy(cipher_object->key_schedule + ((r + 1) * word_bytes),
               &sub_keys[0], word_bytes);
    }

    if      (cipher_cfg == cfg_64_32)  { cipher_object->encryptPtr = Simon_Encrypt_32;
                                         cipher_object->decryptPtr = Simon_Decrypt_32; }
    else if (cipher_cfg <= cfg_96_48)  { cipher_object->encryptPtr = Simon_Encrypt_48;
                                         cipher_object->decryptPtr = Simon_Decrypt_48; }
    else if (cipher_cfg <= cfg_128_64) { cipher_object->encryptPtr = Simon_Encrypt_64;
                                         cipher_object->decryptPtr = Simon_Decrypt_64; }
    else if (cipher_cfg <= cfg_144_96) { cipher_object->encryptPtr = Simon_Encrypt_96;
                                         cipher_object->decryptPtr = Simon_Decrypt_96; }
    else                               { cipher_object->encryptPtr = Simon_Encrypt_128;
                                         cipher_object->decryptPtr = Simon_Decrypt_128; }

    return 0;
}

/* wrappers */
uint8_t Simon_Encrypt(SimSpk_Cipher c,const void *pt,void *ct)
{ c.encryptPtr(c.round_limit,c.key_schedule,pt,ct); return 0; }

uint8_t Simon_Decrypt(SimSpk_Cipher c,const void *ct,void *pt)
{ c.decryptPtr(c.round_limit,c.key_schedule,ct,pt); return 0; }

/* --------------------------------------------------------------------------
 * 32‑bit helpers – already present
 * -------------------------------------------------------------------------*/
void Simon_Encrypt_32(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{
    const uint8_t w = 16;
    uint16_t y = *(uint16_t *)pt;
    uint16_t x = *(((uint16_t *)pt) + 1);
    const uint16_t *rk = (const uint16_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint16_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    ((uint16_t *)ct)[0] = y;
    ((uint16_t *)ct)[1] = x;
}

void Simon_Decrypt_32(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{
    const uint8_t w = 16;
    uint16_t x = *(uint16_t *)ct;
    uint16_t y = *(((uint16_t *)ct) + 1);
    const uint16_t *rk = (const uint16_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint16_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    ((uint16_t *)pt)[0] = x;
    ((uint16_t *)pt)[1] = y;
}

/* --------------------------------------------------------------------- */
/* 48‑bit helpers – **ADDED back**                                       */
/* --------------------------------------------------------------------- */
void Simon_Encrypt_48(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 24;
    bword_24 intr = *(bword_24 *)pt;
    uint32_t y = intr.data;
    intr = *((bword_24 *)(pt + 3));
    uint32_t x = intr.data;
    const bword_24 *rk3 = (const bword_24 *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint32_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = (t ^ (rk3 + i)->data) & 0xFFFFFFU;
    }
    intr.data = y;
    *(bword_24 *)ct = intr;
    intr.data = x;
    *(bword_24 *)(ct + 3) = intr;
}

void Simon_Decrypt_48(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 24;
    bword_24 intr = *(bword_24 *)ct;
    uint32_t x = intr.data;
    intr = *((bword_24 *)(ct + 3));
    uint32_t y = intr.data;
    const bword_24 *rk3 = (const bword_24 *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint32_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = (t ^ (rk3 + i)->data) & 0xFFFFFFU;
    }
    intr.data = x;
    *(bword_24 *)pt = intr;
    intr.data = y;
    *(bword_24 *)(pt + 3) = intr;
}

/* --------------------------------------------------------------------- */
/* 64‑bit helpers – **ADDED back**                                       */
/* --------------------------------------------------------------------- */
void Simon_Encrypt_64(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 32;
    uint32_t y = *(uint32_t *)pt;
    uint32_t x = *(((uint32_t *)pt) + 1);
    const uint32_t *rk = (const uint32_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint32_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    *(uint32_t *)ct = y;
    *(((uint32_t *)ct) + 1) = x;
}

void Simon_Decrypt_64(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 32;
    uint32_t x = *(uint32_t *)ct;
    uint32_t y = *(((uint32_t *)ct) + 1);
    const uint32_t *rk = (const uint32_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint32_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    *(uint32_t *)pt = x;
    *(((uint32_t *)pt) + 1) = y;
}

/* --------------------------------------------------------------------- */
/* 96‑bit helpers – **ADDED back**                                       */
/* --------------------------------------------------------------------- */
void Simon_Encrypt_96(uint8_t rl,const uint8_t *ks,
                      const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 48;
    bword_48 intr = *(bword_48 *)pt;
    uint64_t y = intr.data;
    intr = *((bword_48 *)(pt + 6));
    uint64_t x = intr.data;
    const bword_48 *rk6 = (const bword_48 *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint64_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = (t ^ (rk6 + i)->data) & 0xFFFFFFFFFFFFULL;
    }
    intr.data = y;
    *(bword_48 *)ct = intr;
    intr.data = x;
    *(bword_48 *)(ct + 6) = intr;
}

void Simon_Decrypt_96(uint8_t rl,const uint8_t *ks,
                      const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 48;
    bword_48 intr = *(bword_48 *)ct;
    uint64_t x = intr.data;
    intr = *((bword_48 *)(ct + 6));
    uint64_t y = intr.data;
    const bword_48 *rk6 = (const bword_48 *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint64_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = (t ^ (rk6 + i)->data) & 0xFFFFFFFFFFFFULL;
    }
    intr.data = x;
    *(bword_48 *)pt = intr;
    intr.data = y;
    *(bword_48 *)(pt + 6) = intr;
}

/* --------------------------------------------------------------------- */
/* 128‑bit helpers – **ADDED back**                                      */
/* --------------------------------------------------------------------- */
void Simon_Encrypt_128(uint8_t rl,const uint8_t *ks,
                       const uint8_t *pt,uint8_t *ct)
{                                            /* ADDED */
    const uint8_t w = 64;
    uint64_t y = *(uint64_t *)pt;
    uint64_t x = *(((uint64_t *)pt) + 1);
    const uint64_t *rk = (const uint64_t *)ks;

    for (uint8_t i = 0; i < rl; ++i) {
        uint64_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    *(uint64_t *)ct = y;
    *(((uint64_t *)ct) + 1) = x;
}

void Simon_Decrypt_128(uint8_t rl,const uint8_t *ks,
                       const uint8_t *ct,uint8_t *pt)
{                                            /* ADDED */
    const uint8_t w = 64;
    uint64_t x = *(uint64_t *)ct;
    uint64_t y = *(((uint64_t *)ct) + 1);
    const uint64_t *rk = (const uint64_t *)ks;

    for (int8_t i = rl - 1; i >= 0; --i) {
        uint64_t t = (LSH1(x,w) & LSH8(x,w)) ^ y ^ LSH2(x,w);
        y = x;
        x = t ^ rk[i];
    }
    *(uint64_t *)pt = x;
    *(((uint64_t *)pt) + 1) = y;
}
