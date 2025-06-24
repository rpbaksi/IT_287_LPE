#include <Arduino.h>
#include <string.h>
#include <stdlib.h>

#include "cipher_constants.h"
#include "speck.h"

/* Test parameters */
#define BLOCK_SIZE  16
#define NUM_LOOPS   1000000
/*Claytons awesome*/

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Starting Speck‑256/128 benchmark (ECB‑mode)");

  const char *msg =
      "I am honored to be with you today at your commencement from one of the "
      "finest universities in the world. I never graduated from college. Truth "
      "be told, this is the closest I've ever gotten to a college graduation. "
      "Today I want to tell you three stories from my life. That's it. No big "
      "deal. Just three stories. The first story is about connecting the dots. "
      "I dropped out of Reed College after the first 6 months, but then stayed "
      "around as";

  size_t msg_len     = strlen(msg);
  size_t padded_len  = ((msg_len + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE;

  uint8_t *plain  = (uint8_t*)malloc(padded_len);
  uint8_t *cipher = (uint8_t*)malloc(padded_len);
  uint8_t *dec    = (uint8_t*)malloc(padded_len);

  memset(plain, 0, padded_len);
  memcpy(plain, msg, msg_len);

  uint8_t key[32] = {0};        /* 256‑bit all‑zero key */
  uint8_t iv[16]  = {0};
  uint8_t ctr[16] = {0};

  SimSpk_Cipher ctx;
  if (Speck_Init(&ctx, cfg_256_128, ECB_MODE, key, iv, ctr) != 0) {
    Serial.println("Speck_Init failed");
    while (1);
  }

  /* single encrypt/decrypt for correctness */
  for (size_t i = 0; i < padded_len; i += BLOCK_SIZE)
      Speck_Encrypt(ctx, plain + i, cipher + i);

  for (size_t i = 0; i < padded_len; i += BLOCK_SIZE)
      Speck_Decrypt(ctx, cipher + i, dec + i);

  dec[msg_len] = '\0';
  Serial.print("Decrypted: ");
  Serial.println((char*)dec);

  /* benchmark */
  unsigned long t0 = micros();
  for (int n = 0; n < NUM_LOOPS; ++n) {
      Speck_Init(&ctx, cfg_256_128, ECB_MODE, key, iv, ctr);
      for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
          Speck_Encrypt(ctx, plain + i, cipher + i);
          Speck_Decrypt(ctx, cipher + i, dec   + i);
      }
  }
  unsigned long elapsed = micros() - t0;
  Serial.print("Elapsed (ms): ");
  Serial.println(elapsed / 1000.0, 3);

  free(plain); free(cipher); free(dec);
}

void loop() {}
