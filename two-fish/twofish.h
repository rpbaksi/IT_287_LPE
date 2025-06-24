// twofish.h
#ifndef TWOFISH_H
#define TWOFISH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "AES.h"   // this brings in BYTE, DWORD, keyInstance, cipherInstance

// exactly the prototypes you need:
int  makeKey(      keyInstance *key,
                   BYTE         direction,
                   int          keyLen,
                   char        *keyMaterial);

int  cipherInit(   cipherInstance *cipher,
                   BYTE            mode,
                   char           *IV);

int  blockEncrypt( cipherInstance *cipher,
                   keyInstance    *key,
                   BYTE           *input,
                   int             inputLen,
                   BYTE           *outBuffer);

int  blockDecrypt( cipherInstance *cipher,
                   keyInstance    *key,
                   BYTE           *input,
                   int             inputLen,
                   BYTE           *outBuffer);

#ifdef __cplusplus
}
#endif

#endif // TWOFISH_H
