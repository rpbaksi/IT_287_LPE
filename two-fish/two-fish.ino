#include <Arduino.h>
#include <string.h>
#include <stdlib.h>
#include "twofish.h"   // contains only extern "C" { AES.h }

#undef BLOCK_SIZE
#define BLOCK_SIZE 16      // bytes
#define KEY_BITS   192     // bits
#define NUM_LOOPS  10000000  // iterations

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starting Twofish-192 Test on STM32");

  // --- Initialize Twofish in ECB mode ---
  cipherInstance cipherI;
  keyInstance    keyI;
  if (cipherInit(&cipherI, MODE_ECB, (char*)"") <= 0) {
    Serial.println("cipherInit() failed.");
    while (1);
  }

  // --- Prepare a 256-bit all-zero key ---
  if (makeKey(&keyI, DIR_ENCRYPT, KEY_BITS, NULL) <= 0) {
    Serial.println("makeKey() failed.");
    while (1);
  }
  for (int w = 0; w < (KEY_BITS/32); ++w) {
    keyI.key32[w] = 0;
  }
  if (reKey(&keyI) <= 0) {
    Serial.println("reKey() failed.");
    while (1);
  }

  // --- Plaintext and padding ---
  const char *plain =
    "I am honored to be with you today at your commencement from one of the "
    "finest universities in the world. I never graduated from college. Truth "
    "be told, this is the closest I've ever gotten to a college graduation. "
    "Today I want to tell you three stories from my life. That's it. No big "
    "deal. Just three stories. The first story is about connecting the dots. "
    "I dropped out of Reed College after the first 6 months, but then stayed "
    "around as";
  size_t input_len  = strlen(plain);
  size_t padded_len = ((input_len + BLOCK_SIZE - 1) / BLOCK_SIZE) * BLOCK_SIZE;

  uint8_t *input     = (uint8_t*) malloc(padded_len);
  uint8_t *encrypted = (uint8_t*) malloc(padded_len);
  uint8_t *decrypted = (uint8_t*) malloc(padded_len);
  if (!input || !encrypted || !decrypted) {
    Serial.println("Memory allocation failed");
    while (1);
  }
  memset(input, 0, padded_len);
  memcpy(input, plain, input_len);

  // --- One-shot encrypt & decrypt ---
  for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
    if (blockEncrypt(&cipherI, &keyI,
                     input + i, BLOCK_SIZE*8,
                     encrypted + i) <= 0 ||
        blockDecrypt(&cipherI, &keyI,
                     encrypted + i, BLOCK_SIZE*8,
                     decrypted + i) <= 0) {
      Serial.println("One-shot E/D failed");
      while (1);
    }
  }
  decrypted[input_len] = '\0';
  Serial.print("Decrypted Message: ");
  Serial.println((char*)decrypted);

  // --- Benchmark ---
  unsigned long start = micros();
  for (int loop = 0; loop < NUM_LOOPS; ++loop) {
    for (size_t i = 0; i < padded_len; i += BLOCK_SIZE) {
      blockEncrypt(&cipherI, &keyI,
                   input + i, BLOCK_SIZE*8,
                   encrypted + i);
      blockDecrypt(&cipherI, &keyI,
                   encrypted + i, BLOCK_SIZE*8,
                   decrypted + i);
    }
  }
  unsigned long delta = micros() - start;
  Serial.print("Total Time (ms) for ");
  Serial.print(NUM_LOOPS);
  Serial.print(" iterations: ");
  Serial.println(delta / 1000.0, 6);

  // --- Cleanup ---
  free(input);
  free(encrypted);
  free(decrypted);
}

void loop() {
  // nothing
}
